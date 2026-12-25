/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The session's key handler, from key presses to the bytes queued for the
 * program. main.c keeps it private, so this test includes the file. */
#define main tam_last_main
#include "../src/main.c"
#undef main

#include "check.h"
#include <sys/socket.h>
#include <tam_wire.h>
#include <tam_wire_protocol.h>
#include <tam_wire_text_input_protocol.h>
#include <termios.h>

static void press(struct tl_session *a, uint32_t code)
{
	on_key(a, code, true);
	on_key(a, code, false);
}

/* A stand-in compositor at the other end of the session's connection. */
struct seat {
	struct tam_wire *srv;
	struct atom_wl_display dpy;
};

/* An object both ends know, as if it had been bound. */
static uint32_t shared_object(struct seat *s,
	const struct tam_wire_interface *iface, void *data)
{
	uint32_t id = tam_wire_object_new(s->dpy.wire, iface, iface->version,
		data, NULL);
	CHECK(tam_wire_object_add(s->srv, id, iface, iface->version, NULL,
		NULL) == 0);
	return id;
}

static void seat_open(struct seat *s, struct tl_session *a)
{
	int sv[2];
	CHECK(socketpair(AF_UNIX, SOCK_STREAM, 0, sv) == 0);
	fcntl(sv[0], F_SETFL, O_NONBLOCK);
	fcntl(sv[1], F_SETFL, O_NONBLOCK);
	memset(s, 0, sizeof(*s));
	s->srv = tam_wire_create(sv[1], TAM_WIRE_SERVER, NULL);
	s->dpy.wire = tam_wire_create(sv[0], TAM_WIRE_CLIENT, NULL);
	CHECK(s->srv != NULL && s->dpy.wire != NULL);
	s->dpy.keyboard = shared_object(s, &tam_wire_keyboard_interface, &s->dpy);
	a->win.dpy = &s->dpy;
	a->win.ev = &events;
	a->win.ud = a;
	s->dpy.kbd_focus = &a->win;
}

static void seat_close(struct seat *s)
{
	atom_wl_display_close(&s->dpy);
	tam_wire_destroy(s->srv);
}

static void send_event(struct seat *s, uint32_t object, uint16_t opcode,
	const union tam_wire_arg *args, size_t n)
{
	CHECK(tam_wire_send(s->srv, object, opcode, args, n, NULL) == 0);
	CHECK(tam_wire_flush(s->srv, NULL) == 0);
	CHECK(atom_wl_display_dispatch(&s->dpy) == 0);
}

static bool queued(struct tl_session *a, const char *want)
{
	size_t n = strlen(want);
	bool same = a->pty.out_len == n && memcmp(a->pty.out, want, n) == 0;
	if (!same)
		fprintf(stderr, "queued %zu bytes: %.*s\n", a->pty.out_len,
			(int)a->pty.out_len, a->pty.out);
	a->pty.out_len = 0;
	return same;
}

static bool open_pty_pair(int *master_out, int *slave_out)
{
	int m = posix_openpt(O_RDWR | O_NOCTTY);
	if (m < 0)
		return false;
	if (grantpt(m) != 0 || unlockpt(m) != 0) {
		close(m);
		return false;
	}
	const char *name = ptsname(m);
	if (name == NULL) {
		close(m);
		return false;
	}
	int s = open(name, O_RDWR | O_NOCTTY);
	if (s < 0) {
		close(m);
		return false;
	}
	struct termios tio;
	if (tcgetattr(s, &tio) == 0) {
		tio.c_iflag &= ~(tcflag_t)(IGNBRK | BRKINT | PARMRK | ISTRIP |
			INLCR | IGNCR | ICRNL | IXON);
		tio.c_oflag &= ~(tcflag_t)OPOST;
		tio.c_lflag &= ~(tcflag_t)(ECHO | ECHONL | ICANON | ISIG |
			IEXTEN);
		tio.c_cflag &= ~(tcflag_t)(CSIZE | PARENB);
		tio.c_cflag |= CS8;
		(void)tcsetattr(s, TCSANOW, &tio);
	}
	fcntl(m, F_SETFL, fcntl(m, F_GETFL) | O_NONBLOCK);
	fcntl(s, F_SETFL, fcntl(s, F_GETFL) | O_NONBLOCK);
	*master_out = m;
	*slave_out = s;
	return true;
}

