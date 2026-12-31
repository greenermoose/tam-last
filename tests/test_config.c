/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Configuration file parsing via libtam's tam_ini. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "tam-last/config.h"

int main(int argc, char **argv)
{
	const char *outdir = argc > 1 ? argv[1] : ".";
	struct tl_config cfg;

	tl_config_default(&cfg);
	CHECK(cfg.layout[0] == '\0'); /* the session's */
	CHECK(cfg.size == 9.0f);
	CHECK(cfg.pad == 2);
	CHECK(cfg.osc52 == TAM_VTE_OSC52_WRITE);
	CHECK(cfg.pal.fg == 0xa9b1d6);
	CHECK(cfg.pal.bg == 0x1a1b26);
	CHECK(cfg.pal.cursor == 0xc0caf5);
	CHECK(cfg.pal.cursor_text == 0x1a1b26);
	CHECK(cfg.pal.index[1] == 0xf7768e);

	const char *ini =
		"[main]\n"
		"font = /tmp/custom-Regular.ttf\n"
		"font-bold = /tmp/custom-Bold.ttf\n"
		"font-italic = /tmp/custom-Italic.ttf\n"
		"font-bold-italic = /tmp/custom-BoldItalic.ttf\n"
		"font-fallback = /tmp/fallback.ttf\n"
		"layout = us-intl\n"
		"size = 11.5\n"
		"pad = 8\n"
		"\n"
		"[colors]\n"
		"foreground = #ffffff\n"
		"background = 000000\n"
		"cursor = 112233 aabbcc\n"
		"regular1 = ff0000\n"
		"bright2 = #00ff00\n"
		"color4 = 0000ff\n"
		"color15 = fedcba\n";
	CHECK(tl_config_load_string(&cfg, ini) == 0);
	CHECK(strcmp(cfg.font, "/tmp/custom-Regular.ttf") == 0);
	CHECK(strcmp(cfg.font_bold, "/tmp/custom-Bold.ttf") == 0);
	CHECK(strcmp(cfg.font_italic, "/tmp/custom-Italic.ttf") == 0);
	CHECK(strcmp(cfg.font_bold_italic, "/tmp/custom-BoldItalic.ttf") == 0);
	CHECK(strcmp(cfg.font_fallback, "/tmp/fallback.ttf") == 0);
	CHECK(strcmp(cfg.layout, "us-intl") == 0);
	CHECK(cfg.size > 11.4f && cfg.size < 11.6f);
	CHECK(cfg.pad == 8);
	CHECK(cfg.pal.fg == 0xffffff);
	CHECK(cfg.pal.bg == 0x000000);
	CHECK(cfg.pal.cursor_text == 0x112233);
	CHECK(cfg.pal.cursor == 0xaabbcc);
	CHECK(cfg.pal.index[1] == 0xff0000);
	CHECK(cfg.pal.index[10] == 0x00ff00);
	CHECK(cfg.pal.index[4] == 0x0000ff);
	CHECK(cfg.pal.index[15] == 0xfedcba);

	/* foot.ini-style [colors-dark] and single-value cursor + cursor-text. */
	const char *dark =
		"[colors-dark]\n"
		"foreground = 123456\n"
		"cursor = 654321\n"
		"cursor-text = 010203\n";
	CHECK(tl_config_load_string(&cfg, dark) == 0);
	CHECK(cfg.pal.fg == 0x123456);
	CHECK(cfg.pal.cursor == 0x654321);
	CHECK(cfg.pal.cursor_text == 0x010203);

	/* Bad values leave previous values intact. */
	const char *bad =
		"[main]\n"
		"layout = bogus-layout\n"
		"size = 999\n"
		"pad = -5\n"
		"[colors]\n"
		"foreground = nothex\n"
		"background = 12345\n";
	CHECK(tl_config_load_string(&cfg, bad) == 0);
	CHECK(strcmp(cfg.layout, "us-intl") == 0);
	CHECK(cfg.size > 11.4f && cfg.size < 11.6f);
	CHECK(cfg.pad == 8);
	CHECK(cfg.pal.fg == 0x123456);
	CHECK(cfg.pal.bg == 0x000000);

	/* File loading and include support. */
	char inc_path[512], main_path[512];
	snprintf(inc_path, sizeof(inc_path), "%s/inc.ini", outdir);
	snprintf(main_path, sizeof(main_path), "%s/main.ini", outdir);
	FILE *f = fopen(inc_path, "w");
	CHECK(f != NULL);
	fputs("[colors-dark]\nbackground = 223344\n", f);
	fclose(f);
	f = fopen(main_path, "w");
	CHECK(f != NULL);
	fprintf(f, "[main]\ninclude = %s\npad = 6\n", inc_path);
	fclose(f);

	tl_config_default(&cfg);
	CHECK(tl_config_load_file(&cfg, main_path) == 0);
	CHECK(cfg.pad == 6);
	CHECK(cfg.pal.bg == 0x223344);
	CHECK(tl_config_load_file(&cfg, "/nonexistent/tam-last.ini") == -1);

	/* OSC 52 policy names (both tam-last and foot.ini spellings). */
	CHECK(tl_config_load_string(&cfg, "[main]\nosc52 = disabled\n") == 0 &&
		cfg.osc52 == TAM_VTE_OSC52_DISABLED);
	CHECK(tl_config_load_string(&cfg, "[main]\nosc52 = none\n") == 0 &&
		cfg.osc52 == TAM_VTE_OSC52_DISABLED);
	CHECK(tl_config_load_string(&cfg, "[main]\nosc52 = write\n") == 0 &&
		cfg.osc52 == TAM_VTE_OSC52_WRITE);
	CHECK(tl_config_load_string(&cfg, "[main]\nosc52 = copy\n") == 0 &&
		cfg.osc52 == TAM_VTE_OSC52_WRITE);
	CHECK(tl_config_load_string(&cfg, "[main]\nosc52 = read\n") == 0 &&
		cfg.osc52 == TAM_VTE_OSC52_READ);
	CHECK(tl_config_load_string(&cfg, "[main]\nosc52 = paste\n") == 0 &&
		cfg.osc52 == TAM_VTE_OSC52_READ);
	CHECK(tl_config_load_string(&cfg, "[main]\nosc52 = both\n") == 0 &&
		cfg.osc52 == TAM_VTE_OSC52_BOTH);
	CHECK(tl_config_load_string(&cfg, "[main]\nosc52 = copy-paste\n") == 0 &&
		cfg.osc52 == TAM_VTE_OSC52_BOTH);
	/* Invalid value leaves previous policy intact. */
	CHECK(tl_config_load_string(&cfg, "[main]\nosc52 = bogus\n") == 0 &&
		cfg.osc52 == TAM_VTE_OSC52_BOTH);

	/* term override (default empty = auto-detect). */
	tl_config_default(&cfg);
	CHECK(cfg.term[0] == '\0');
	CHECK(tl_config_load_string(&cfg, "[main]\nterm = tam-last\n") == 0 &&
		strcmp(cfg.term, "tam-last") == 0);
	CHECK(tl_config_load_string(&cfg, "[main]\nterm = bad/name\n") == 0 &&
		strcmp(cfg.term, "tam-last") == 0);
	CHECK(tl_config_load_string(&cfg, "[main]\nterm = has space\n") == 0 &&
		strcmp(cfg.term, "tam-last") == 0);

	/* Notification policy (default unfocused). */
	tl_config_default(&cfg);
	CHECK(cfg.notify == TL_NOTIFY_UNFOCUSED);
	CHECK(tl_config_load_string(&cfg, "[main]\nnotify = yes\n") == 0 &&
		cfg.notify == TL_NOTIFY_ALWAYS);
	CHECK(tl_config_load_string(&cfg, "[main]\nnotify = always\n") == 0 &&
		cfg.notify == TL_NOTIFY_ALWAYS);
	CHECK(tl_config_load_string(&cfg, "[main]\nnotify = no\n") == 0 &&
		cfg.notify == TL_NOTIFY_DISABLED);
	CHECK(tl_config_load_string(&cfg, "[main]\nnotify = disabled\n") == 0 &&
		cfg.notify == TL_NOTIFY_DISABLED);
	CHECK(tl_config_load_string(&cfg, "[main]\nnotify = unfocused\n") == 0 &&
		cfg.notify == TL_NOTIFY_UNFOCUSED);
	CHECK(tl_config_load_string(&cfg, "[main]\nnotify = bogus\n") == 0 &&
		cfg.notify == TL_NOTIFY_UNFOCUSED);

	/* Foreground-process close guard (default true). */
	tl_config_default(&cfg);
	CHECK(cfg.confirm_close);
	CHECK(tl_config_load_string(&cfg, "[main]\nconfirm-close = no\n") == 0 &&
		!cfg.confirm_close);
	CHECK(tl_config_load_string(&cfg, "[main]\nconfirm-close = true\n") == 0 &&
		cfg.confirm_close);
	CHECK(tl_config_load_string(&cfg, "[main]\nconfirm-close = 0\n") == 0 &&
		!cfg.confirm_close);
	CHECK(tl_config_load_string(&cfg, "[main]\nconfirm-close = bogus\n") == 0 &&
		!cfg.confirm_close);

	/* Grapheme clusters per cell, DEC 2027 (default true). */
	tl_config_default(&cfg);
	CHECK(cfg.graphemes);
	CHECK(tl_config_load_string(&cfg, "[main]\ngraphemes = no\n") == 0 &&
		!cfg.graphemes);
	CHECK(tl_config_load_string(&cfg, "[main]\ngraphemes = yes\n") == 0 &&
		cfg.graphemes);

	/* Window header bar (default true). */
	tl_config_default(&cfg);
	CHECK(cfg.header);
	CHECK(tl_config_load_string(&cfg, "[main]\nheader = no\n") == 0 &&
		!cfg.header);
	CHECK(tl_config_load_string(&cfg, "[main]\nheader = true\n") == 0 &&
		cfg.header);
	CHECK(tl_config_load_string(&cfg, "[main]\nheader = 0\n") == 0 &&
		!cfg.header);
	CHECK(tl_config_load_string(&cfg, "[main]\nheader = bogus\n") == 0 &&
		!cfg.header);

	/* Backdrop tree wallpaper (default true). */
	tl_config_default(&cfg);
	CHECK(cfg.wallpaper);
	CHECK(tl_config_load_string(&cfg, "[main]\nwallpaper = no\n") == 0 &&
		!cfg.wallpaper);
	CHECK(tl_config_load_string(&cfg, "[main]\nwallpaper = true\n") == 0 &&
		cfg.wallpaper);
	CHECK(tl_config_load_string(&cfg, "[main]\nwallpaper = 0\n") == 0 &&
		!cfg.wallpaper);
	CHECK(tl_config_load_string(&cfg, "[main]\nwallpaper = bogus\n") == 0 &&
		!cfg.wallpaper);

	/* Active Tamlinux theme path respects XDG_STATE_HOME. */
	{
		char path[512];
		setenv("XDG_STATE_HOME", "/tmp/tl-state-test", 1);
		tl_config_theme_path(path, sizeof(path));
		CHECK(strcmp(path,
			"/tmp/tl-state-test/tamlinux/current/theme/tam-last.ini") == 0);
	}

	CHECK_DONE("test_config");
}
