/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The session's key handler, from key presses to the bytes queued for the
 * program. main.c keeps it private, so this test includes the file. */
#define main tam_last_main
#include "../src/main.c"
#undef main

#include "check.h"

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

int main(void)
{
	static struct tl_session a;
	CHECK(tl_term_init(&a.term, DEFAULT_COLS, DEFAULT_ROWS) == 0);
	tl_compose_init(&a.compose);
	a.key_layout = tl_layout_find("us-intl");
	CHECK(a.key_layout != NULL);

	press(&a, TL_KEY_APOSTROPHE);
	press(&a, TL_KEY_E);
	CHECK(queued(&a, "é"));

	/* Enter ends a pending sequence and still reaches the program. */
	press(&a, TL_KEY_APOSTROPHE);
	press(&a, TL_KEY_ENTER);
	press(&a, TL_KEY_E);
	CHECK(queued(&a, "\re"));
	press(&a, TL_KEY_COMPOSE);
	press(&a, TL_KEY_KPENTER);
	press(&a, TL_KEY_C);
	press(&a, TL_KEY_EQUAL);
	CHECK(queued(&a, "\rc="));

	/* So does any other key that types no character. */
	static const struct { uint32_t code; const char *want; } plain[] = {
		{ TL_KEY_LEFT, "\x1b[De" }, { TL_KEY_HOME, "\x1b[He" },
		{ TL_KEY_DELETE, "\x1b[3~e" }, { TL_KEY_F1, "\x1bOPe" },
		{ TL_KEY_TAB, "\te" },
		{ TL_KEY_PAGEUP, "e" }, /* scrolls the view */
	};
	for (size_t i = 0; i < sizeof(plain) / sizeof(plain[0]); i++) {
		press(&a, TL_KEY_APOSTROPHE);
		press(&a, plain[i].code);
		press(&a, TL_KEY_E);
		CHECK(queued(&a, plain[i].want));
	}
	press(&a, TL_KEY_APOSTROPHE);
	on_key(&a, TL_KEY_LEFTCTRL, true);
	press(&a, TL_KEY_C);
	on_key(&a, TL_KEY_LEFTCTRL, false);
	press(&a, TL_KEY_E);
	CHECK(queued(&a, "\x03" "e"));

	/* Backspace and Escape only cancel it. */
	press(&a, TL_KEY_APOSTROPHE);
	press(&a, TL_KEY_BACKSPACE);
	press(&a, TL_KEY_E);
	press(&a, TL_KEY_BACKSPACE);
	CHECK(queued(&a, "e\x7f"));
	press(&a, TL_KEY_APOSTROPHE);
	press(&a, TL_KEY_ESC);
	press(&a, TL_KEY_E);
	CHECK(queued(&a, "e"));

	/* Shift is part of typing a letter. */
	press(&a, TL_KEY_APOSTROPHE);
	on_key(&a, TL_KEY_LEFTSHIFT, true);
	press(&a, TL_KEY_E);
	on_key(&a, TL_KEY_LEFTSHIFT, false);
	CHECK(queued(&a, "É"));

	/* A key that no rule accepts is typed; a dead key starts over. */
	press(&a, TL_KEY_APOSTROPHE);
	press(&a, TL_KEY_X);
	press(&a, TL_KEY_E);
	CHECK(queued(&a, "xe"));
	press(&a, TL_KEY_APOSTROPHE);
	press(&a, TL_KEY_GRAVE);
	press(&a, TL_KEY_E);
	CHECK(queued(&a, "è"));

	free(a.pty.out);
	tl_term_free(&a.term);
	CHECK_DONE("test_session_keys");
}