/* Flush queued bytes to the PTY master and read back what the program
 * received on the slave side. */
static bool pty_received(struct tl_session *a, int slave_fd, const char *want)
{
	size_t want_len = strlen(want);
	char got[4096];
	size_t got_len = 0;

	for (int iter = 0; iter < 64; iter++) {
		if (a->pty.out_len > 0)
			(void)tam_vte_pty_flush(&a->pty);
		ssize_t n = read(slave_fd, got + got_len,
			sizeof(got) - got_len);
		if (n > 0) {
			got_len += (size_t)n;
			continue;
		}
		if (a->pty.out_len == 0 && got_len >= want_len)
			break;
		struct pollfd pfd = { .fd = slave_fd, .events = POLLIN };
		(void)poll(&pfd, 1, 5);
	}
	bool same = got_len == want_len && memcmp(got, want, want_len) == 0;
	if (!same)
		fprintf(stderr, "pty got %zu bytes (want %zu): %.*s\n",
			got_len, want_len, (int)got_len, got);
	return same;
}

static bool pty_slave_send(struct tl_session *a, int slave_fd, const char *seq)
{
	size_t len = strlen(seq);
	if (write(slave_fd, seq, len) != (ssize_t)len)
		return false;
	for (int iter = 0; iter < 32; iter++) {
		struct pollfd pfd = { .fd = a->pty.master, .events = POLLIN };
		if (poll(&pfd, 1, 20) <= 0)
			break;
		if (!read_pty(a))
			return false;
		/* Stop once no more bytes are immediately readable. */
		pfd.revents = 0;
		if (poll(&pfd, 1, 0) <= 0)
			break;
	}
	return true;
}

