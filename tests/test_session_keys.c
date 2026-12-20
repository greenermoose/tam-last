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

	free(a.pty.out);
	tl_term_free(&a.term);
	CHECK_DONE("test_session_keys");
}
