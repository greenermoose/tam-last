/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The session's key handler, from key presses to the bytes queued for the
 * program. main.c keeps it private, so this test includes the file. */
#define main tam_last_main
#include "../src/main.c"
#undef main

#include "check.h"
#include <sys/socket.h>
#include <termios.h>

static void press(struct tl_session *a, uint32_t code)
{
	on_key(a, code, true);
	on_key(a, code, false);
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
	int sv[2];
	CHECK(socketpair(AF_UNIX, SOCK_STREAM, 0, sv) == 0);
	fcntl(sv[0], F_SETFL, O_NONBLOCK);
	fcntl(sv[1], F_SETFL, O_NONBLOCK);
	struct tl_wire srv;
	tl_wire_init(&srv, sv[1]);
	struct tl_display dpy;
	memset(&dpy, 0, sizeof(dpy));
	tl_wire_init(&dpy.wire, sv[0]);
	dpy.text_input = tl_wire_new_id(&dpy.wire, TL_IF_TEXT_INPUT, &dpy);
	a.win.dpy = &dpy;
	a.win.ev = &events;
	a.win.ud = &a;
	a.win.surface = tl_wire_new_id(&dpy.wire, TL_IF_SURFACE, &a.win);

	struct tl_msg m;
	tl_msg_init(&m);
	tl_msg_u32(&m, a.win.surface);
	CHECK(tl_wire_send(&srv, dpy.text_input, TL_TEXT_INPUT_ENTER, &m) == 0);
	CHECK(tl_wire_flush(&srv) == 0);
	CHECK(tl_display_dispatch(&dpy) == 0);
	CHECK(tl_display_flush(&dpy) == 0);
	CHECK(tl_wire_read(&srv) > 0);
	struct tl_event ev;
	CHECK(tl_wire_next(&srv, &ev) == 1 && ev.opcode == 1); /* enable */
	CHECK(tl_wire_next(&srv, &ev) == 1 && ev.opcode == 5); /* set_content_type */
	CHECK(tl_ev_u32(&ev) == TL_TEXT_INPUT_HINT_NONE);
	CHECK(tl_ev_u32(&ev) == TL_TEXT_INPUT_PURPOSE_TERMINAL);
	CHECK(tl_wire_next(&srv, &ev) == 1 && ev.opcode == 7); /* commit */

	tl_msg_init(&m);
	tl_msg_str(&m, "line1\nline2");
	CHECK(tl_wire_send(&srv, dpy.text_input, TL_TEXT_INPUT_COMMIT_STRING,
		&m) == 0);
	tl_msg_init(&m);
	tl_msg_u32(&m, 1);
	CHECK(tl_wire_send(&srv, dpy.text_input, TL_TEXT_INPUT_DONE, &m) == 0);
	CHECK(tl_wire_flush(&srv) == 0);
	CHECK(tl_display_dispatch(&dpy) == 0);
	CHECK(pty_received(&a, slave_fd, "\x1b[200~line1\nline2\x1b[201~"));

	/* With bracketed paste disabled, multiline text follows ordinary paste
	 * rules (raw bytes, no brackets). */
	CHECK(pty_slave_send(&a, slave_fd, "\x1b[?2004l"));
	CHECK(!a.term.bracketed_paste);
	on_ime_commit(&a, multi, strlen(multi));
	CHECK(pty_received(&a, slave_fd, multi));

	close(sv[0]);
	close(sv[1]);
	close(slave_fd);
	tam_vte_pty_close(&a.pty);
	free(a.preedit_text);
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
	CHECK_DONE("test_session_keys");
}