static void test_ime_commit_pty(void)
{
	static struct tl_session a;
	memset(&a, 0, sizeof(a));
	a.paste_fd = -1;
	a.pty.master = -1;
	CHECK(tam_vte_term_init(&a.term, DEFAULT_COLS, DEFAULT_ROWS) == 0);
	tam_vte_compose_init(&a.compose);
	a.key_layout = tam_vte_layout_find("us-intl");
	CHECK(a.key_layout != NULL);

	int master_fd = -1, slave_fd = -1;
	CHECK(open_pty_pair(&master_fd, &slave_fd));
	a.pty.master = master_fd;

	/* Program enables bracketed paste (as tam-clam does via CSI ? 2004 h). */
	CHECK(pty_slave_send(&a, slave_fd, "\x1b[?2004h"));
	CHECK(a.term.bracketed_paste);

	/* Preedit sends nothing to the program. */
	on_ime_preedit(&a, "e", 0, 1);
	CHECK(pty_received(&a, slave_fd, ""));
	on_ime_preedit(&a, NULL, 0, 0);
	CHECK(pty_received(&a, slave_fd, ""));

	/* Single-line accented text reaches the program once without brackets
	 * and cancels any pending local Compose sequence. */
	press(&a, TAM_VTE_KEY_APOSTROPHE);
	on_ime_commit(&a, "\xc3\xa9", 2);
	CHECK(pty_received(&a, slave_fd, "\xc3\xa9"));
	press(&a, TAM_VTE_KEY_E);
	CHECK(pty_received(&a, slave_fd, "e"));

	/* Single-line multi-code-point emoji reaches the program once without
	 * paste brackets. */
	const char *family =
		"\xf0\x9f\x91\xa8\xe2\x80\x8d\xf0\x9f\x91\xa9\xe2\x80\x8d"
		"\xf0\x9f\x91\xa7\xe2\x80\x8d\xf0\x9f\x91\xa6";
	on_ime_commit(&a, family, strlen(family));
	CHECK(pty_received(&a, slave_fd, family));

	/* Multiline committed text arrives inside paste brackets so nothing
	 * executes by itself in tam-clam. */
	const char *multi = "echo one\necho two\n";
	on_ime_commit(&a, multi, strlen(multi));
	CHECK(pty_received(&a, slave_fd,
		"\x1b[200~echo one\necho two\n\x1b[201~"));

	/* CRLF multiline text also arrives inside paste brackets. */
	on_ime_commit(&a, "a\r\nb", 4);
	CHECK(pty_received(&a, slave_fd, "\x1b[200~a\r\nb\x1b[201~"));

	/* Embedded ESC inside bracketed paste is sanitized to space. */
	on_ime_commit(&a, "a\x1b[201~b\nc", 10);
	CHECK(pty_received(&a, slave_fd, "\x1b[200~a [201~b\nc\x1b[201~"));

	/* Other control characters (TAB, ETX, DEL, UTF-8 C1 CSI) also use the
	 * paste path. */
	on_ime_commit(&a, "a\tb", 3);
	CHECK(pty_received(&a, slave_fd, "\x1b[200~a\tb\x1b[201~"));
	on_ime_commit(&a, "a\x03" "b", 3);
	CHECK(pty_received(&a, slave_fd, "\x1b[200~a\x03" "b\x1b[201~"));
	on_ime_commit(&a, "a\x7f" "b", 3);
	CHECK(pty_received(&a, slave_fd, "\x1b[200~a\x7f" "b\x1b[201~"));
	on_ime_commit(&a, "a\xc2\x9b" "b", 4);
	CHECK(pty_received(&a, slave_fd, "\x1b[200~a\xc2\x9b" "b\x1b[201~"));

	/* Shared clipboard paste path (drain_paste) applies the same ESC
	 * sanitization inside brackets. */
	int pfd[2];
	CHECK(pipe(pfd) == 0);
	fcntl(pfd[0], F_SETFL, O_NONBLOCK);
	const char *clip = "x\x1b[201~y\nz";
	CHECK(write(pfd[1], clip, strlen(clip)) == (ssize_t)strlen(clip));
	close(pfd[1]);
	a.paste_fd = pfd[0];
	a.paste_bracketed = true;
	(void)tam_vte_pty_queue(&a.pty, "\x1b[200~", 6);
	drain_paste(&a);
	CHECK(a.paste_fd == -1 && !a.paste_bracketed);
	CHECK(pty_received(&a, slave_fd, "\x1b[200~x [201~y\nz\x1b[201~"));

	/* Wire text-input-v3 enter -> set_content_type(NONE, TERMINAL) ->
	 * commit_string + done -> PTY bracketed paste. */
	struct seat s;
	seat_open(&s, &a);
	s.dpy.text_input = shared_object(&s, &tam_wire_zwp_text_input_v3_interface,
		&s.dpy);
	a.win.surface = shared_object(&s, &tam_wire_surface_interface, &a.win);

	send_event(&s, s.dpy.text_input, ATOM_TEXT_INPUT_ENTER,
		(union tam_wire_arg[]){ { .o = a.win.surface } }, 1);
	CHECK(atom_wl_display_flush(&s.dpy) == 0);
	CHECK(tam_wire_read(s.srv, NULL) > 0);
	static const char *const requests[] = {
		"enable", "set_content_type", "commit",
	};
	for (int i = 0; i < 3; i++) {
		struct tam_wire_closure c;
		CHECK(tam_wire_next(s.srv, &c, NULL) == 1);
		CHECK(strcmp(c.message->name, requests[i]) == 0);
		if (i == 1)
			CHECK(c.args[0].u == ATOM_TEXT_INPUT_HINT_NONE &&
				c.args[1].u == ATOM_TEXT_INPUT_PURPOSE_TERMINAL);
		tam_wire_closure_release(&c);
	}

	send_event(&s, s.dpy.text_input, ATOM_TEXT_INPUT_COMMIT_STRING,
		(union tam_wire_arg[]){ { .s = "line1\nline2" } }, 1);
	send_event(&s, s.dpy.text_input, ATOM_TEXT_INPUT_DONE,
		(union tam_wire_arg[]){ { .u = 1 } }, 1);
	CHECK(pty_received(&a, slave_fd, "\x1b[200~line1\nline2\x1b[201~"));

	/* With bracketed paste disabled, multiline text follows ordinary paste
	 * rules (raw bytes, no brackets). */
	CHECK(pty_slave_send(&a, slave_fd, "\x1b[?2004l"));
	CHECK(!a.term.bracketed_paste);
	on_ime_commit(&a, multi, strlen(multi));
	CHECK(pty_received(&a, slave_fd, multi));

	seat_close(&s);
	close(slave_fd);
	tam_vte_pty_close(&a.pty);
	free(a.preedit_text);
	tam_vte_term_free(&a.term);
}

static void send_keymap_text(struct seat *s, uint32_t format,
	const char *text, size_t len, uint32_t claimed)
{
	FILE *f = tmpfile();
	CHECK(f != NULL);
	if (f == NULL)
		return;
	CHECK(fwrite(text, 1, len, f) == len && fflush(f) == 0);
	send_event(s, s->dpy.keyboard, ATOM_KEYBOARD_KEYMAP,
		(union tam_wire_arg[]){ { .u = format }, { .h = fileno(f) },
			{ .u = claimed } }, 3);
	fclose(f);
}

/* The XKB text tam-pane would send, NUL included. */
static size_t keymap_text(const char *layouts, const char *options,
	char *buf, size_t cap)
{
	struct tam_keymap km;
	const struct tam_keymap_spec spec = {
		.layouts = layouts, .options = options,
	};
	size_t len = 0;
	CHECK(tam_keymap_compile(&km, &spec, NULL) == TAM_KEYMAP_OK);
	CHECK(tam_keymap_to_xkb_v1(&km, buf, cap, &len, NULL) == TAM_KEYMAP_OK);
	return strlen(buf) + 1;
}

static void send_keymap(struct seat *s, const char *layouts,
	const char *options)
{
	static char buf[TAM_KEYMAP_XKB_V1_MAX_SIZE];
	size_t n = keymap_text(layouts, options, buf, sizeof(buf));
	send_keymap_text(s, 1, buf, n, (uint32_t)n);
}

static void send_modifiers(struct seat *s, uint32_t depressed, uint32_t group)
{
	send_event(s, s->dpy.keyboard, ATOM_KEYBOARD_MODIFIERS,
		(union tam_wire_arg[]){ { .u = 1 }, { .u = depressed },
			{ .u = 0 }, { .u = 0 }, { .u = group } }, 5);
}

/* One key with the compositor's modifier mask. */
static bool types(struct tl_session *a, struct seat *s, uint32_t depressed,
	uint32_t code, const char *want)
{
	send_modifiers(s, depressed, s->dpy.group);
	press(a, code);
	bool same = queued(a, want);
	send_modifiers(s, 0, s->dpy.group);
	return same;
}

/* The keypad operators have their own keysyms. */
static uint32_t symbol_char(tam_keysym_t sym)
{
	switch (sym) {
	case TAM_KEYSYM_KP_Divide: return '/';
	case TAM_KEYSYM_KP_Multiply: return '*';
	case TAM_KEYSYM_KP_Subtract: return '-';
	case TAM_KEYSYM_KP_Add: return '+';
	default: return tam_keysym_to_utf32(sym);
	}
}

/* Every compiled-in table gives libtam-keymap's characters at every level. */
static void test_layout_tables(void)
{
	static const unsigned level_mods[4] = {
		0, TAM_VTE_MOD_SHIFT, TAM_VTE_MOD_ALTGR,
		TAM_VTE_MOD_ALTGR | TAM_VTE_MOD_SHIFT,
	};
	for (size_t i = 0; i < tam_keymap_builtin_count(); i++) {
		const char *name = tam_keymap_builtin_name(i);
		const struct tam_vte_layout *l = tam_vte_layout_find(name);
		struct tam_keymap km;
		const struct tam_keymap_spec spec = { .layouts = name };
		CHECK(l != NULL);
		CHECK(tam_keymap_compile(&km, &spec, NULL) == TAM_KEYMAP_OK);
		CHECK(strcmp(tam_keymap_group_name(&km, 0), name) == 0);
		unsigned wrong = 0;
		for (uint32_t code = 0; l != NULL && code < TAM_VTE_KEY_COUNT; code++)
			for (unsigned level = 0; level < 4; level++) {
				uint32_t ours = tam_vte_layout_lookup(l, code,
					level_mods[level], false);
				if (ours < 0x20u || (ours & TAM_VTE_KEY_DEAD_BIT) != 0)
					continue;
				wrong += ours != symbol_char(
					tam_keymap_key_sym_by_level(&km, code,
						0, level));
			}
		if (wrong != 0)
			fprintf(stderr, "%s: %u symbols differ\n", name, wrong);
		CHECK(wrong == 0);
	}
}

static void test_session_layout(void)
{
	static struct tl_session a;
	static struct seat s;
	CHECK(tam_vte_term_init(&a.term, DEFAULT_COLS, DEFAULT_ROWS) == 0);
	tam_vte_compose_init(&a.compose);
	tam_vte_kbd_init(&a.kbd);
	a.key_layout = tam_vte_layout_default();
	a.follow_layout = true;
	seat_open(&s, &a);

	static const struct {
		const char *layout;
		uint32_t depressed, code;
		const char *want;
	} bytes[] = {
		{ "us", 0, TAM_VTE_KEY_Y, "y" },
		{ "us-intl", TAM_VTE_XKB_MOD5, TAM_VTE_KEY_E, "é" },
		{ "de", 0, TAM_VTE_KEY_Y, "z" },
		{ "de", TAM_VTE_XKB_MOD5, TAM_VTE_KEY_Q, "@" },
		{ "de", TAM_VTE_XKB_CTRL, TAM_VTE_KEY_Y, "\x1a" },
		{ "de", 0, TAM_VTE_KEY_UP, "\x1b[A" },
		{ "de", TAM_VTE_XKB_CTRL, TAM_VTE_KEY_UP, "\x1b[1;5A" },
		{ "de", 0, TAM_VTE_KEY_F5, "\x1b[15~" },
		{ "de", 0, TAM_VTE_KEY_ENTER, "\r" },
		{ "fr", 0, TAM_VTE_KEY_Q, "a" },
		{ "fr", TAM_VTE_XKB_CTRL, TAM_VTE_KEY_Q, "\x01" },
		{ "fr", TAM_VTE_XKB_MOD5, TAM_VTE_KEY_0, "@" },
		{ "uk", TAM_VTE_XKB_SHIFT, TAM_VTE_KEY_3, "£" },
		{ "dvorak", 0, TAM_VTE_KEY_Q, "'" },
		{ "colemak", 0, TAM_VTE_KEY_E, "f" },
	};
	for (size_t i = 0; i < sizeof(bytes) / sizeof(bytes[0]); i++) {
		send_keymap(&s, bytes[i].layout, NULL);
		CHECK(types(&a, &s, bytes[i].depressed, bytes[i].code,
			bytes[i].want));
	}

	/* A repeat and kitty mode use the same layout. */
	send_keymap(&s, "de", NULL);
	on_key(&a, TAM_VTE_KEY_Y, true);
	send_key(&a, TAM_VTE_KEY_Y, TAM_VTE_KEY_REPEAT);
	on_key(&a, TAM_VTE_KEY_Y, false);
	CHECK(queued(&a, "zz"));
	tam_vte_term_feed(&a.term, "\x1b[=10u", 6); /* all keys, events */
	CHECK(tam_vte_term_kitty_kbd_flags(&a.term) != 0);
	on_key(&a, TAM_VTE_KEY_Y, true);
	send_key(&a, TAM_VTE_KEY_Y, TAM_VTE_KEY_REPEAT);
	on_key(&a, TAM_VTE_KEY_Y, false);
	CHECK(queued(&a, "\x1b[122u\x1b[122;1:2u\x1b[122;1:3u"));

	/* A compose: key sends nothing of its own, press or release. */
	send_keymap(&s, "us", "compose:caps");
	press(&a, TAM_VTE_KEY_CAPSLOCK);
	CHECK(queued(&a, ""));
	CHECK(tam_vte_compose_active(&a.compose));
	tam_vte_compose_reset(&a.compose);
	tam_vte_term_feed(&a.term, "\x1b[=0u", 5);

	/* Menu, Caps and Right Alt each start a sequence, before the first
	 * modifiers event and after it. */
	static const struct { const char *options; uint32_t code; } keys[] = {
		{ "compose:menu", TAM_VTE_KEY_COMPOSE },
		{ "compose:caps", TAM_VTE_KEY_CAPSLOCK },
		{ "compose:ralt", TAM_VTE_KEY_RIGHTALT },
	};
	for (size_t i = 0; i < sizeof(keys) / sizeof(keys[0]); i++) {
		send_keymap(&s, "de", keys[i].options);
		for (int masks = 0; masks < 2; masks++) {
			tam_vte_kbd_leave(&a.kbd);
			if (masks)
				send_modifiers(&s, 0, 0);
			press(&a, keys[i].code);
			CHECK(tam_vte_compose_active(&a.compose));
			CHECK(queued(&a, ""));
			tam_vte_compose_reset(&a.compose);
			send_keymap(&s, "us", keys[i].options);
			press(&a, keys[i].code);
			press(&a, TAM_VTE_KEY_APOSTROPHE);
			press(&a, TAM_VTE_KEY_E);
			CHECK(queued(&a, "é"));
			send_keymap(&s, "de", keys[i].options);
		}
	}

	/* A group switch changes the next key and drops a pending accent. */
	send_keymap(&s, "us-intl,de", NULL);
	send_modifiers(&s, 0, 0);
	CHECK(types(&a, &s, 0, TAM_VTE_KEY_Y, "y"));
	press(&a, TAM_VTE_KEY_APOSTROPHE);
	CHECK(tam_vte_compose_active(&a.compose));
	send_modifiers(&s, 0, 1);
	CHECK(!tam_vte_compose_active(&a.compose));
	CHECK(types(&a, &s, 0, TAM_VTE_KEY_Y, "z"));
	send_modifiers(&s, 0, 9); /* out of range: the first group */
	CHECK(types(&a, &s, 0, TAM_VTE_KEY_Y, "y"));
	send_modifiers(&s, 0, 0);

	/* A damaged, foreign or oversized keymap types US. */
	static char text[TAM_KEYMAP_XKB_V1_MAX_SIZE];
	size_t n = keymap_text("de", NULL, text, sizeof(text));
	const char *foreign = "xkb_keymap {\n};\n";
	struct { uint32_t format; const char *text; size_t len; uint32_t size; }
	bad[] = {
		{ 1, text, n / 2, (uint32_t)(n / 2) },
		{ 1, text, n / 2, (uint32_t)n },
		{ 1, foreign, strlen(foreign), (uint32_t)strlen(foreign) },
		{ 1, text, n, TAM_KEYMAP_XKB_V1_MAX_SIZE + 1u },
		{ 1, text, n, 0 },
		{ 0, text, n, (uint32_t)n },
	};
	for (size_t i = 0; i < sizeof(bad) / sizeof(bad[0]); i++) {
		send_keymap(&s, "de", NULL);
		CHECK(types(&a, &s, 0, TAM_VTE_KEY_Y, "z"));
		send_keymap_text(&s, bad[i].format, bad[i].text, bad[i].len,
			bad[i].size);
		CHECK(s.dpy.keymap.group_count == 0);
		CHECK(types(&a, &s, 0, TAM_VTE_KEY_Y, "y"));
	}
	CHECK(s.dpy.keymap_warned);

	/* A named layout wins; the session's compose: key still composes. */
	a.follow_layout = false;
	a.key_layout = tam_vte_layout_find("us");
	tam_vte_kbd_set_layout(&a.kbd, a.key_layout);
	send_keymap(&s, "de,fr", "compose:caps");
	send_modifiers(&s, 0, 1);
	CHECK(types(&a, &s, 0, TAM_VTE_KEY_Y, "y"));
	press(&a, TAM_VTE_KEY_CAPSLOCK);
	press(&a, TAM_VTE_KEY_APOSTROPHE);
	press(&a, TAM_VTE_KEY_E);
	CHECK(queued(&a, "é"));

	seat_close(&s);
	free(a.pty.out);
	tam_vte_term_free(&a.term);
}

/* Following the session sends the same bytes as naming the layout, for
 * every built-in layout and key: plain, Shift, Ctrl, AltGr, with repeats,
 * in legacy and kitty modes. */
static void test_every_layout_bytes(void)
{
	static const uint32_t masks[] = {
		0, TAM_VTE_XKB_SHIFT, TAM_VTE_XKB_CTRL, TAM_VTE_XKB_MOD5,
		TAM_VTE_XKB_MOD5 | TAM_VTE_XKB_SHIFT,
	};
	static struct tl_session a;
	static struct seat s;
	CHECK(tam_vte_term_init(&a.term, DEFAULT_COLS, DEFAULT_ROWS) == 0);
	tam_vte_compose_init(&a.compose);
	tam_vte_kbd_init(&a.kbd);
	seat_open(&s, &a);

	for (size_t i = 0; i < tam_keymap_builtin_count(); i++) {
		const char *name = tam_keymap_builtin_name(i);
		send_keymap(&s, name, NULL);
		unsigned wrong = 0;
		for (int kitty = 0; kitty < 2; kitty++) {
			tam_vte_term_feed(&a.term,
				kitty ? "\x1b[=11u" : "\x1b[=00u", 6);
			for (size_t m = 0; m < sizeof(masks) / sizeof(masks[0]); m++)
				for (uint32_t code = 1; code < 128; code++) {
					char got[2][256];
					size_t n[2];
					if (tam_vte_key_is_modifier(code) ||
					    code == TAM_VTE_KEY_PAGEUP ||
					    code == TAM_VTE_KEY_PAGEDOWN)
						continue;
					for (int named = 0; named < 2; named++) {
						a.follow_layout = !named;
						a.key_layout = named ?
							tam_vte_layout_find(name) :
							tam_vte_layout_default();
						tam_vte_kbd_set_layout(&a.kbd,
							a.key_layout);
						tam_vte_compose_reset(&a.compose);
						send_modifiers(&s, masks[m], 0);
						on_key(&a, code, true);
						send_key(&a, code,
							TAM_VTE_KEY_REPEAT);
						on_key(&a, code, false);
						n[named] = a.pty.out_len < 256 ?
							a.pty.out_len : 256;
						if (n[named] > 0)
							memcpy(got[named], a.pty.out,
								n[named]);
						a.pty.out_len = 0;
					}
					wrong += n[0] != n[1] ||
						memcmp(got[0], got[1], n[0]) != 0;
				}
		}
		if (wrong != 0)
			fprintf(stderr, "%s: %u keys differ\n", name, wrong);
		CHECK(wrong == 0);
	}

	seat_close(&s);
	free(a.pty.out);
	tam_vte_term_free(&a.term);
}

int main(void)
{
	static struct tl_session a;
	CHECK(tam_vte_term_init(&a.term, DEFAULT_COLS, DEFAULT_ROWS) == 0);
	tam_vte_compose_init(&a.compose);
	a.key_layout = tam_vte_layout_find("us-intl");
	CHECK(a.key_layout != NULL);

	press(&a, TAM_VTE_KEY_APOSTROPHE);
	press(&a, TAM_VTE_KEY_E);
	CHECK(queued(&a, "é"));

	/* Enter ends a pending sequence and still reaches the program. */
	press(&a, TAM_VTE_KEY_APOSTROPHE);
	press(&a, TAM_VTE_KEY_ENTER);
	press(&a, TAM_VTE_KEY_E);
	CHECK(queued(&a, "\re"));
	press(&a, TAM_VTE_KEY_COMPOSE);
	press(&a, TAM_VTE_KEY_KPENTER);
	press(&a, TAM_VTE_KEY_C);
	press(&a, TAM_VTE_KEY_EQUAL);
	CHECK(queued(&a, "\rc="));

	/* So does any other key that types no character. */
	static const struct { uint32_t code; const char *want; } plain[] = {
		{ TAM_VTE_KEY_LEFT, "\x1b[De" }, { TAM_VTE_KEY_HOME, "\x1b[He" },
		{ TAM_VTE_KEY_DELETE, "\x1b[3~e" }, { TAM_VTE_KEY_F1, "\x1bOPe" },
		{ TAM_VTE_KEY_TAB, "\te" },
		{ TAM_VTE_KEY_PAGEUP, "e" }, /* scrolls the view */
	};
	for (size_t i = 0; i < sizeof(plain) / sizeof(plain[0]); i++) {
		press(&a, TAM_VTE_KEY_APOSTROPHE);
		press(&a, plain[i].code);
		press(&a, TAM_VTE_KEY_E);
		CHECK(queued(&a, plain[i].want));
	}
	press(&a, TAM_VTE_KEY_APOSTROPHE);
	on_key(&a, TAM_VTE_KEY_LEFTCTRL, true);
	press(&a, TAM_VTE_KEY_C);
	on_key(&a, TAM_VTE_KEY_LEFTCTRL, false);
	press(&a, TAM_VTE_KEY_E);
	CHECK(queued(&a, "\x03" "e"));

	/* Backspace and Escape only cancel it. */
	press(&a, TAM_VTE_KEY_APOSTROPHE);
	press(&a, TAM_VTE_KEY_BACKSPACE);
	press(&a, TAM_VTE_KEY_E);
	press(&a, TAM_VTE_KEY_BACKSPACE);
	CHECK(queued(&a, "e\x7f"));
	press(&a, TAM_VTE_KEY_APOSTROPHE);
	press(&a, TAM_VTE_KEY_ESC);
	press(&a, TAM_VTE_KEY_E);
	CHECK(queued(&a, "e"));

	/* Shift is part of typing a letter. */
	press(&a, TAM_VTE_KEY_APOSTROPHE);
	on_key(&a, TAM_VTE_KEY_LEFTSHIFT, true);
	press(&a, TAM_VTE_KEY_E);
	on_key(&a, TAM_VTE_KEY_LEFTSHIFT, false);
	CHECK(queued(&a, "É"));

	/* A key that no rule accepts is typed; a dead key starts over. */
	press(&a, TAM_VTE_KEY_APOSTROPHE);
	press(&a, TAM_VTE_KEY_X);
	press(&a, TAM_VTE_KEY_E);
	CHECK(queued(&a, "xe"));
	press(&a, TAM_VTE_KEY_APOSTROPHE);
	press(&a, TAM_VTE_KEY_GRAVE);
	press(&a, TAM_VTE_KEY_E);
	CHECK(queued(&a, "è"));

	free(a.pty.out);
	tam_vte_term_free(&a.term);

	test_ime_commit_pty();
	test_layout_tables();
	test_session_layout();
	test_every_layout_bytes();
	CHECK_DONE("test_session_keys");
}
