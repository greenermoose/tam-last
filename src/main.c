/* tam-last: start-up, options, server/client modes, and the one event loop.
 *
 * One process hosts 1 window (standalone) or 0..N windows (--server) over a
 * single Wayland display and shared font cache. The loop waits in poll() with
 * no timeout when idle, so idle terminals and an idle server use no CPU. */
#include <atom/draw.h>
#include <atom/proto.h>
#include <atom/wl.h>
#include <tam.h>
#include <tam_sock.h>
#include <tam_uni.h>

#include <errno.h>
#include <tam_tty.h>
#include <tam_proc.h>
#include <fcntl.h>
#include <langinfo.h>
#include <locale.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#if TAM_VERSION_MAJOR == 0 && TAM_VERSION_MINOR < 64
#error "tam-last needs libtam 0.64.0 or later"
#endif

#include "tam-last/action.h"
#include "tam-last/config.h"
#include <tam_vte_font.h>
#include "tam-last/ipc.h"
#include <tam_vte_keys.h>
#include <tam_vte_osc.h>
#include <tam_vte_pty.h>
#include <tam_vte_render.h>
#include <tam_vte_search.h>
#include <tam_vte_select.h>
#include <tam_vte_term.h>
#include <tam_vte_url.h>

#ifndef TL_VERSION
#define TL_VERSION "unknown"
#endif

#define DEFAULT_COLS 80
#define DEFAULT_ROWS 24
#define READ_CHUNK 65536
#define TL_BTN_LEFT 0x110u
#define TL_BTN_RIGHT 0x111u
#define TL_BTN_MIDDLE 0x112u
#define TL_KEYS_BAR_ROWS 4
#define TL_OSC52_READ_MAX 65536u
#define TL_SYNC_TIMEOUT_MS 1000
#define TL_SERVER_MAX_WINDOWS 64
#define TL_SERVER_MAX_PENDING 16

struct tl_server;

struct tl_session {
	struct tl_server *srv;
	struct atom_wl_window win;
	struct tam_vte_term term;
	struct tam_vte_font *font; /* borrowed from srv->fonts */
	struct tam_vte_font *tree_font; /* borrowed from srv->fonts; NULL if off */
	char tree_font_path[512];
	int tree_pt_tenths;
	int tree_dpi;
	bool prev_tree_shown[2];
	struct tam_vte_pty pty;
	struct tam_vte_kbd kbd;
	const struct tam_vte_layout *key_layout;
	/* key_layout follows the session: no --layout or layout = given. */
	bool follow_layout;
	struct tam_vte_compose compose;
	struct tl_config cfg;
	bool explicit_config;
	char font_path[512];
	float pt;
	int pad_logical;
	/* The scale in 120ths (fractional-scale-v1). The window is lw x lh
	 * logical pixels; the buffer and everything drawn in it are
	 * width x height device pixels, the logical size times the scale. */
	uint32_t scale120;
	int lw, lh;
	int width, height, pad;
	bool focused;
	bool prev_focused;
	bool need_draw;
	bool closing;
	bool pty_open;
	bool child_done;
	int exit_status;
	int client_fd;
	int prev_cx, prev_cy;
	bool *buf_dirty[2];
	int buf_dirty_rows;
	bool buf_full[2];
	int32_t repeat_rate, repeat_delay;
	uint32_t repeat_code;
	struct timespec repeat_at;
	struct tam_vte_sel sel;
	int ptr_cx, ptr_cy;
	bool ptr_inside;
	uint32_t ptr_buttons;
	uint32_t last_click_time;
	int click_count;
	double axis_acc;
	int paste_fd;
	bool paste_bracketed;
	/* Async OSC 52 clipboard read state. */
	int osc52_fd;
	char *osc52_buf;
	size_t osc52_len;
	size_t osc52_cap;
	bool osc52_st;
	char osc52_target[16];
	bool keys_mode;
	int keys_bar_rows;
	int footer_h;
	bool buf_footer_dirty[2];
	char keys_lines[TL_KEYS_BAR_ROWS][512];
	int keys_count;
	bool buf_bar_dirty[2];
	uint32_t shortcut_code;
	/* Active IME (text-input-v3) preedit state. */
	char *preedit_text;
	int32_t preedit_cbeg, preedit_cend;
	int preedit_y0, preedit_y1;
	/* Synchronized output (DEC 2026) safety timeout. */
	bool sync_armed;
	struct timespec sync_deadline;
	/* Interactive modes (0.2.2): scrollback search, URL hints, notifications. */
	struct tam_vte_search search;
	struct tam_vte_url_mode urls;
	enum tl_notify_policy notify_policy;
	/* 0.3.1 daily-use polish: progress strip, close guard, status bar, fallback title. */
	bool buf_progress_dirty[2];
	bool close_confirm;
	char close_confirm_comm[64];
	bool status_active;
	char status_msg[256];
	struct timespec status_until;
	char applied_title[TAM_VTE_TITLE_MAX];
	bool title_check_needed;
	/* 0.3.2 window header bar, scrollback indicator, and top-right X button. */
	int header_h;
	bool buf_header_dirty[2];
	int prev_view_offset;
	bool ptr_in_header;
	bool ptr_in_footer;
	bool ptr_on_close;
	bool close_btn_pressed;
};

struct tl_pending_client {
	int fd;
	uint8_t *buf;
	size_t len;
	size_t want;
	struct timespec deadline;
};

struct tl_server {
	struct atom_wl_display dpy;
	struct tam_vte_font_cache fonts;
	struct tl_actions actions;
	int listen_fd;
	char socket_path[256];
	struct tl_session *sessions[TL_SERVER_MAX_WINDOWS];
	size_t nsessions;
	struct tl_pending_client pending[TL_SERVER_MAX_PENDING];
	bool stop;
	int last_exit_status;
};

static int sig_pipe[2] = { -1, -1 };

static void on_sigchld(int sig)
{
	(void)sig;
	int saved = errno;
	(void)!write(sig_pipe[1], "c", 1);
	errno = saved;
}

static void on_sigterm(int sig)
{
	(void)sig;
	int saved = errno;
	(void)!write(sig_pipe[1], "t", 1);
	errno = saved;
}

static void on_sigusr1(int sig)
{
	(void)sig;
	int saved = errno;
	(void)!write(sig_pipe[1], "r", 1);
	errno = saved;
}

static void usage(FILE *out)
{
	fputs("usage: tam-last [--server | --client] [-S SOCKET] [-N] [-c CONFIG] [-f FONT]\n"
	      "                [-s POINTS] [-l LAYOUT] [--term NAME] [--osc52 POLICY]\n"
	      "                [--notify POLICY] [--keys] [-e COMMAND [ARG...]]\n"
	      "\n"
	      "      --server       run as a multi-window server with shared font cache\n"
	      "      --client       open a new window on a running server (also tam-last-client)\n"
	      "  -S, --socket PATH  Unix socket path for --server / --client\n"
	      "  -N, --no-wait      in --client mode, exit once the window is created\n"
	      "  -c, --config FILE  configuration file (default: ~/.config/tam-last/tam-last.ini)\n"
	      "  -f, --font FILE    a TrueType font file (default: $TAM_LAST_FONT,\n"
	      "                     then JetBrains Mono, DejaVu Sans Mono, ...)\n"
	      "  -s, --size POINTS  font size (default 9)\n"
	      "  -l, --layout NAME  keyboard layout (default: the session's; 'list' prints them)\n"
	      "      --term NAME    override $TERM (default: tam-last if installed, else xterm-256color)\n"
	      "      --osc52 POLICY clipboard policy: write/copy (default), disabled/none,\n"
	      "                     read/paste, both/copy-paste\n"
	      "      --notify POL   desktop notifications: unfocused (default), yes/always, no/disabled\n"
	      "      --keys         trace every key event to stderr and a bottom bar\n"
	      "  -e COMMAND ...     run COMMAND instead of $SHELL\n"
	      "  -v, --version      print the version\n"
	      "  -h, --help         this help\n", out);
}

static void list_layouts(FILE *out)
{
	for (size_t i = 0; i < tam_vte_layout_count(); i++) {
		const struct tam_vte_layout *l = tam_vte_layout_at(i);
		if (l != NULL)
			fprintf(out, "%s\n", l->name);
	}
}

static void ts_add_ms(struct timespec *t, long ms)
{
	t->tv_sec += ms / 1000;
	t->tv_nsec += (ms % 1000) * 1000000L;
	if (t->tv_nsec >= 1000000000L) {
		t->tv_sec++;
		t->tv_nsec -= 1000000000L;
	}
}

static long ms_until(const struct timespec *t)
{
	struct timespec now;
	clock_gettime(CLOCK_MONOTONIC, &now);
	long ms = (long)(t->tv_sec - now.tv_sec) * 1000 +
		(t->tv_nsec - now.tv_nsec) / 1000000L;
	return ms < 0 ? 0 : ms;
}

static void mark_header_dirty(struct tl_session *a)
{
	a->buf_header_dirty[0] = a->buf_header_dirty[1] = true;
}

static void mark_footer_dirty(struct tl_session *a)
{
	a->buf_footer_dirty[0] = a->buf_footer_dirty[1] = true;
}

static int header_height_for(const struct tl_session *a, int win_h)
{
	if (!a->cfg.header || a->font == NULL)
		return 0;
	int hh = tam_vte_header_height(a->font, a->pad);
	if (win_h > 0 && win_h < hh + a->font->cell_h + 2 * a->pad)
		return 0;
	return hh;
}

/* The close X, as tam-atom's window header places it: 28 logical pixels
 * square, 4 from the right edge. This header is lower, so the square may
 * shrink, by whole pixels on each side so that the X looks the same. */
static struct atom_rect header_close_box(const struct tl_session *a)
{
	int side = (int)((28L * a->scale120 + 60) / 120);
	int x = a->width - (int)((4L * a->scale120 + 60) / 120) - side;
	int over = side - (a->header_h - 1);
	int in = over > 0 ? (over + 1) / 2 : 0;
	side -= 2 * in;
	return (struct atom_rect){ x + in, (a->header_h - 1 - side) / 2,
		side, side };
}

static void draw_header_close(const struct tl_session *a,
	struct atom_buffer *b, int hh)
{
	struct atom_rect r = header_close_box(a);
	if (r.w <= 0 || r.x < 0)
		return;
	struct atom_surface s;
	atom_surface_init(&s, b->pixels, b->width, hh, b->width);
	uint32_t fg = a->term.pal.fg & 0xffffffu;
	if (!a->focused)
		fg = (fg >> 1) & 0x7f7f7fu;
	atom_draw_close(&s, r, a->scale120, 0xff000000u | fg, false,
		a->ptr_on_close, a->close_btn_pressed);
}

static int footer_height_for(const struct tl_session *a, int win_h, int hh)
{
	if (!a->term.footer_on || a->font == NULL)
		return 0;
	int fh = tam_vte_footer_height(a->font, a->pad);
	if (win_h > 0 && win_h - hh < fh + 2 * a->font->cell_h + 2 * a->pad)
		return 0;
	return fh;
}

static void sync_dirty(struct tl_session *a)
{
	int rows = a->term.rows;
	if (a->buf_dirty_rows != rows) {
		for (int i = 0; i < 2; i++) {
			free(a->buf_dirty[i]);
			a->buf_dirty[i] = calloc((size_t)rows, sizeof(bool));
			a->buf_full[i] = true;
		}
		a->buf_dirty_rows = rows;
	}
	if (a->term.full_dirty) {
		a->buf_full[0] = a->buf_full[1] = true;
		a->term.full_dirty = false;
	}
	if (a->term.progress_dirty) {
		a->buf_progress_dirty[0] = a->buf_progress_dirty[1] = true;
		a->term.progress_dirty = false;
	}
	int cur_vo = a->term.alt_screen ? 0 : a->term.view_offset;
	if (cur_vo != a->prev_view_offset) {
		a->prev_view_offset = cur_vo;
		mark_header_dirty(a);
	}
	for (int y = 0; y < rows; y++) {
		if (a->term.dirty_rows[y]) {
			for (int i = 0; i < 2; i++)
				if (a->buf_dirty[i] != NULL)
					a->buf_dirty[i][y] = true;
			a->term.dirty_rows[y] = false;
		}
	}
	if (a->prev_cy != a->term.cy || a->prev_cx != a->term.cx ||
	    a->prev_focused != a->focused) {
		if (a->prev_focused != a->focused) {
			mark_header_dirty(a);
			mark_footer_dirty(a);
		}
		for (int i = 0; i < 2; i++) {
			if (a->buf_dirty[i] == NULL)
				continue;
			if (a->prev_cy >= 0 && a->prev_cy < rows)
				a->buf_dirty[i][a->prev_cy] = true;
			if (a->term.cy >= 0 && a->term.cy < rows)
				a->buf_dirty[i][a->term.cy] = true;
		}
		a->prev_cx = a->term.cx;
		a->prev_cy = a->term.cy;
		a->prev_focused = a->focused;
	}
}

static void mark_rows_dirty(struct tl_session *a, int y0, int y1)
{
	int rows = a->buf_dirty_rows;
	if (y0 < 0)
		y0 = 0;
	if (y1 >= rows)
		y1 = rows - 1;
	for (int i = 0; i < 2; i++) {
		if (a->buf_dirty[i] == NULL)
			continue;
		for (int y = y0; y <= y1; y++)
			a->buf_dirty[i][y] = true;
	}
}

static void update_ime_cursor_rect(struct tl_session *a)
{
	if (!atom_wl_window_has_text_input(&a->win))
		return;
	int dx = a->pad + a->term.cx * a->font->cell_w;
	int dy = a->header_h + a->pad + a->term.cy * a->font->cell_h;
	int dw = a->font->cell_w;
	int dh = a->font->cell_h;
	int32_t lx = (int32_t)(((long)dx * 120) / a->scale120);
	int32_t ly = (int32_t)(((long)dy * 120) / a->scale120);
	int32_t lw = (int32_t)(((long)dw * 120 + a->scale120 - 1) / a->scale120);
	int32_t lh = (int32_t)(((long)dh * 120 + a->scale120 - 1) / a->scale120);
	atom_wl_window_set_cursor_rect(&a->win, lx, ly, lw, lh);
}

static void layout(struct tl_session *a);

static void draw(struct tl_session *a, bool force)
{
	if (!a->win.configured)
		return;
	if (!force && a->term.sync_output) {
		a->need_draw = true;
		return;
	}
	if (atom_wl_window_frame_pending(&a->win) && !force) {
		a->need_draw = true;
		return;
	}
	if (a->term.footer_dirty) {
		a->term.footer_dirty = false;
		mark_footer_dirty(a);
		if (a->term.footer_on != (a->footer_h > 0))
			layout(a);
	}
	sync_dirty(a);
	struct atom_buffer *b = atom_wl_window_buffer(&a->win, a->width,
		a->height);
	if (b == NULL) {
		a->need_draw = true; /* both busy; try again on release */
		return;
	}
	int idx = (b == &a->win.bufs[1]) ? 1 : 0;
	bool full = a->buf_full[idx] || a->buf_dirty[idx] == NULL;
	int hh = a->header_h;
	if (hh < 0 || hh >= b->height)
		hh = 0;
	int fh = a->footer_h;
	if (fh < 0 || hh + fh >= b->height)
		fh = 0;
	uint32_t *term_px = b->pixels + (size_t)hh * (size_t)b->width;
	int term_h = b->height - hh - fh;

	bool header_drawn = false;
	if (hh > 0 && (full || a->buf_header_dirty[idx])) {
		int vo = a->term.alt_screen ? 0 : a->term.view_offset;
		const char *hdr_title = a->applied_title[0] != '\0' ?
			a->applied_title : "tam-last";
		tam_vte_render_header(a->font, &a->term.pal, b->pixels, b->width,
			hh, a->pad, hdr_title, "tam-last v" TL_VERSION, vo, a->focused,
			a->width - header_close_box(a).x);
		draw_header_close(a, b, hh);
		a->buf_header_dirty[idx] = false;
		header_drawn = true;
	}

	bool show_preedit = a->preedit_text != NULL &&
		a->preedit_text[0] != '\0' &&
		(a->term.alt_screen || a->term.view_offset == 0);
	if (show_preedit && !full && a->buf_dirty[idx] != NULL) {
		int y0 = a->preedit_y0 >= 0 ? a->preedit_y0 : a->term.cy;
		int y1 = a->preedit_y1 >= 0 ? a->preedit_y1 : a->term.cy;
		if (a->term.cy < y0)
			y0 = a->term.cy;
		if (a->term.cy > y1)
			y1 = a->term.cy;
		for (int y = y0; y <= y1 && y < a->buf_dirty_rows; y++)
			if (y >= 0)
				a->buf_dirty[idx][y] = true;
	}
	bool tree_shown = false;
	if (a->cfg.wallpaper && a->tree_font != NULL && !a->term.alt_screen &&
	    a->font->cell_w > 0 && a->font->cell_h > 0 &&
	    a->tree_font->cell_w > 0 && a->tree_font->cell_h > 0) {
		int grid_w = a->term.cols * a->font->cell_w;
		int grid_h = a->term.rows * a->font->cell_h;
		int tw = TAM_VTE_WALLPAPER_COLS * a->tree_font->cell_w;
		int th = TAM_VTE_WALLPAPER_ROWS * a->tree_font->cell_h;
		if (tw > 0 && th > 0 && tw <= grid_w && th <= grid_h) {
			int tree_y0 = a->pad + (grid_h - th) / 2;
			int start_row = tam_vte_backdrop_start_row(&a->term);
			tree_shown = (tree_y0 >=
				a->pad + start_row * a->font->cell_h);
		}
	}
	if (tree_shown != a->prev_tree_shown[idx]) {
		full = true;
		a->prev_tree_shown[idx] = tree_shown;
	}
	tam_vte_render_rows(&a->term, a->font, &a->term.pal, term_px, b->width,
		term_h, a->pad, a->focused, &a->sel,
		a->search.active ? &a->search : NULL, a->buf_dirty[idx], full);
	if (tree_shown)
		tam_vte_render_backdrop_tree(&a->term, a->font, a->tree_font,
			&a->term.pal, term_px, b->width, term_h, a->pad,
			a->focused, &a->sel,
			a->search.active ? &a->search : NULL,
			a->buf_dirty[idx], full,
			TAM_VTE_WALLPAPER_LEAF_RGB,
			TAM_VTE_WALLPAPER_TRUNK_RGB);
	if (a->urls.active)
		tam_vte_render_urls(&a->term, a->font, &a->term.pal, term_px,
			b->width, term_h, a->pad, &a->urls);
	if (a->search.active || a->urls.active || a->close_confirm ||
	    a->status_active) {
		char bar[512];
		if (a->search.active)
			tam_vte_search_format_bar(&a->search, bar, sizeof(bar));
		else if (a->urls.active)
			tam_vte_url_format_bar(&a->urls, bar, sizeof(bar));
		else if (a->close_confirm)
			snprintf(bar, sizeof(bar),
				"Running: %s — close again or press y to force close, Esc/n to cancel",
				a->close_confirm_comm[0] != '\0' ?
				a->close_confirm_comm : "command");
		else
			snprintf(bar, sizeof(bar), "%s", a->status_msg);
		tam_vte_render_bar(a->font, &a->term.pal, term_px, b->width,
			term_h, a->pad, a->term.rows - 1, a->term.cols, bar);
		if (!full && a->buf_dirty[idx] != NULL && a->term.rows > 0)
			a->buf_dirty[idx][a->term.rows - 1] = true;
	}
	int prog_h = 0;
	if (full || a->buf_progress_dirty[idx] ||
	    a->term.progress_state != TAM_VTE_PROGRESS_NONE) {
		prog_h = tam_vte_render_progress(&a->term, a->font, &a->term.pal,
			term_px, b->width, term_h);
		a->buf_progress_dirty[idx] = false;
	}
	if (show_preedit) {
		struct tam_vte_preedit pe = {
			a->preedit_text, a->preedit_cbeg, a->preedit_cend
		};
		int last_y = tam_vte_render_preedit(&a->term, a->font, &a->term.pal,
			term_px, b->width, term_h, a->pad, &pe);
		if (last_y >= 0) {
			a->preedit_y0 = a->term.cy;
			a->preedit_y1 = last_y;
			if (!full && a->buf_dirty[idx] != NULL) {
				for (int y = a->preedit_y0;
				     y <= last_y && y < a->buf_dirty_rows; y++)
					if (y >= 0)
						a->buf_dirty[idx][y] = true;
			}
		}
	} else {
		a->preedit_y0 = a->preedit_y1 = -1;
	}
	update_ime_cursor_rect(a);
	bool bar_drawn = false;
	if (a->keys_mode && a->keys_bar_rows > 0 &&
	    (full || a->buf_bar_dirty[idx])) {
		for (int r = 0; r < a->keys_bar_rows; r++) {
			const char *text = r < a->keys_count ?
				a->keys_lines[r] : "";
			tam_vte_render_bar(a->font, &a->term.pal, term_px, b->width,
				term_h, a->pad, a->term.rows + r,
				a->term.cols, text);
		}
		a->buf_bar_dirty[idx] = false;
		bar_drawn = true;
	}
	bool footer_drawn = false;
	if (fh > 0 && (full || a->buf_footer_dirty[idx])) {
		uint32_t *footer_px = b->pixels +
			(size_t)(b->height - fh) * (size_t)b->width;
		tam_vte_render_footer(a->font, &a->term.pal, footer_px, b->width,
			fh, a->pad, a->term.footer_left, a->term.footer_right,
			a->focused);
		a->buf_footer_dirty[idx] = false;
		footer_drawn = true;
	}

	struct atom_wl_rect rects[64];
	size_t nrects = 0;
	if (!full) {
		int cw = a->font->cell_w, ch = a->font->cell_h;
		int y = 0;
		bool overflow = false;
		while (y < a->term.rows) {
			if (!a->buf_dirty[idx][y]) {
				y++;
				continue;
			}
			int y0 = y;
			while (y < a->term.rows && a->buf_dirty[idx][y])
				y++;
			if (nrects == sizeof(rects) / sizeof(rects[0])) {
				nrects = 0;
				overflow = true;
				break;
			}
			rects[nrects++] = (struct atom_wl_rect){
				a->pad, hh + a->pad + y0 * ch,
				a->term.cols * cw, (y - y0) * ch
			};
		}
		if (bar_drawn && !overflow) {
			if (nrects == sizeof(rects) / sizeof(rects[0])) {
				nrects = 0;
				overflow = true;
			} else {
				rects[nrects++] = (struct atom_wl_rect){
					0, hh + a->pad + a->term.rows * ch,
					a->width, a->keys_bar_rows * ch
				};
			}
		}
		if (footer_drawn && !overflow) {
			if (nrects == sizeof(rects) / sizeof(rects[0])) {
				nrects = 0;
				overflow = true;
			} else {
				rects[nrects++] = (struct atom_wl_rect){
					0, b->height - fh, a->width, fh
				};
			}
		}
		if (prog_h > 0 && !overflow) {
			if (nrects == sizeof(rects) / sizeof(rects[0])) {
				nrects = 0;
				overflow = true;
			} else {
				rects[nrects++] = (struct atom_wl_rect){
					0, hh, a->width, prog_h
				};
			}
		}
		if (header_drawn && !overflow) {
			if (nrects == sizeof(rects) / sizeof(rects[0])) {
				nrects = 0;
			} else {
				rects[nrects++] = (struct atom_wl_rect){
					0, 0, a->width, hh
				};
			}
		}
	}
	atom_wl_window_present_damage(&a->win, b, a->lw, a->lh, rects, nrects);
	a->buf_full[idx] = false;
	if (a->buf_dirty[idx] != NULL)
		memset(a->buf_dirty[idx], 0,
			(size_t)a->buf_dirty_rows * sizeof(bool));
	a->need_draw = false;
	a->term.dirty = false;
}

static void trace_append_line(struct tl_session *a, const char *line)
{
	fputs(line, stderr);
	fputc('\n', stderr);
	fflush(stderr);
	int cap = a->keys_bar_rows > 0 ? a->keys_bar_rows : TL_KEYS_BAR_ROWS;
	if (cap > TL_KEYS_BAR_ROWS)
		cap = TL_KEYS_BAR_ROWS;
	if (a->keys_count >= cap) {
		for (int i = 1; i < cap; i++)
			memcpy(a->keys_lines[i - 1], a->keys_lines[i],
				sizeof(a->keys_lines[0]));
		a->keys_count = cap - 1;
	}
	snprintf(a->keys_lines[a->keys_count++], sizeof(a->keys_lines[0]),
		"%s", line);
	a->buf_bar_dirty[0] = a->buf_bar_dirty[1] = true;
	a->need_draw = true;
}

/* The session's active layout group. */
static uint32_t session_group(const struct atom_wl_display *d)
{
	return d->group < d->keymap.group_count ? d->group : 0;
}

/* The Compose key: Menu, or a key the session's compose: option chose. */
static bool composes(const struct tl_session *a, uint32_t code)
{
	const struct atom_wl_display *d = a->win.dpy;
	if (code == TAM_VTE_KEY_COMPOSE)
		return true;
	return d != NULL && d->keymap.group_count != 0 &&
		tam_keymap_key_sym_by_level(&d->keymap, code, session_group(d),
			0) == TAM_KEYSYM_Multi_key;
}

/* The modifiers held. A key that composes is not one of them. */
static unsigned session_mods(const struct tl_session *a)
{
	static const uint32_t keys[] = {
		TAM_VTE_KEY_RIGHTALT, TAM_VTE_KEY_LEFTMETA,
		TAM_VTE_KEY_RIGHTMETA, TAM_VTE_KEY_RIGHTCTRL,
	};
	struct tam_vte_kbd k = a->kbd;
	for (size_t i = 0; i < sizeof(keys) / sizeof(keys[0]); i++)
		if (composes(a, keys[i]))
			tam_vte_kbd_key(&k, keys[i], false);
	return tam_vte_kbd_mods(&k);
}

/* Take the layout of the session's active group, unless one was named. A
 * change drops a pending Compose or dead-key sequence. */
static void follow_session_layout(struct tl_session *a)
{
	if (!a->follow_layout)
		return;
	const struct atom_wl_display *d = a->win.dpy;
	const struct tam_vte_layout *l = NULL;
	if (d != NULL && d->keymap.group_count != 0)
		l = tam_vte_layout_find(tam_keymap_group_name(&d->keymap,
			session_group(d)));
	if (l == NULL)
		l = tam_vte_layout_default();
	if (l == a->key_layout)
		return;
	a->key_layout = l;
	tam_vte_kbd_set_layout(&a->kbd, l);
	tam_vte_compose_reset(&a->compose);
}

static void trace_key(struct tl_session *a, uint32_t code, enum tam_vte_key_event ev,
	const struct tam_vte_key_modes *m, const char *seq, size_t n,
	const char *note)
{
	char line[512];
	tam_vte_key_trace_format(line, sizeof(line), code, session_mods(a),
		ev, m, seq, n, note);
	trace_append_line(a, line);
}

static void trace_ime(struct tl_session *a, const char *kind, const char *text,
	size_t len, int32_t cbeg, int32_t cend)
{
	char line[512];
	tam_vte_key_trace_ime(line, sizeof(line), kind, text, len, cbeg, cend);
	trace_append_line(a, line);
}

static struct tam_vte_key_modes key_modes(const struct tl_session *a)
{
	struct tam_vte_key_modes m = {
		a->term.app_cursor, a->term.app_keypad, a->kbd.num, a->kbd.caps,
		tam_vte_term_kitty_kbd_flags(&a->term), a->key_layout,
	};
	return m;
}

static void trace_shortcut(struct tl_session *a, uint32_t code,
	const char *note)
{
	a->shortcut_code = code;
	if (!a->keys_mode)
		return;
	struct tam_vte_key_modes m = key_modes(a);
	trace_key(a, code, TAM_VTE_KEY_PRESS, &m, NULL, 0, note);
}

static void send_key(struct tl_session *a, uint32_t code, enum tam_vte_key_event ev)
{
	struct tam_vte_key_modes m = key_modes(a);
	char seq[TAM_VTE_KEY_SEQ_MAX];
	size_t n = tam_vte_key_encode_event(code, session_mods(a), ev, &m, seq);
	if (n > 0)
		(void)tam_vte_pty_queue(&a->pty, seq, n);
	if (a->keys_mode)
		trace_key(a, code, ev, &m, seq, n, NULL);
}

/* Logical to device pixels, rounded as fractional-scale-v1 asks. */
static int to_device(const struct tl_session *a, int v)
{
	return (int)(((long)v * a->scale120 + 60) / 120);
}

static int to_logical(const struct tl_session *a, int v)
{
	return (int)(((long)v * 120 + a->scale120 - 1) / a->scale120);
}

/* Acquire or drop the cached font for the subdued Large Tamlinux tree
 * wallpaper so it scales with the terminal content area and output DPI. */
static void update_tree_font(struct tl_session *a, int term_h)
{
	if (!a->cfg.wallpaper || term_h <= 0 || a->font_path[0] == '\0') {
		if (a->tree_font != NULL) {
			tam_vte_font_cache_release(&a->srv->fonts, a->tree_font);
			a->tree_font = NULL;
			a->tree_font_path[0] = '\0';
			a->tree_pt_tenths = 0;
			a->tree_dpi = 0;
			a->buf_full[0] = a->buf_full[1] = true;
		}
		return;
	}
	int term_lh = to_logical(a, term_h);
	int pt_tenths = tam_vte_wallpaper_pt_tenths(term_lh);
	int dpi = (int)((96L * a->scale120 + 60) / 120);
	if (a->tree_font != NULL && a->tree_pt_tenths == pt_tenths &&
	    a->tree_dpi == dpi && strcmp(a->tree_font_path, a->font_path) == 0)
		return;

	struct tam_vte_font_key key;
	memset(&key, 0, sizeof(key));
	snprintf(key.path, sizeof(key.path), "%s", a->font_path);
	key.pt_tenths = pt_tenths;
	key.dpi = dpi;
	char err[300];
	struct tam_vte_font *nf = tam_vte_font_cache_acquire(&a->srv->fonts,
		&key, err, sizeof(err));
	if (nf == NULL)
		return;
	if (a->tree_font != NULL)
		tam_vte_font_cache_release(&a->srv->fonts, a->tree_font);
	a->tree_font = nf;
	snprintf(a->tree_font_path, sizeof(a->tree_font_path), "%s", a->font_path);
	a->tree_pt_tenths = pt_tenths;
	a->tree_dpi = dpi;
	a->buf_full[0] = a->buf_full[1] = true;
}

/* Fit the grid to the window's logical size at the current scale. */
static void layout(struct tl_session *a)
{
	a->pad = to_device(a, a->pad_logical);
	a->width = to_device(a, a->lw);
	a->height = to_device(a, a->lh);
	int old_hh = a->header_h;
	a->header_h = header_height_for(a, a->height);
	if (old_hh != a->header_h)
		a->buf_full[0] = a->buf_full[1] = true;
	int old_fh = a->footer_h;
	int fh = footer_height_for(a, a->height, a->header_h);
	int term_h = a->height - a->header_h - fh;
	int cols = (a->width - 2 * a->pad) / a->font->cell_w;
	int total_rows = (term_h - 2 * a->pad) / a->font->cell_h;
	int bar_rows = 0;
	if (a->keys_mode && total_rows > 1) {
		bar_rows = total_rows - 1;
		if (bar_rows > TL_KEYS_BAR_ROWS)
			bar_rows = TL_KEYS_BAR_ROWS;
	}
	/* Drop the footer if --keys leaves fewer than two grid rows. */
	if (fh > 0 && total_rows - bar_rows < 2) {
		fh = 0;
		term_h = a->height - a->header_h;
		total_rows = (term_h - 2 * a->pad) / a->font->cell_h;
		bar_rows = 0;
		if (a->keys_mode && total_rows > 1) {
			bar_rows = total_rows - 1;
			if (bar_rows > TL_KEYS_BAR_ROWS)
				bar_rows = TL_KEYS_BAR_ROWS;
		}
	}
	a->keys_bar_rows = bar_rows;
	a->footer_h = fh;
	if (old_fh != a->footer_h)
		a->buf_full[0] = a->buf_full[1] = true;
	update_tree_font(a, term_h);
	int rows = total_rows - bar_rows;
	if (cols < 1)
		cols = 1;
	if (rows < 1)
		rows = 1;
	if (cols != a->term.cols || rows != a->term.rows) {
		if (tam_vte_term_resize(&a->term, cols, rows) == 0)
			tam_vte_pty_resize(&a->pty, cols, rows, a->width, term_h);
	}
}

static void on_configure(void *ud, int width, int height)
{
	struct tl_session *a = ud;
	if (width <= 0 || height <= 0) {
		int want_rows = a->term.rows +
			(a->keys_mode ? TL_KEYS_BAR_ROWS : 0);
		int pad_dev = to_device(a, a->pad_logical);
		int hh = a->cfg.header ? tam_vte_header_height(a->font, pad_dev) : 0;
		int fh = a->term.footer_on ?
			tam_vte_footer_height(a->font, pad_dev) : 0;
		width = to_logical(a, a->term.cols * a->font->cell_w +
			2 * pad_dev);
		height = to_logical(a, hh + fh + want_rows * a->font->cell_h +
			2 * pad_dev);
	}
	a->lw = width;
	a->lh = height;
	layout(a);
	draw(a, true);
}

static void build_font_key(const struct tl_session *a, struct tam_vte_font_key *key)
{
	memset(key, 0, sizeof(*key));
	snprintf(key->path, sizeof(key->path), "%s", a->font_path);
	snprintf(key->bold, sizeof(key->bold), "%s", a->cfg.font_bold);
	snprintf(key->italic, sizeof(key->italic), "%s", a->cfg.font_italic);
	snprintf(key->bold_italic, sizeof(key->bold_italic), "%s",
		a->cfg.font_bold_italic);
	snprintf(key->fallback, sizeof(key->fallback), "%s",
		a->cfg.font_fallback);
	key->pt_tenths = (int)(a->pt * 10.0f + 0.5f);
	key->dpi = (int)((96L * a->scale120 + 60) / 120);
}

static void on_scale(void *ud, uint32_t scale120)
{
	struct tl_session *a = ud;
	if (scale120 == a->scale120)
		return;
	uint32_t old_scale = a->scale120;
	a->scale120 = scale120;
	struct tam_vte_font_key key;
	build_font_key(a, &key);
	char err[300];
	struct tam_vte_font *nf = tam_vte_font_cache_acquire(&a->srv->fonts, &key, err,
		sizeof(err));
	if (nf == NULL) {
		fprintf(stderr, "tam-last: %s\n", err);
		a->scale120 = old_scale;
		return;
	}
	struct tam_vte_font *old_font = a->font;
	a->font = nf;
	tam_vte_font_cache_release(&a->srv->fonts, old_font);
	layout(a);
	a->term.full_dirty = true;
	a->term.dirty = true;
	draw(a, true);
}

static void on_close(void *ud)
{
	struct tl_session *a = ud;
	if (a->cfg.confirm_close && a->pty_open && !a->child_done &&
	    !a->close_confirm) {
		char fg[64];
		if (tam_vte_pty_has_fg_child(&a->pty, fg, sizeof(fg))) {
			a->close_confirm = true;
			snprintf(a->close_confirm_comm,
				sizeof(a->close_confirm_comm), "%s", fg);
			a->status_active = false;
			if (a->term.rows > 0)
				mark_rows_dirty(a, a->term.rows - 1,
					a->term.rows - 1);
			draw(a, false);
			return;
		}
	}
	a->close_confirm = false;
	a->closing = true;
}

static void on_frame(void *ud)
{
	struct tl_session *a = ud;
	if (a->need_draw || a->term.dirty)
		draw(a, false);
}

static void update_cursor_shape(struct tl_session *a)
{
	if (a->ptr_in_header) {
		atom_wl_window_set_cursor(&a->win, a->ptr_on_close ?
			ATOM_CURSOR_SHAPE_POINTER : ATOM_CURSOR_SHAPE_DEFAULT);
		return;
	}
	if (a->ptr_in_footer) {
		atom_wl_window_set_cursor(&a->win, ATOM_CURSOR_SHAPE_DEFAULT);
		return;
	}
	bool mouse_app = a->term.mouse_mode != TAM_VTE_MOUSE_NONE &&
		!(session_mods(a) & TAM_VTE_MOD_SHIFT);
	uint32_t shape = mouse_app ? ATOM_CURSOR_SHAPE_DEFAULT :
		a->term.hover_link_id != 0 ? ATOM_CURSOR_SHAPE_POINTER :
		ATOM_CURSOR_SHAPE_TEXT;
	atom_wl_window_set_cursor(&a->win, shape);
}

static void send_osc52_reply(struct tl_session *a, const char *target, bool st,
	const void *data, size_t len)
{
	char *b64 = NULL;
	size_t b64_len = 0;
	if (tam_vte_base64_encode(data, len, &b64, &b64_len) != 0)
		return;
	char hdr[32];
	int hlen = snprintf(hdr, sizeof(hdr), "\033]52;%s;", target);
	if (hlen > 0 && (size_t)hlen < sizeof(hdr)) {
		(void)tam_vte_pty_queue(&a->pty, hdr, (size_t)hlen);
		if (b64_len > 0)
			(void)tam_vte_pty_queue(&a->pty, b64, b64_len);
		if (st)
			(void)tam_vte_pty_queue(&a->pty, "\033\\", 2);
		else
			(void)tam_vte_pty_queue(&a->pty, "\007", 1);
	}
	free(b64);
}

static void finish_osc52_read(struct tl_session *a)
{
	send_osc52_reply(a, a->osc52_target, a->osc52_st,
		a->osc52_buf != NULL ? a->osc52_buf : "", a->osc52_len);
	if (a->osc52_fd >= 0) {
		close(a->osc52_fd);
		a->osc52_fd = -1;
	}
	a->osc52_len = 0;
}

static void drain_osc52_read(struct tl_session *a)
{
	char buf[4096];
	for (;;) {
		ssize_t n = read(a->osc52_fd, buf, sizeof(buf));
		if (n > 0) {
			if (a->osc52_len < TL_OSC52_READ_MAX) {
				size_t take = (size_t)n;
				if (a->osc52_len + take > TL_OSC52_READ_MAX)
					take = TL_OSC52_READ_MAX - a->osc52_len;
				if (a->osc52_len + take > a->osc52_cap) {
					size_t ncap = a->osc52_cap == 0 ? 4096 :
						a->osc52_cap * 2;
					while (ncap < a->osc52_len + take)
						ncap *= 2;
					if (ncap > TL_OSC52_READ_MAX)
						ncap = TL_OSC52_READ_MAX;
					char *nb = realloc(a->osc52_buf, ncap);
					if (nb != NULL) {
						a->osc52_buf = nb;
						a->osc52_cap = ncap;
					} else {
						take = 0;
					}
				}
				if (take > 0) {
					memcpy(a->osc52_buf + a->osc52_len, buf,
						take);
					a->osc52_len += take;
				}
			}
			continue;
		}
		if (n < 0 && errno == EINTR)
			continue;
		if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK))
			return;
		finish_osc52_read(a);
		return;
	}
}

static void format_short_cwd(const char *cwd, char *out, size_t cap)
{
	if (out == NULL || cap == 0)
		return;
	out[0] = '\0';
	if (cwd == NULL || cwd[0] == '\0')
		return;
	const char *home = getenv("HOME");
	if (home != NULL && home[0] != '\0') {
		size_t hlen = strlen(home);
		while (hlen > 1 && home[hlen - 1] == '/')
			hlen--;
		size_t clen = strlen(cwd);
		while (clen > 1 && cwd[clen - 1] == '/')
			clen--;
		if (clen == hlen && strncmp(cwd, home, hlen) == 0) {
			snprintf(out, cap, "~");
			return;
		}
	}
	size_t clen = strlen(cwd);
	while (clen > 1 && cwd[clen - 1] == '/')
		clen--;
	if (clen == 1 && cwd[0] == '/') {
		snprintf(out, cap, "/");
		return;
	}
	const char *base = cwd;
	for (size_t i = clen; i > 0; i--) {
		if (cwd[i - 1] == '/') {
			base = cwd + i;
			clen -= i;
			break;
		}
	}
	snprintf(out, cap, "%.*s", (int)clen, base);
}

static void update_window_title(struct tl_session *a)
{
	char want[TAM_VTE_TITLE_MAX];
	if (a->term.title[0] != '\0') {
		snprintf(want, sizeof(want), "%s", a->term.title);
	} else {
		char fg[64];
		fg[0] = '\0';
		bool has_comm = false;
		if (a->pty_open && !a->child_done) {
			has_comm = tam_vte_pty_has_fg_child(&a->pty, fg, sizeof(fg));
			if (!has_comm)
				has_comm = tam_vte_pty_read_proc_comm(a->pty.pid,
					NULL, fg, sizeof(fg)) == 0;
		}
		char proc_cwd[512];
		proc_cwd[0] = '\0';
		const char *cwd = a->term.cwd;
		if ((cwd == NULL || cwd[0] == '\0') &&
		    a->pty_open && !a->child_done) {
			pid_t target = tam_vte_pty_fg_pgrp(&a->pty);
			if (target <= 0)
				target = a->pty.pid;
			if (tam_vte_pty_read_proc_cwd(target, NULL, proc_cwd,
				    sizeof(proc_cwd)) == 0)
				cwd = proc_cwd;
		}
		char short_cwd[128];
		format_short_cwd(cwd, short_cwd, sizeof(short_cwd));
		if (has_comm && short_cwd[0] != '\0') {
			snprintf(want, sizeof(want), "%s \xe2\x80\x94 %s",
				fg, short_cwd);
		} else {
			tam_vte_title_format_fallback("tam-last", has_comm ? fg : NULL, cwd,
				want, sizeof(want));
		}
	}
	if (strcmp(want, a->applied_title) != 0) {
		snprintf(a->applied_title, sizeof(a->applied_title), "%s", want);
		atom_wl_window_set_title(&a->win, want);
		mark_header_dirty(a);
		a->need_draw = true;
	}
	a->title_check_needed = false;
}

static void show_status(struct tl_session *a, const char *msg)
{
	snprintf(a->status_msg, sizeof(a->status_msg), "%s", msg);
	a->status_active = true;
	clock_gettime(CLOCK_MONOTONIC, &a->status_until);
	ts_add_ms(&a->status_until, 3000);
	if (a->term.rows > 0)
		mark_rows_dirty(a, a->term.rows - 1, a->term.rows - 1);
	draw(a, false);
}

static void mkdir_p_leaf(const char *dir)
{
	char tmp[512];
	size_t n = strlen(dir);
	if (n == 0 || n >= sizeof(tmp))
		return;
	memcpy(tmp, dir, n + 1);
	for (size_t i = 1; i < n; i++) {
		if (tmp[i] == '/') {
			tmp[i] = '\0';
			(void)mkdir(tmp, 0700);
			tmp[i] = '/';
		}
	}
	(void)mkdir(tmp, 0700);
}

static void save_scrollback(struct tl_session *a)
{
	char dir[384];
	const char *xdg = getenv("XDG_STATE_HOME");
	const char *home = getenv("HOME");
	if (xdg != NULL && xdg[0] == '/')
		snprintf(dir, sizeof(dir), "%s/tam-last", xdg);
	else if (home != NULL && home[0] == '/')
		snprintf(dir, sizeof(dir), "%s/.local/state/tam-last", home);
	else
		snprintf(dir, sizeof(dir), "/tmp");
	mkdir_p_leaf(dir);

	time_t now = time(NULL);
	struct tm tm;
	localtime_r(&now, &tm);
	char stamp[32];
	strftime(stamp, sizeof(stamp), "%Y%m%d-%H%M%S", &tm);

	char path[512];
	int rc = -1;
	for (int seq = 0; seq < 100; seq++) {
		if (seq == 0)
			snprintf(path, sizeof(path), "%s/tam-last-%s.txt",
				dir, stamp);
		else
			snprintf(path, sizeof(path), "%s/tam-last-%s-%d.txt",
				dir, stamp, seq);
		rc = tam_vte_term_save_text(&a->term, path);
		if (rc == 0 || errno != EEXIST)
			break;
	}
	char msg[256];
	if (rc == 0)
		snprintf(msg, sizeof(msg), "saved: %.240s", path);
	else
		snprintf(msg, sizeof(msg), "save failed: %.230s", strerror(errno));
	show_status(a, msg);
}

static void handle_term_osc(struct tl_session *a)
{
	if (a->term.title_dirty || a->title_check_needed) {
		a->term.title_dirty = false;
		update_window_title(a);
	}
	if (a->term.osc52_write_pending) {
		const char *data = a->term.osc52_write_data != NULL ?
			a->term.osc52_write_data : "";
		if (a->term.osc52_write_clip)
			atom_wl_window_set_clipboard(&a->win, data,
				a->term.osc52_write_len);
		if (a->term.osc52_write_prim)
			atom_wl_window_set_primary(&a->win, data,
				a->term.osc52_write_len);
		tam_vte_term_osc52_clear_write(&a->term);
	}
	if (a->term.osc52_read_pending) {
		a->term.osc52_read_pending = false;
		if (a->osc52_fd >= 0) {
			close(a->osc52_fd);
			a->osc52_fd = -1;
		}
		int fd = atom_wl_window_paste(&a->win, a->term.osc52_read_prim);
		if (fd >= 0) {
			a->osc52_fd = fd;
			a->osc52_len = 0;
			a->osc52_st = a->term.osc52_read_st;
			snprintf(a->osc52_target, sizeof(a->osc52_target),
				"%s", a->term.osc52_read_target);
		} else {
			const struct atom_wl_display *dpy = &a->srv->dpy;
			const char *local = a->term.osc52_read_prim ?
				dpy->prim_text : dpy->clip_text;
			size_t local_len = a->term.osc52_read_prim ?
				dpy->prim_len : dpy->clip_len;
			send_osc52_reply(a, a->term.osc52_read_target,
				a->term.osc52_read_st,
				local != NULL ? local : "",
				local != NULL ? local_len : 0);
		}
	}
	if (a->term.notify.pending) {
		bool allow = false;
		if (a->notify_policy == TL_NOTIFY_ALWAYS)
			allow = !a->term.notify.only_unfocused || !a->focused;
		else if (a->notify_policy == TL_NOTIFY_UNFOCUSED)
			allow = !a->focused;
		if (allow)
			(void)tl_action_notify(&a->srv->actions,
				&a->term.notify, NULL, 0);
		tam_vte_term_notify_clear(&a->term);
	}
}

static void start_paste(struct tl_session *a, bool primary)
{
	if (a->paste_fd >= 0) {
		close(a->paste_fd);
		a->paste_fd = -1;
	}
	int fd = atom_wl_window_paste(&a->win, primary);
	if (fd < 0 && primary)
		fd = atom_wl_window_paste(&a->win, false);
	if (fd < 0)
		return;
	a->paste_fd = fd;
	a->paste_bracketed = a->term.bracketed_paste;
	if (a->paste_bracketed)
		(void)tam_vte_pty_queue(&a->pty, "\033[200~", 6);
}

static void queue_paste_chunk(struct tl_session *a, const char *data,
	size_t len, bool bracketed)
{
	if (!bracketed) {
		(void)tam_vte_pty_queue(&a->pty, data, len);
		return;
	}
	char buf[4096];
	size_t off = 0;
	while (off < len) {
		size_t chunk = len - off;
		if (chunk > sizeof(buf))
			chunk = sizeof(buf);
		for (size_t i = 0; i < chunk; i++)
			buf[i] = data[off + i] == '\033' ? ' ' : data[off + i];
		(void)tam_vte_pty_queue(&a->pty, buf, chunk);
		off += chunk;
	}
}

static void paste_text(struct tl_session *a, const char *text, size_t len)
{
	bool bracketed = a->term.bracketed_paste;
	if (bracketed)
		(void)tam_vte_pty_queue(&a->pty, "\033[200~", 6);
	queue_paste_chunk(a, text, len, bracketed);
	if (bracketed)
		(void)tam_vte_pty_queue(&a->pty, "\033[201~", 6);
}

/* True when committed text holds a newline or other control character
 * (C0 0x00..0x1f, DEL 0x7f, or UTF-8 C1 U+0080..U+009f) and must go
 * through the paste path rather than raw PTY queueing. */
static bool text_needs_paste(const char *text, size_t len)
{
	for (size_t i = 0; i < len; i++) {
		unsigned char c = (unsigned char)text[i];
		if (c < 0x20u || c == 0x7fu)
			return true;
		if (c == 0xc2u && i + 1 < len) {
			unsigned char next = (unsigned char)text[i + 1];
			if (next >= 0x80u && next <= 0x9fu)
				return true;
		}
	}
	return false;
}

static void drain_paste(struct tl_session *a)
{
	char buf[4096];
	for (;;) {
		ssize_t n = read(a->paste_fd, buf, sizeof(buf));
		if (n > 0) {
			queue_paste_chunk(a, buf, (size_t)n,
				a->paste_bracketed);
			continue;
		}
		if (n < 0 && errno == EINTR)
			continue;
		if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK))
			return;
		if (a->paste_bracketed)
			(void)tam_vte_pty_queue(&a->pty, "\033[201~", 6);
		a->paste_bracketed = false;
		close(a->paste_fd);
		a->paste_fd = -1;
		return;
	}
}

static bool mouse_reporting(const struct tl_session *a)
{
	return a->term.mouse_mode != TAM_VTE_MOUSE_NONE &&
		!(session_mods(a) & TAM_VTE_MOD_SHIFT);
}

static void ptr_to_cell(const struct tl_session *a, double lx, double ly,
	int *cx, int *cy)
{
	double dx = lx * (double)a->scale120 / 120.0;
	double dy = ly * (double)a->scale120 / 120.0;
	int x = (int)((dx - a->pad) / a->font->cell_w);
	int y = (int)((dy - (a->header_h + a->pad)) / a->font->cell_h);
	if (x < 0)
		x = 0;
	if (x >= a->term.cols)
		x = a->term.cols - 1;
	if (y < 0)
		y = 0;
	if (y >= a->term.rows)
		y = a->term.rows - 1;
	*cx = x;
	*cy = y;
}

static bool update_header_pointer(struct tl_session *a, double lx, double ly)
{
	double dx = lx * (double)a->scale120 / 120.0;
	double dy = ly * (double)a->scale120 / 120.0;
	bool in_hdr = a->header_h > 0 && dy >= 0.0 && dy < (double)a->header_h;
	bool in_ftr = a->footer_h > 0 &&
		dy >= (double)(a->height - a->footer_h) &&
		dy < (double)a->height;
	bool on_close = false;
	if (in_hdr) {
		/* The whole corner presses the X, not only its square. */
		on_close = dx >= (double)header_close_box(a).x &&
			dx < (double)a->width;
	}
	bool changed = (in_hdr != a->ptr_in_header) ||
		(in_ftr != a->ptr_in_footer) ||
		(on_close != a->ptr_on_close);
	if (on_close != a->ptr_on_close) {
		a->ptr_on_close = on_close;
		mark_header_dirty(a);
		a->need_draw = true;
	}
	a->ptr_in_header = in_hdr;
	a->ptr_in_footer = in_ftr;
	return changed;
}

static int mouse_mod_bits(const struct tl_session *a)
{
	unsigned m = session_mods(a);
	int bits = 0;
	if (m & TAM_VTE_MOD_SHIFT)
		bits |= 4;
	if (m & TAM_VTE_MOD_ALT)
		bits |= 8;
	if (m & TAM_VTE_MOD_CTRL)
		bits |= 16;
	return bits;
}

static void send_mouse(struct tl_session *a, int cb, int cx, int cy,
	bool release)
{
	cb |= mouse_mod_bits(a);
	if (a->term.mouse_sgr) {
		char buf[48];
		int n = snprintf(buf, sizeof(buf), "\033[<%d;%d;%d%c",
			cb, cx + 1, cy + 1, release ? 'm' : 'M');
		if (n > 0)
			(void)tam_vte_pty_queue(&a->pty, buf, (size_t)n);
		return;
	}
	if (release)
		cb = (cb & ~3) | 3;
	int x = cx + 1, y = cy + 1;
	if (x > 223)
		x = 223;
	if (y > 223)
		y = 223;
	unsigned char pkt[6] = {
		0x1b, '[', 'M',
		(unsigned char)(32 + cb),
		(unsigned char)(32 + x),
		(unsigned char)(32 + y),
	};
	(void)tam_vte_pty_queue(&a->pty, pkt, sizeof(pkt));
}

static int view_abs_y(const struct tl_session *a, int cy)
{
	int sb = a->term.alt_screen ? 0 : a->term.sb_len;
	int vo = a->term.alt_screen ? 0 : a->term.view_offset;
	return sb - vo + cy;
}

/* A key press that types no character ends a pending Compose or dead-key
 * sequence. Returns true when the key did only that: Backspace takes back
 * the sequence instead of a character. Escape is handled in on_key. */
static bool end_sequence(struct tl_session *a, uint32_t code, unsigned mods)
{
	if (!tam_vte_compose_active(&a->compose) || tam_vte_key_is_modifier(code) ||
	    code == TAM_VTE_KEY_ESC)
		return false;
	struct tam_vte_key_modes m = key_modes(a);
	bool shortcut = (mods & (TAM_VTE_MOD_CTRL | TAM_VTE_MOD_ALT | TAM_VTE_MOD_META)) != 0;
	if (!shortcut &&
	    (composes(a, code) || tam_vte_key_char(code, mods, &m) != 0))
		return false;
	tam_vte_compose_reset(&a->compose);
	if (shortcut || code != TAM_VTE_KEY_BACKSPACE)
		return false;
	if (a->keys_mode)
		trace_key(a, code, TAM_VTE_KEY_PRESS, &m, NULL, 0, "compose-cancel");
	return true;
}

static void request_guide(void *data)
{
	struct tl_session *a = data;
	if (a->pty_open && tam_tty_guide_request(a->pty.master)) return;
	const char *argv[] = {"tam", "show", "--gui", "help/programs/tam-last.html", NULL};
	(void)tam_spawn_detached(argv);
}

static void on_key(void *ud, uint32_t code, bool pressed)
{
	struct tl_session *a = ud;
	follow_session_layout(a);
	tam_vte_kbd_key(&a->kbd, code, pressed);
	update_cursor_shape(a);
	if (!pressed) {
		if (code == a->repeat_code)
			a->repeat_code = 0;
		if (code == a->shortcut_code && a->shortcut_code != 0) {
			a->shortcut_code = 0;
			if (a->keys_mode) {
				struct tam_vte_key_modes m = key_modes(a);
				trace_key(a, code, TAM_VTE_KEY_RELEASE, &m,
					NULL, 0, NULL);
			}
			return;
		}
		if ((tam_vte_term_kitty_kbd_flags(&a->term) & TAM_VTE_KITTY_EVENTS) ||
		    a->keys_mode)
			send_key(a, code, TAM_VTE_KEY_RELEASE);
		return;
	}
	unsigned mods = session_mods(a);
	if (end_sequence(a, code, mods))
		return;
	if (a->close_confirm) {
		if (code == TAM_VTE_KEY_Y || code == TAM_VTE_KEY_ENTER ||
		    code == TAM_VTE_KEY_KPENTER) {
			a->close_confirm = false;
			a->closing = true;
			return;
		}
		if (code == TAM_VTE_KEY_ESC || code == TAM_VTE_KEY_N ||
		    (mods == TAM_VTE_MOD_CTRL &&
		     (code == TAM_VTE_KEY_C || code == TAM_VTE_KEY_G))) {
			a->close_confirm = false;
			if (a->term.rows > 0)
				mark_rows_dirty(a, a->term.rows - 1,
					a->term.rows - 1);
			draw(a, false);
			return;
		}
		return;
	}
	if (a->status_active && !tam_vte_key_is_modifier(code)) {
		a->status_active = false;
		if (a->term.rows > 0)
			mark_rows_dirty(a, a->term.rows - 1, a->term.rows - 1);
		a->need_draw = true;
	}
	if (a->urls.active) {
		if (code == TAM_VTE_KEY_ESC ||
		    (mods == TAM_VTE_MOD_CTRL &&
		     (code == TAM_VTE_KEY_C || code == TAM_VTE_KEY_G))) {
			tam_vte_url_end(&a->urls);
			tam_vte_term_mark_all(&a->term);
			draw(a, false);
			return;
		}
		if (code == TAM_VTE_KEY_BACKSPACE) {
			tam_vte_url_pop(&a->urls);
			tam_vte_term_mark_all(&a->term);
			draw(a, false);
			return;
		}
		if (!tam_vte_key_is_modifier(code) &&
		    (mods & (TAM_VTE_MOD_CTRL | TAM_VTE_MOD_ALT | TAM_VTE_MOD_META)) == 0) {
			struct tam_vte_key_modes m = key_modes(a);
			uint32_t sym = tam_vte_key_char(code, mods & ~TAM_VTE_MOD_SHIFT,
				&m);
			if (sym >= 0x20u && sym < 0x7fu) {
				const char *uri = NULL;
				enum tam_vte_url_step st = tam_vte_url_feed(&a->urls,
					(char)sym, &uri);
				if (st == TAM_VTE_URL_MATCHED && uri != NULL) {
					char copy[TAM_VTE_LINK_URI_MAX + 1];
					snprintf(copy, sizeof(copy), "%s", uri);
					tam_vte_url_end(&a->urls);
					if (mods & TAM_VTE_MOD_SHIFT) {
						size_t n = strlen(copy);
						atom_wl_window_set_clipboard(&a->win,
							copy, n);
						atom_wl_window_set_primary(&a->win,
							copy, n);
					} else {
						(void)tl_action_open_url(copy);
					}
					tam_vte_term_mark_all(&a->term);
					draw(a, false);
				} else if (st == TAM_VTE_URL_PENDING) {
					tam_vte_term_mark_all(&a->term);
					draw(a, false);
				}
			}
		}
		return;
	}
	if (a->search.active) {
		if (code == TAM_VTE_KEY_ESC ||
		    (mods == TAM_VTE_MOD_CTRL &&
		     (code == TAM_VTE_KEY_C || code == TAM_VTE_KEY_G))) {
			int saved = a->search.saved_view_offset;
			tam_vte_search_end(&a->search);
			if (!a->term.alt_screen) {
				if (saved > a->term.sb_len)
					saved = a->term.sb_len;
				if (saved < 0)
					saved = 0;
				a->term.view_offset = saved;
			}
			tam_vte_term_mark_all(&a->term);
			draw(a, false);
			return;
		}
		if ((code == TAM_VTE_KEY_ENTER || code == TAM_VTE_KEY_KPENTER) &&
		    (mods & TAM_VTE_MOD_SHIFT) == 0) {
			const struct tam_vte_search_match *m =
				tam_vte_search_current(&a->search);
			if (m != NULL) {
				tam_vte_sel_start(&a->sel, &a->term, m->x0, m->abs_y,
					TAM_VTE_SEL_CHAR);
				tam_vte_sel_update(&a->sel, &a->term, m->x1,
					m->abs_y);
				tam_vte_sel_end(&a->sel);
				size_t slen = 0;
				char *text = tam_vte_sel_extract(&a->term, &a->sel,
					&slen);
				if (text != NULL && slen > 0)
					atom_wl_window_set_primary(&a->win, text,
						slen);
				free(text);
			}
			tam_vte_search_end(&a->search);
			tam_vte_term_mark_all(&a->term);
			draw(a, false);
			return;
		}
		if (code == TAM_VTE_KEY_UP ||
		    ((code == TAM_VTE_KEY_ENTER || code == TAM_VTE_KEY_KPENTER) &&
		     (mods & TAM_VTE_MOD_SHIFT) != 0) ||
		    (code == TAM_VTE_KEY_R && (mods & TAM_VTE_MOD_CTRL) != 0)) {
			tam_vte_search_next(&a->search, -1);
			tam_vte_search_sync_view(&a->search, &a->term);
			tam_vte_term_mark_all(&a->term);
			draw(a, false);
			return;
		}
		if (code == TAM_VTE_KEY_DOWN ||
		    (mods == TAM_VTE_MOD_CTRL &&
		     (code == TAM_VTE_KEY_S || code == TAM_VTE_KEY_N))) {
			tam_vte_search_next(&a->search, 1);
			tam_vte_search_sync_view(&a->search, &a->term);
			tam_vte_term_mark_all(&a->term);
			draw(a, false);
			return;
		}
		if (code == TAM_VTE_KEY_BACKSPACE) {
			tam_vte_search_pop_cp(&a->search, &a->term);
			tam_vte_search_sync_view(&a->search, &a->term);
			tam_vte_term_mark_all(&a->term);
			draw(a, false);
			return;
		}
		if (mods == TAM_VTE_MOD_CTRL && code == TAM_VTE_KEY_W) {
			tam_vte_search_pop_word(&a->search, &a->term);
			tam_vte_search_sync_view(&a->search, &a->term);
			tam_vte_term_mark_all(&a->term);
			draw(a, false);
			return;
		}
		if (mods == TAM_VTE_MOD_CTRL && code == TAM_VTE_KEY_U) {
			tam_vte_search_clear_query(&a->search, &a->term);
			tam_vte_term_mark_all(&a->term);
			draw(a, false);
			return;
		}
		if (!tam_vte_key_is_modifier(code) &&
		    (mods & (TAM_VTE_MOD_CTRL | TAM_VTE_MOD_ALT | TAM_VTE_MOD_META)) == 0) {
			struct tam_vte_key_modes m = key_modes(a);
			uint32_t sym = tam_vte_key_char(code, mods, &m);
			if (sym != 0 && !(sym & TAM_VTE_KEY_DEAD_BIT)) {
				tam_vte_search_push_cp(&a->search, &a->term, sym);
				tam_vte_search_sync_view(&a->search, &a->term);
				tam_vte_term_mark_all(&a->term);
				draw(a, false);
			}
		}
		return;
	}
	int page = a->term.rows / 2 > 0 ? a->term.rows / 2 : 1;
	if (code == TAM_VTE_KEY_R && mods == (TAM_VTE_MOD_CTRL | TAM_VTE_MOD_SHIFT)) {
		trace_shortcut(a, code, "search");
		tam_vte_url_end(&a->urls);
		tam_vte_search_start(&a->search, &a->term);
		tam_vte_term_mark_all(&a->term);
		draw(a, false);
		return;
	}
	if (code == TAM_VTE_KEY_O && mods == (TAM_VTE_MOD_CTRL | TAM_VTE_MOD_SHIFT)) {
		trace_shortcut(a, code, "url-mode");
		tam_vte_search_end(&a->search);
		if (tam_vte_url_start(&a->urls, &a->term) > 0) {
			tam_vte_term_mark_all(&a->term);
			draw(a, false);
		}
		return;
	}
	if (code == TAM_VTE_KEY_S && mods == (TAM_VTE_MOD_CTRL | TAM_VTE_MOD_SHIFT)) {
		trace_shortcut(a, code, "save-scrollback");
		save_scrollback(a);
		return;
	}
	if (code == TAM_VTE_KEY_PAGEUP && mods == TAM_VTE_MOD_SHIFT) {
		trace_shortcut(a, code, "scroll-up");
		tam_vte_term_scroll_view(&a->term, page);
		draw(a, false);
		return;
	}
	if (code == TAM_VTE_KEY_PAGEDOWN && mods == TAM_VTE_MOD_SHIFT) {
		trace_shortcut(a, code, "scroll-down");
		tam_vte_term_scroll_view(&a->term, -page);
		draw(a, false);
		return;
	}
	/* Plain PgUp/PgDn scrolls scrollback on the main screen when no
	 * mouse-reporting app owns the wheel/keys (e.g. tam-clam at its
	 * prompt). On the alternate screen or under mouse reporting the
	 * key still goes to the child (less, editors), which consumes it. */
	if (code == TAM_VTE_KEY_PAGEUP && mods == 0 &&
	    !a->term.alt_screen && !mouse_reporting(a)) {
		trace_shortcut(a, code, "scroll-up");
		tam_vte_term_scroll_view(&a->term, page);
		draw(a, false);
		return;
	}
	if (code == TAM_VTE_KEY_PAGEDOWN && mods == 0 &&
	    !a->term.alt_screen && !mouse_reporting(a)) {
		trace_shortcut(a, code, "scroll-down");
		tam_vte_term_scroll_view(&a->term, -page);
		draw(a, false);
		return;
	}
	if ((code == TAM_VTE_KEY_C && mods == (TAM_VTE_MOD_CTRL | TAM_VTE_MOD_SHIFT)) ||
	    (code == TAM_VTE_KEY_INSERT && mods == TAM_VTE_MOD_CTRL)) {
		trace_shortcut(a, code, "copy");
		size_t len = 0;
		char *text = tam_vte_sel_extract(&a->term, &a->sel, &len);
		if (text != NULL && len > 0)
			atom_wl_window_set_clipboard(&a->win, text, len);
		free(text);
		return;
	}
	if (code == TAM_VTE_KEY_V && mods == (TAM_VTE_MOD_CTRL | TAM_VTE_MOD_SHIFT)) {
		trace_shortcut(a, code, "paste");
		tam_vte_term_reset_view(&a->term);
		start_paste(a, false);
		return;
	}
	if (code == TAM_VTE_KEY_INSERT && mods == TAM_VTE_MOD_SHIFT) {
		trace_shortcut(a, code, "paste");
		tam_vte_term_reset_view(&a->term);
		start_paste(a, false);
		return;
	}
	if (!tam_vte_key_is_modifier(code))
		tam_vte_term_reset_view(&a->term);

	bool ctrl_alt_meta = (mods & (TAM_VTE_MOD_CTRL | TAM_VTE_MOD_ALT | TAM_VTE_MOD_META)) != 0;
	if (!ctrl_alt_meta && composes(a, code)) {
		/* A compose: key is a key of its own to the program, so its
		 * release is swallowed too. */
		if (code != TAM_VTE_KEY_COMPOSE)
			a->shortcut_code = code;
		uint32_t dummy = 0;
		(void)tam_vte_compose_feed(&a->compose, TAM_VTE_COMPOSE_START, &dummy);
		if (a->keys_mode) {
			struct tam_vte_key_modes m = key_modes(a);
			trace_key(a, code, TAM_VTE_KEY_PRESS, &m, NULL, 0,
				"compose");
		}
		return;
	}
	if (tam_vte_compose_active(&a->compose) && code == TAM_VTE_KEY_ESC) {
		tam_vte_compose_reset(&a->compose);
		if (a->keys_mode) {
			struct tam_vte_key_modes m = key_modes(a);
			trace_key(a, code, TAM_VTE_KEY_PRESS, &m, NULL, 0,
				"compose-cancel");
		}
		return;
	}
	if (!ctrl_alt_meta && !tam_vte_key_is_modifier(code)) {
		struct tam_vte_key_modes m = key_modes(a);
		uint32_t sym = tam_vte_key_char(code, mods, &m);
		if (sym != 0 &&
		    ((sym & TAM_VTE_KEY_DEAD_BIT) != 0 ||
		     tam_vte_compose_active(&a->compose))) {
			uint32_t cp = 0;
			enum tam_vte_compose_status st =
				tam_vte_compose_feed(&a->compose, sym, &cp);
			/* No rule accepts this key. Take it as if no sequence
			 * had been pending: a dead key starts a new one, and
			 * anything else is typed below. */
			if (st == TAM_VTE_COMPOSE_CANCELLED)
				st = tam_vte_compose_feed(&a->compose, sym, &cp);
			if (st == TAM_VTE_COMPOSE_PENDING) {
				if (a->keys_mode) {
					const char *dn = tam_vte_dead_key_name(sym);
					trace_key(a, code, TAM_VTE_KEY_PRESS, &m,
						NULL, 0,
						dn != NULL ? dn : "compose");
				}
				return;
			}
			if (st == TAM_VTE_COMPOSE_DONE) {
				char seq[TAM_VTE_KEY_SEQ_MAX];
				size_t n = tam_vte_key_encode_text(cp, seq);
				if (n > 0)
					(void)tam_vte_pty_queue(&a->pty, seq, n);
				if (a->keys_mode) {
					char note[32];
					snprintf(note, sizeof(note),
						"composed U+%04X", cp);
					trace_key(a, code, TAM_VTE_KEY_PRESS, &m,
						seq, n, note);
				}
				return;
			}
		}
	}
	if (!tam_vte_key_is_modifier(code) && a->sel.active) {
		tam_vte_sel_clear(&a->sel);
		tam_vte_term_mark_all(&a->term);
		draw(a, false);
	}

	send_key(a, code, TAM_VTE_KEY_PRESS);
	if (!tam_vte_key_is_modifier(code) && a->repeat_rate > 0) {
		a->repeat_code = code;
		clock_gettime(CLOCK_MONOTONIC, &a->repeat_at);
		ts_add_ms(&a->repeat_at, a->repeat_delay);
	}
}

static void update_hover_link(struct tl_session *a)
{
	uint32_t lid = 0;
	if (a->ptr_inside && !a->ptr_in_header && !a->ptr_in_footer) {
		int row_cols = 0;
		const struct tam_vte_cell *row = tam_vte_term_abs_row(&a->term,
			view_abs_y(a, a->ptr_cy), &row_cols);
		if (row != NULL && a->ptr_cx >= 0 && a->ptr_cx < row_cols) {
			uint32_t cand = row[a->ptr_cx].link_id;
			if (tam_vte_term_link(&a->term, cand) != NULL)
				lid = cand;
		}
	}
	if (lid != a->term.hover_link_id) {
		a->term.hover_link_id = lid;
		a->term.full_dirty = true;
		a->term.dirty = true;
		a->need_draw = true;
	}
}

static void on_pointer_enter(void *ud, double x, double y)
{
	struct tl_session *a = ud;
	a->ptr_inside = true;
	bool hdr_changed = update_header_pointer(a, x, y);
	ptr_to_cell(a, x, y, &a->ptr_cx, &a->ptr_cy);
	update_hover_link(a);
	update_cursor_shape(a);
	if (hdr_changed && a->need_draw)
		draw(a, false);
}

static void on_pointer_leave(void *ud)
{
	struct tl_session *a = ud;
	a->ptr_inside = false;
	bool was_hot = a->ptr_on_close || a->close_btn_pressed;
	a->ptr_in_header = false;
	a->ptr_in_footer = false;
	a->ptr_on_close = false;
	a->close_btn_pressed = false;
	update_hover_link(a);
	if (was_hot) {
		mark_header_dirty(a);
		draw(a, false);
	}
}

static void on_pointer_motion(void *ud, double x, double y)
{
	struct tl_session *a = ud;
	bool hdr_changed = update_header_pointer(a, x, y);
	int cx, cy;
	ptr_to_cell(a, x, y, &cx, &cy);
	bool moved = (cx != a->ptr_cx || cy != a->ptr_cy);
	a->ptr_cx = cx;
	a->ptr_cy = cy;
	if (hdr_changed) {
		update_hover_link(a);
		update_cursor_shape(a);
		if (a->need_draw)
			draw(a, false);
	}
	if (!moved)
		return;
	if (!hdr_changed) {
		update_hover_link(a);
		update_cursor_shape(a);
	}
	if (a->sel.dragging) {
		tam_vte_sel_update(&a->sel, &a->term, cx, view_abs_y(a, cy));
		a->term.full_dirty = true;
		a->term.dirty = true;
		draw(a, false);
		return;
	}
	if (!a->ptr_in_header && !a->ptr_in_footer && mouse_reporting(a)) {
		if (a->term.mouse_mode == TAM_VTE_MOUSE_ANY ||
		    (a->term.mouse_mode == TAM_VTE_MOUSE_DRAG &&
		     a->ptr_buttons != 0)) {
			int btn = (a->ptr_buttons & 1) ? 0 :
				  (a->ptr_buttons & 2) ? 1 :
				  (a->ptr_buttons & 4) ? 2 : 3;
			send_mouse(a, 32 + btn, cx, cy, false);
		}
	}
}

static void on_pointer_button(void *ud, uint32_t button, bool pressed,
	uint32_t time)
{
	struct tl_session *a = ud;
	int btn_idx = button == TL_BTN_LEFT ? 0 :
		      button == TL_BTN_MIDDLE ? 1 :
		      button == TL_BTN_RIGHT ? 2 : -1;
	if (btn_idx >= 0) {
		if (pressed)
			a->ptr_buttons |= (1u << btn_idx);
		else
			a->ptr_buttons &= ~(1u << btn_idx);
	}
	if (button == TL_BTN_LEFT) {
		if (pressed && a->ptr_in_header) {
			if (a->ptr_on_close) {
				a->close_btn_pressed = true;
				mark_header_dirty(a);
				draw(a, false);
			}
			return;
		}
		if (!pressed && a->close_btn_pressed) {
			bool do_close = a->ptr_on_close;
			a->close_btn_pressed = false;
			mark_header_dirty(a);
			if (do_close) {
				on_close(a);
				if (!a->closing)
					draw(a, false);
			} else {
				draw(a, false);
			}
			return;
		}
	} else if ((a->ptr_in_header || a->ptr_in_footer) && pressed) {
		return;
	}
	if (pressed && a->ptr_in_footer)
		return;
	if (mouse_reporting(a) && btn_idx >= 0) {
		send_mouse(a, btn_idx, a->ptr_cx, a->ptr_cy, !pressed);
		return;
	}
	if (button == TL_BTN_LEFT) {
		if (pressed) {
			if ((session_mods(a) & TAM_VTE_MOD_CTRL) != 0) {
				const char *uri = tam_vte_term_link_uri(&a->term,
					a->ptr_cx, view_abs_y(a, a->ptr_cy));
				if (uri != NULL) {
					(void)tl_action_open_url(uri);
					return;
				}
			}
			if (time - a->last_click_time <= 400)
				a->click_count = (a->click_count % 3) + 1;
			else
				a->click_count = 1;
			a->last_click_time = time;
			enum tam_vte_sel_kind kind =
				a->click_count == 2 ? TAM_VTE_SEL_WORD :
				a->click_count == 3 ? TAM_VTE_SEL_LINE : TAM_VTE_SEL_CHAR;
			tam_vte_sel_start(&a->sel, &a->term, a->ptr_cx,
				view_abs_y(a, a->ptr_cy), kind);
			a->term.full_dirty = true;
			a->term.dirty = true;
			draw(a, false);
		} else if (a->sel.dragging) {
			tam_vte_sel_end(&a->sel);
			size_t len = 0;
			char *text = tam_vte_sel_extract(&a->term, &a->sel, &len);
			if (text != NULL && len > 0)
				atom_wl_window_set_primary(&a->win, text, len);
			free(text);
		}
	} else if (button == TL_BTN_MIDDLE && pressed) {
		tam_vte_term_reset_view(&a->term);
		start_paste(a, true);
	}
}

static void on_pointer_axis(void *ud, uint32_t axis, double value,
	int32_t v120)
{
	struct tl_session *a = ud;
	if (axis != 0 || a->ptr_in_header || a->ptr_in_footer)
		return;
	double step = v120 != 0 ? (double)v120 / 120.0 : value / 15.0;
	a->axis_acc += step;
	int notches = (int)a->axis_acc;
	if (notches == 0)
		return;
	a->axis_acc -= (double)notches;
	if (mouse_reporting(a)) {
		int cb = notches < 0 ? 64 : 65;
		int count = notches < 0 ? -notches : notches;
		for (int i = 0; i < count; i++)
			send_mouse(a, cb, a->ptr_cx, a->ptr_cy, false);
		return;
	}
	tam_vte_term_scroll_view(&a->term, -notches * 3);
	draw(a, false);
}

static void on_focus_in(void *ud, const uint32_t *codes, size_t n)
{
	struct tl_session *a = ud;
	atom_wl_display_repeat_info(&a->srv->dpy, &a->repeat_rate,
		&a->repeat_delay);
	follow_session_layout(a);
	tam_vte_kbd_enter(&a->kbd, codes, n);
	a->focused = true;
	a->title_check_needed = true;
	draw(a, false);
}

static void on_focus_out(void *ud)
{
	struct tl_session *a = ud;
	tam_vte_kbd_leave(&a->kbd);
	tam_vte_compose_reset(&a->compose);
	a->repeat_code = 0;
	if (a->sel.active) {
		tam_vte_sel_clear(&a->sel);
		tam_vte_term_mark_all(&a->term);
	}
	a->focused = false;
	draw(a, false);
}

static void on_modifiers(void *ud, uint32_t depressed, uint32_t locked)
{
	struct tl_session *a = ud;
	follow_session_layout(a);
	tam_vte_kbd_modifiers(&a->kbd, depressed, locked);
}

static void on_repeat_info(void *ud, int32_t rate, int32_t delay)
{
	struct tl_session *a = ud;
	a->repeat_rate = rate > 1000 ? 1000 : rate;
	a->repeat_delay = delay < 0 ? 0 : delay;
}

static void on_ime_preedit(void *ud, const char *text, int32_t cursor_begin,
	int32_t cursor_end)
{
	struct tl_session *a = ud;
	bool had = a->preedit_text != NULL && a->preedit_text[0] != '\0';
	bool has = text != NULL && text[0] != '\0';
	if (!had && !has)
		return;
	if (a->preedit_y0 >= 0 && a->preedit_y1 >= a->preedit_y0)
		mark_rows_dirty(a, a->preedit_y0, a->preedit_y1);
	mark_rows_dirty(a, a->term.cy, a->term.cy);
	free(a->preedit_text);
	a->preedit_text = NULL;
	if (has) {
		size_t n = strlen(text);
		a->preedit_text = malloc(n + 1);
		if (a->preedit_text != NULL)
			memcpy(a->preedit_text, text, n + 1);
		a->preedit_cbeg = cursor_begin;
		a->preedit_cend = cursor_end;
		tam_vte_compose_reset(&a->compose);
		if (a->keys_mode)
			trace_ime(a, "preedit", text, n, cursor_begin,
				cursor_end);
	} else {
		a->preedit_cbeg = 0;
		a->preedit_cend = 0;
		if (a->keys_mode)
			trace_ime(a, "preedit", NULL, 0, 0, 0);
	}
	a->need_draw = true;
}

static void on_ime_commit(void *ud, const char *text, size_t len)
{
	struct tl_session *a = ud;
	if (text == NULL || len == 0)
		return;
	if (a->search.active) {
		tam_vte_search_push_utf8(&a->search, &a->term, text, len);
		tam_vte_search_sync_view(&a->search, &a->term);
		tam_vte_term_mark_all(&a->term);
		draw(a, false);
		return;
	}
	if (a->urls.active)
		return;
	tam_vte_term_reset_view(&a->term);
	tam_vte_compose_reset(&a->compose);
	if (text_needs_paste(text, len))
		paste_text(a, text, len);
	else
		(void)tam_vte_pty_queue(&a->pty, text, len);
	if (a->keys_mode)
		trace_ime(a, "commit", text, len, 0, 0);
}

/* The terminal cannot draw meanwhile, so new text stays off screen. */
static void on_waited(void *ud, double ms, bool for_buffer)
{
	(void)ud;
	if (for_buffer)
		fprintf(stderr, "tam-last: had no free buffer for %.0f ms "
			"(the compositor held both)\n", ms);
	else
		fprintf(stderr, "tam-last: waited %.0f ms for frame done from "
			"the compositor\n", ms);
}

static const struct atom_wl_window_events events = {
	on_configure, on_close, on_frame, on_key, on_focus_in, on_focus_out,
	on_modifiers, on_repeat_info, on_scale,
	on_pointer_enter, on_pointer_leave, on_pointer_motion,
	on_pointer_button, on_pointer_axis,
	on_ime_preedit, on_ime_commit,
	.waited = on_waited,
};

static void update_sync_timer(struct tl_session *a)
{
	if (a->term.sync_output && !a->sync_armed) {
		clock_gettime(CLOCK_MONOTONIC, &a->sync_deadline);
		ts_add_ms(&a->sync_deadline, TL_SYNC_TIMEOUT_MS);
		a->sync_armed = true;
	} else if (!a->term.sync_output) {
		a->sync_armed = false;
	}
}

/* Read what the program wrote. Returns false at end of file. */
static bool read_pty(struct tl_session *a)
{
	static unsigned char buf[READ_CHUNK];
	for (int i = 0; i < 4; i++) {
		ssize_t n = read(a->pty.master, buf, sizeof(buf));
		if (n > 0) {
			tam_vte_term_feed(&a->term, buf, (size_t)n);
			if (a->term.cleared) {
				tam_vte_sel_clear(&a->sel);
				a->term.cleared = false;
			}
			continue;
		}
		if (n < 0 && errno == EINTR)
			continue;
		if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK))
			return true;
		return false;
	}
	return true;
}

/* Collect the program's exit status. Returns false while it still runs. */
static bool reap_session(struct tl_session *a)
{
	int st;
	pid_t r;
	do
		r = waitpid(a->pty.pid, &st, WNOHANG);
	while (r < 0 && errno == EINTR);
	if (r < 0) {
		/* No such child: its status cannot be known any more. */
		a->exit_status = TL_IPC_STATUS_LOST;
		return true;
	}
	if (r != a->pty.pid)
		return false;
	if (WIFEXITED(st))
		a->exit_status = WEXITSTATUS(st);
	else if (WIFSIGNALED(st))
		a->exit_status = 128 + WTERMSIG(st);
	return true;
}

static int session_create(struct tl_server *srv,
	const struct tl_ipc_launch *req, int client_fd,
	char *err, size_t errlen)
{
	if (srv->nsessions >= TL_SERVER_MAX_WINDOWS) {
		snprintf(err, errlen, "too many open windows (max %d)",
			TL_SERVER_MAX_WINDOWS);
		return -1;
	}
	struct tl_session *a = calloc(1, sizeof(*a));
	if (a == NULL) {
		snprintf(err, errlen, "out of memory");
		return -1;
	}
	a->srv = srv;
	a->pty.master = -1;
	a->paste_fd = -1;
	a->osc52_fd = -1;
	a->client_fd = client_fd;
	a->preedit_y0 = a->preedit_y1 = -1;
	a->keys_mode = (req->flags & TL_IPC_F_KEYS_MODE) != 0;
	if (a->keys_mode) {
		a->keys_bar_rows = TL_KEYS_BAR_ROWS;
		snprintf(a->keys_lines[0], sizeof(a->keys_lines[0]),
			"keys: press any key (last %d events here; full log on stderr)",
			TL_KEYS_BAR_ROWS);
		a->keys_count = 1;
		a->buf_bar_dirty[0] = a->buf_bar_dirty[1] = true;
	}

	tl_config_default(&a->cfg);
	if (req->config_path != NULL && req->config_path[0] != '\0') {
		a->explicit_config = true;
		if (tl_config_load_file(&a->cfg, req->config_path) != 0)
			fprintf(stderr, "tam-last: cannot read config %s\n",
				req->config_path);
	} else {
		char theme_cfg[512];
		tl_config_theme_path(theme_cfg, sizeof(theme_cfg));
		if (theme_cfg[0] != '\0')
			(void)tl_config_load_file(&a->cfg, theme_cfg);
		char def_cfg[512];
		tl_config_default_path(def_cfg, sizeof(def_cfg));
		if (def_cfg[0] != '\0')
			(void)tl_config_load_file(&a->cfg, def_cfg);
	}
	a->pad_logical = a->cfg.pad;

	const char *want_layout =
		(req->layout_name != NULL && req->layout_name[0] != '\0') ?
		req->layout_name : a->cfg.layout;
	a->follow_layout = want_layout[0] == '\0';
	a->key_layout = a->follow_layout ? tam_vte_layout_default() :
		tam_vte_layout_find(want_layout);
	if (a->key_layout == NULL) {
		snprintf(err, errlen, "unknown layout: %s", want_layout);
		free(a);
		return -1;
	}
	tam_vte_kbd_init(&a->kbd);
	tam_vte_kbd_set_layout(&a->kbd, a->key_layout);
	tam_vte_compose_init(&a->compose);
	atom_wl_display_repeat_info(&srv->dpy, &a->repeat_rate,
		&a->repeat_delay);

	const char *want_font =
		(req->font_path != NULL && req->font_path[0] != '\0') ?
		req->font_path :
		(a->cfg.font[0] != '\0' ? a->cfg.font : NULL);
	const char *resolved_font = tam_vte_font_find(want_font);
	if (resolved_font == NULL) {
		snprintf(err, errlen, "no font found; use --font FILE");
		free(a);
		return -1;
	}
	snprintf(a->font_path, sizeof(a->font_path), "%s", resolved_font);
	a->pt = (req->flags & TL_IPC_F_PT_SET) ? req->pt : a->cfg.size;
	a->scale120 = 120;

	struct tam_vte_font_key fkey;
	build_font_key(a, &fkey);
	a->font = tam_vte_font_cache_acquire(&srv->fonts, &fkey, err, errlen);
	if (a->font == NULL) {
		free(a);
		return -1;
	}
	if (tam_vte_term_init(&a->term, DEFAULT_COLS, DEFAULT_ROWS) != 0) {
		snprintf(err, errlen, "out of memory");
		tam_vte_font_cache_release(&srv->fonts, a->font);
		free(a);
		return -1;
	}
	tam_vte_term_set_identity(&a->term, "tam-last", TL_VERSION);
	tam_vte_term_set_palette(&a->term, &a->cfg.pal);
	tam_vte_term_set_graphemes(&a->term, a->cfg.graphemes);
	tam_vte_term_set_osc52_policy(&a->term,
		(req->flags & TL_IPC_F_OSC52_SET) ?
		(enum tam_vte_osc52_policy)req->osc52 : a->cfg.osc52);
	a->notify_policy = (req->flags & TL_IPC_F_NOTIFY_SET) ?
		(enum tl_notify_policy)req->notify : a->cfg.notify;

	a->pad = a->pad_logical;
	int init_rows = DEFAULT_ROWS + (a->keys_mode ? TL_KEYS_BAR_ROWS : 0);
	int init_hh = a->cfg.header ? tam_vte_header_height(a->font, a->pad) : 0;
	a->header_h = init_hh;
	a->width = a->lw = DEFAULT_COLS * a->font->cell_w + 2 * a->pad_logical;
	a->height = a->lh = init_hh + init_rows * a->font->cell_h +
		2 * a->pad_logical;

	const char *want_term =
		(req->term_name != NULL && req->term_name[0] != '\0') ?
		req->term_name : (a->cfg.term[0] != '\0' ? a->cfg.term : NULL);
	char *const *cmd = (req->argc > 0 && req->argv != NULL) ?
		req->argv : NULL;
	if (tam_vte_pty_spawn_in(&a->pty, "tam-last", cmd, want_term, req->cwd, req->shell,
		    a->term.cols, a->term.rows, a->width, a->height - init_hh,
		    err, errlen) != 0) {
		tam_vte_term_free(&a->term);
		tam_vte_font_cache_release(&srv->fonts, a->font);
		free(a);
		return -1;
	}
	if (atom_wl_window_open_on(&a->win, &srv->dpy, "tam-last", "tam-last",
		    &events, a) != 0) {
		snprintf(err, errlen, "%s", srv->dpy.err);
		kill(-a->pty.pid, SIGHUP);
		tam_vte_pty_close(&a->pty);
		tam_vte_term_free(&a->term);
		tam_vte_font_cache_release(&srv->fonts, a->font);
		free(a);
		return -1;
	}
	atom_wl_window_set_cursor(&a->win, ATOM_CURSOR_SHAPE_TEXT);
	a->pty_open = true;
	atom_wl_guide_enable(&a->win, request_guide, a);
	a->title_check_needed = true;
	srv->sessions[srv->nsessions++] = a;
	return 0;
}

static void session_destroy(struct tl_server *srv, size_t idx)
{
	struct tl_session *a = srv->sessions[idx];

	/* Only a closed window or a stopping server gets here while the program
	 * runs. The hangup is then its outcome: never report success. */
	if (!a->child_done)
		a->child_done = reap_session(a);
	if (!a->child_done) {
		kill(-a->pty.pid, SIGHUP);
		a->exit_status = 128 + SIGHUP;
	}
	srv->last_exit_status = a->exit_status;
	if (a->client_fd >= 0) {
		uint8_t msg[32];
		size_t n = tl_ipc_encode_exit(a->exit_status, msg, sizeof(msg));
		if (n > 0)
			(void)tl_ipc_write_all(a->client_fd, msg, n);
		close(a->client_fd);
		a->client_fd = -1;
	}
	tam_vte_search_free(&a->search);
	tam_vte_url_end(&a->urls);
	if (a->paste_fd >= 0)
		close(a->paste_fd);
	if (a->osc52_fd >= 0)
		close(a->osc52_fd);
	free(a->osc52_buf);
	free(a->preedit_text);
	free(a->buf_dirty[0]);
	free(a->buf_dirty[1]);
	atom_wl_window_close(&a->win);
	tam_vte_pty_close(&a->pty);
	tam_vte_term_free(&a->term);
	tam_vte_font_cache_release(&srv->fonts, a->tree_font);
	tam_vte_font_cache_release(&srv->fonts, a->font);
	free(a);

	for (size_t j = idx + 1; j < srv->nsessions; j++)
		srv->sessions[j - 1] = srv->sessions[j];
	srv->nsessions--;
}

static void send_ipc_ack(int fd, uint8_t status, const char *msg)
{
	uint8_t buf[512];
	size_t n = tl_ipc_encode_ack(status, msg, buf, sizeof(buf));
	if (n > 0)
		(void)tl_ipc_write_all(fd, buf, n);
}

static void pending_close(struct tl_pending_client *pc)
{
	if (pc->fd >= 0)
		close(pc->fd);
	free(pc->buf);
	pc->fd = -1;
	pc->buf = NULL;
	pc->len = pc->want = 0;
}

static void accept_clients(struct tl_server *srv)
{
	for (;;) {
		int fd = accept(srv->listen_fd, NULL, NULL);
		if (fd < 0) {
			if (errno == EINTR)
				continue;
			break;
		}
		fcntl(fd, F_SETFD, FD_CLOEXEC);
		fcntl(fd, F_SETFL, O_NONBLOCK);
		/* Only this user's programs may drive the terminal. */
		uid_t peer;
		if (tam_sock_peer_uid(fd, &peer) < 0 || peer != geteuid()) {
			close(fd);
			continue;
		}
		struct tl_pending_client *slot = NULL;
		for (size_t i = 0; i < TL_SERVER_MAX_PENDING; i++) {
			if (srv->pending[i].fd < 0) {
				slot = &srv->pending[i];
				break;
			}
		}
		if (slot == NULL) {
			send_ipc_ack(fd, 1, "server busy");
			close(fd);
			continue;
		}
		slot->buf = malloc(TL_IPC_MAX_MSG);
		if (slot->buf == NULL) {
			send_ipc_ack(fd, 1, "out of memory");
			close(fd);
			continue;
		}
		slot->fd = fd;
		slot->len = 0;
		slot->want = 0;
		clock_gettime(CLOCK_MONOTONIC, &slot->deadline);
		ts_add_ms(&slot->deadline, TL_IPC_HANDSHAKE_TIMEOUT_MS);
	}
}

static void handle_pending_client(struct tl_server *srv,
	struct tl_pending_client *pc)
{
	for (;;) {
		size_t cap = pc->want > 0 ? pc->want : TL_IPC_HDR_LEN;
		if (pc->len >= cap)
			break;
		ssize_t n = read(pc->fd, pc->buf + pc->len, cap - pc->len);
		if (n > 0) {
			pc->len += (size_t)n;
			if (pc->want == 0 && pc->len >= TL_IPC_HDR_LEN) {
				pc->want = tl_ipc_frame_len(pc->buf);
				if (pc->want == 0 || pc->want > TL_IPC_MAX_MSG) {
					send_ipc_ack(pc->fd, 1,
						"malformed request");
					pending_close(pc);
					return;
				}
			}
			continue;
		}
		if (n < 0 && errno == EINTR)
			continue;
		if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK))
			return;
		pending_close(pc);
		return;
	}
	if (pc->want == 0 || pc->len < pc->want)
		return;

	struct tl_ipc_launch req;
	if (tl_ipc_decode_launch(pc->buf, pc->len, &req) != 0) {
		send_ipc_ack(pc->fd, 1, "malformed launch request");
		pending_close(pc);
		return;
	}
	bool no_wait = (req.flags & TL_IPC_F_NO_WAIT) != 0;
	int pass_fd = no_wait ? -1 : pc->fd;
	char err[256];
	if (session_create(srv, &req, pass_fd, err, sizeof(err)) != 0) {
		send_ipc_ack(pc->fd, 1, err);
		tl_ipc_launch_free(&req);
		pending_close(pc);
		return;
	}
	send_ipc_ack(pc->fd, 0, NULL);
	tl_ipc_launch_free(&req);
	if (no_wait) {
		pending_close(pc);
	} else {
		/* Ownership of pc->fd transferred to the new session. */
		free(pc->buf);
		pc->fd = -1;
		pc->buf = NULL;
		pc->len = pc->want = 0;
	}
}

static void setup_locale(void)
{
	(void)tam_locale_init();
}

static const char *path_basename(const char *p)
{
	if (p == NULL)
		return "";
	const char *slash = strrchr(p, '/');
	return slash != NULL ? slash + 1 : p;
}

static int run_server_loop(struct tl_server *srv)
{
	bool is_server = srv->listen_fd >= 0;

	/* Fixed upper bound on pollfds: 3 global + pending + 4 per session. */
	enum { MAX_FDS = 3 + TL_SERVER_MAX_PENDING + 4 * TL_SERVER_MAX_WINDOWS };
	struct pollfd fds[MAX_FDS];
	int pty_idx[TL_SERVER_MAX_WINDOWS];
	int paste_idx[TL_SERVER_MAX_WINDOWS];
	int osc52_idx[TL_SERVER_MAX_WINDOWS];
	int cli_idx[TL_SERVER_MAX_WINDOWS];
	int pend_idx[TL_SERVER_MAX_PENDING];

	while (!srv->stop && (is_server || srv->nsessions > 0)) {
		bool pty_more[TL_SERVER_MAX_WINDOWS];
		for (size_t i = 0; i < srv->nsessions; i++) {
			struct tl_session *a = srv->sessions[i];
			handle_term_osc(a);
			update_sync_timer(a);
			if (a->term.reply_len > 0) {
				(void)tam_vte_pty_queue(&a->pty, a->term.reply,
					a->term.reply_len);
				a->term.reply_len = 0;
			}
			update_cursor_shape(a);
			if ((a->term.dirty || a->need_draw) &&
			    !a->term.sync_output)
				draw(a, false);
			int pm = a->pty_open ? tam_vte_pty_flush(&a->pty) : 0;
			if (pm < 0)
				a->pty_open = false;
			pty_more[i] = pm > 0;
		}

		int wl_more = atom_wl_display_flush(&srv->dpy);
		if (wl_more < 0) {
			fprintf(stderr, "tam-last: %s\n", srv->dpy.err);
			break;
		}

		nfds_t nfds = 0;
		fds[nfds++] = (struct pollfd){
			atom_wl_display_fd(&srv->dpy),
			(short)(POLLIN | (wl_more ? POLLOUT : 0)), 0
		};
		fds[nfds++] = (struct pollfd){ sig_pipe[0], POLLIN, 0 };
		int listen_slot = -1;
		if (is_server) {
			listen_slot = (int)nfds;
			fds[nfds++] = (struct pollfd){
				srv->listen_fd, POLLIN, 0
			};
		}
		for (size_t i = 0; i < TL_SERVER_MAX_PENDING; i++) {
			if (srv->pending[i].fd >= 0) {
				pend_idx[i] = (int)nfds;
				fds[nfds++] = (struct pollfd){
					srv->pending[i].fd, POLLIN, 0
				};
			} else {
				pend_idx[i] = -1;
			}
		}
		for (size_t i = 0; i < srv->nsessions; i++) {
			struct tl_session *a = srv->sessions[i];
			if (a->pty_open && a->pty.master >= 0) {
				pty_idx[i] = (int)nfds;
				fds[nfds++] = (struct pollfd){
					a->pty.master,
					(short)(POLLIN | (pty_more[i] ? POLLOUT : 0)),
					0
				};
			} else {
				pty_idx[i] = -1;
			}
			if (a->paste_fd >= 0) {
				paste_idx[i] = (int)nfds;
				fds[nfds++] = (struct pollfd){
					a->paste_fd, POLLIN, 0
				};
			} else {
				paste_idx[i] = -1;
			}
			if (a->osc52_fd >= 0) {
				osc52_idx[i] = (int)nfds;
				fds[nfds++] = (struct pollfd){
					a->osc52_fd, POLLIN, 0
				};
			} else {
				osc52_idx[i] = -1;
			}
			if (a->client_fd >= 0) {
				cli_idx[i] = (int)nfds;
				fds[nfds++] = (struct pollfd){
					a->client_fd, POLLIN, 0
				};
			} else {
				cli_idx[i] = -1;
			}
		}

		int timeout = -1;
		for (size_t i = 0; i < srv->nsessions; i++) {
			struct tl_session *a = srv->sessions[i];
			if (a->repeat_code != 0 && a->focused) {
				int rm = (int)ms_until(&a->repeat_at);
				if (timeout < 0 || rm < timeout)
					timeout = rm;
			}
			if (a->term.sync_output && a->sync_armed) {
				int sm = (int)ms_until(&a->sync_deadline);
				if (timeout < 0 || sm < timeout)
					timeout = sm;
			}
			if (a->status_active) {
				int stm = (int)ms_until(&a->status_until);
				if (timeout < 0 || stm < timeout)
					timeout = stm;
			}
		}
		for (size_t i = 0; i < TL_SERVER_MAX_PENDING; i++) {
			if (srv->pending[i].fd >= 0) {
				int pm = (int)ms_until(&srv->pending[i].deadline);
				if (timeout < 0 || pm < timeout)
					timeout = pm;
			}
		}
		int am = tl_action_next_timeout_ms(&srv->actions);
		if (am >= 0 && (timeout < 0 || am < timeout))
			timeout = am;

		if (poll(fds, nfds, timeout) < 0 && errno != EINTR) {
			perror("tam-last: poll");
			break;
		}

		if (fds[0].revents & POLLIN) {
			if (atom_wl_display_dispatch(&srv->dpy) != 0) {
				fprintf(stderr, "tam-last: %s\n", srv->dpy.err);
				break;
			}
		} else if (fds[0].revents & (POLLERR | POLLHUP)) {
			fprintf(stderr, "tam-last: the compositor went away\n");
			break;
		}

		if (fds[1].revents & POLLIN) {
			char drain[64];
			ssize_t n;
			bool reload_theme = false;
			while ((n = read(sig_pipe[0], drain, sizeof(drain))) > 0) {
				for (ssize_t k = 0; k < n; k++) {
					if (drain[k] == 't')
						srv->stop = true;
					else if (drain[k] == 'r')
						reload_theme = true;
				}
			}
			if (reload_theme) {
				struct tl_config fresh;
				tl_config_default(&fresh);
				char theme_cfg[512], def_cfg[512];
				tl_config_theme_path(theme_cfg, sizeof(theme_cfg));
				if (theme_cfg[0] != '\0')
					(void)tl_config_load_file(&fresh, theme_cfg);
				tl_config_default_path(def_cfg, sizeof(def_cfg));
				if (def_cfg[0] != '\0')
					(void)tl_config_load_file(&fresh, def_cfg);
				for (size_t i = 0; i < srv->nsessions; i++) {
					struct tl_session *a = srv->sessions[i];
					if (a->explicit_config)
						continue;
					a->cfg.pal = fresh.pal;
					tam_vte_term_set_palette(&a->term, &a->cfg.pal);
					a->buf_full[0] = a->buf_full[1] = true;
					a->buf_bar_dirty[0] = a->buf_bar_dirty[1] = true;
					a->need_draw = true;
				}
			}
			for (size_t i = 0; i < srv->nsessions; i++) {
				if (!srv->sessions[i]->child_done)
					srv->sessions[i]->child_done =
						reap_session(srv->sessions[i]);
			}
			tl_action_reap(&srv->actions);
		}

		if (listen_slot >= 0 && (fds[listen_slot].revents & POLLIN))
			accept_clients(srv);

		for (size_t i = 0; i < TL_SERVER_MAX_PENDING; i++) {
			if (srv->pending[i].fd < 0)
				continue;
			if (pend_idx[i] >= 0 &&
			    (fds[pend_idx[i]].revents &
			     (POLLIN | POLLHUP | POLLERR)))
				handle_pending_client(srv, &srv->pending[i]);
			if (srv->pending[i].fd >= 0 &&
			    ms_until(&srv->pending[i].deadline) == 0)
				pending_close(&srv->pending[i]);
		}

		/* Iterate only over sessions that existed when poll() ran. */
		size_t n_polled = srv->nsessions;
		for (size_t i = 0; i < n_polled; i++) {
			struct tl_session *a = srv->sessions[i];
			if (pty_idx[i] >= 0 && a->pty_open &&
			    (fds[pty_idx[i]].revents &
			     (POLLIN | POLLHUP | POLLERR))) {
				a->pty_open = read_pty(a);
				a->title_check_needed = true;
				update_sync_timer(a);
			}
			if (paste_idx[i] >= 0 && a->paste_fd >= 0 &&
			    (fds[paste_idx[i]].revents &
			     (POLLIN | POLLHUP | POLLERR)))
				drain_paste(a);
			if (osc52_idx[i] >= 0 && a->osc52_fd >= 0 &&
			    (fds[osc52_idx[i]].revents &
			     (POLLIN | POLLHUP | POLLERR)))
				drain_osc52_read(a);
			if (cli_idx[i] >= 0 && a->client_fd >= 0 &&
			    (fds[cli_idx[i]].revents &
			     (POLLIN | POLLHUP | POLLERR))) {
				/* Waiting client disconnected (e.g. killed). */
				char dummy;
				ssize_t r = read(a->client_fd, &dummy, 1);
				if (r <= 0 && errno != EAGAIN &&
				    errno != EWOULDBLOCK) {
					close(a->client_fd);
					a->client_fd = -1;
				}
			}
		}

		for (size_t i = 0; i < srv->nsessions; i++) {
			struct tl_session *a = srv->sessions[i];
			if (a->repeat_code != 0 && a->focused &&
			    ms_until(&a->repeat_at) == 0) {
				send_key(a, a->repeat_code, TAM_VTE_KEY_REPEAT);
				ts_add_ms(&a->repeat_at, 1000 / a->repeat_rate);
			}
			if (a->term.sync_output && a->sync_armed &&
			    ms_until(&a->sync_deadline) == 0) {
				a->term.sync_output = false;
				a->sync_armed = false;
			}
			if (a->status_active &&
			    ms_until(&a->status_until) == 0) {
				a->status_active = false;
				if (a->term.rows > 0)
					mark_rows_dirty(a, a->term.rows - 1,
						a->term.rows - 1);
				a->need_draw = true;
			}
		}
		(void)tl_action_check_deadlines(&srv->actions);

		/* Finalize and remove any finished or closed sessions. A program
		 * closes its terminal before its exit status is ready, so the end
		 * of the pty is not the end of the session: SIGCHLD is. */
		for (size_t i = 0; i < srv->nsessions; ) {
			struct tl_session *a = srv->sessions[i];
			if (!a->closing && !a->child_done) {
				i++;
				continue;
			}
			if (!a->closing) {
				if (a->pty_open)
					a->pty_open = read_pty(a);
				if (a->term.dirty)
					draw(a, true);
			}
			session_destroy(srv, i);
			(void)atom_wl_display_flush(&srv->dpy);
		}
	}

	while (srv->nsessions > 0)
		session_destroy(srv, srv->nsessions - 1);
	for (size_t i = 0; i < TL_SERVER_MAX_PENDING; i++)
		pending_close(&srv->pending[i]);
	tl_actions_kill_all(&srv->actions);
	if (srv->listen_fd >= 0) {
		close(srv->listen_fd);
		srv->listen_fd = -1;
		if (srv->socket_path[0] != '\0')
			unlink(srv->socket_path);
	}
	atom_wl_display_close(&srv->dpy);
	tam_vte_font_cache_free(&srv->fonts);
	return is_server ? 0 : srv->last_exit_status;
}

int main(int argc, char **argv)
{
	bool server_mode = false;
	bool client_mode = strcmp(path_basename(argv[0]),
		"tam-last-client") == 0;
	bool no_wait = false;
	const char *socket_path = NULL;
	const char *config_path = NULL;
	const char *font_path = NULL;
	const char *layout_name = NULL;
	const char *term_name = NULL;
	enum tam_vte_osc52_policy osc52_cli = TAM_VTE_OSC52_WRITE;
	bool osc52_set = false;
	enum tl_notify_policy notify_cli = TL_NOTIFY_UNFOCUSED;
	bool notify_set = false;
	float pt = 0;
	bool pt_set = false;
	bool keys_mode = false;
	char **cmd = NULL;
	size_t cmd_argc = 0;

	for (int i = 1; i < argc; i++) {
		const char *s = argv[i];
		if (strcmp(s, "-e") == 0) {
			if (i + 1 >= argc) {
				usage(stderr);
				return 2;
			}
			cmd = argv + i + 1;
			cmd_argc = (size_t)(argc - i - 1);
			break;
		} else if (strcmp(s, "--server") == 0) {
			server_mode = true;
			client_mode = false;
		} else if (strcmp(s, "--client") == 0) {
			client_mode = true;
		} else if ((strcmp(s, "-S") == 0 || strcmp(s, "--socket") == 0) &&
			   i + 1 < argc) {
			socket_path = argv[++i];
		} else if (strcmp(s, "-N") == 0 || strcmp(s, "--no-wait") == 0) {
			no_wait = true;
		} else if ((strcmp(s, "-c") == 0 || strcmp(s, "--config") == 0) &&
			   i + 1 < argc) {
			config_path = argv[++i];
		} else if ((strcmp(s, "-f") == 0 || strcmp(s, "--font") == 0) &&
			   i + 1 < argc) {
			font_path = argv[++i];
		} else if ((strcmp(s, "-s") == 0 || strcmp(s, "--size") == 0) &&
			   i + 1 < argc) {
			double d = 0;
			const char *v = argv[++i];
			if (tam_parse_f64(v, strlen(v), 0, &d) != 0 || d < 3 || d > 200) {
				fprintf(stderr, "tam-last: bad size: %s\n",
					argv[i]);
				return 2;
			}
			pt = (float)d;
			pt_set = true;
		} else if ((strcmp(s, "-l") == 0 || strcmp(s, "--layout") == 0) &&
			   i + 1 < argc) {
			layout_name = argv[++i];
		} else if (strcmp(s, "--term") == 0 && i + 1 < argc) {
			term_name = argv[++i];
		} else if (strcmp(s, "--osc52") == 0 && i + 1 < argc) {
			if (tl_osc52_policy_parse(argv[++i], &osc52_cli) != 0) {
				fprintf(stderr,
					"tam-last: bad osc52 policy: %s\n",
					argv[i]);
				return 2;
			}
			osc52_set = true;
		} else if (strcmp(s, "--notify") == 0 && i + 1 < argc) {
			if (tl_notify_policy_parse(argv[++i], &notify_cli) != 0) {
				fprintf(stderr,
					"tam-last: bad notify policy: %s\n",
					argv[i]);
				return 2;
			}
			notify_set = true;
		} else if (strcmp(s, "--keys") == 0) {
			keys_mode = true;
		} else if (strcmp(s, "-v") == 0 || strcmp(s, "--version") == 0) {
			printf("tam-last %s\n", TL_VERSION);
			return 0;
		} else if (strcmp(s, "-h") == 0 || strcmp(s, "--help") == 0) {
			usage(stdout);
			return 0;
		} else {
			fprintf(stderr, "tam-last: unknown option: %s\n", s);
			usage(stderr);
			return 2;
		}
	}

	if (server_mode && client_mode) {
		fprintf(stderr,
			"tam-last: --server and --client cannot be combined\n");
		return 2;
	}
	if (layout_name != NULL && strcmp(layout_name, "list") == 0) {
		list_layouts(stdout);
		return 0;
	}

	char cwd_buf[4096];
	cwd_buf[0] = '\0';
	(void)getcwd(cwd_buf, sizeof(cwd_buf));

	struct tl_ipc_launch req;
	memset(&req, 0, sizeof(req));
	if (pt_set) {
		req.flags |= TL_IPC_F_PT_SET;
		req.pt = pt;
	}
	if (osc52_set) {
		req.flags |= TL_IPC_F_OSC52_SET;
		req.osc52 = (uint8_t)osc52_cli;
	}
	if (notify_set) {
		req.flags |= TL_IPC_F_NOTIFY_SET;
		req.notify = (uint8_t)notify_cli;
	}
	if (keys_mode)
		req.flags |= TL_IPC_F_KEYS_MODE;
	if (no_wait)
		req.flags |= TL_IPC_F_NO_WAIT;
	req.cwd = cwd_buf[0] != '\0' ? cwd_buf : NULL;
	req.shell = getenv("SHELL");
	req.config_path = (char *)config_path;
	req.font_path = (char *)font_path;
	req.layout_name = (char *)layout_name;
	req.term_name = (char *)term_name;
	req.argv = cmd;
	req.argc = cmd_argc;

	if (client_mode) {
		signal(SIGPIPE, SIG_IGN);
		char sock[256];
		char err[256];
		if (socket_path != NULL && socket_path[0] != '\0') {
			snprintf(sock, sizeof(sock), "%s", socket_path);
		} else if (tl_ipc_default_socket(sock, sizeof(sock), err,
			   sizeof(err)) != 0) {
			fprintf(stderr, "tam-last: %s\n", err);
			return 1;
		}
		return tl_ipc_run_client(sock, &req);
	}

	setup_locale();
	if (pipe(sig_pipe) != 0) {
		perror("tam-last: pipe");
		return 1;
	}
	for (int i = 0; i < 2; i++) {
		fcntl(sig_pipe[i], F_SETFD, FD_CLOEXEC);
		fcntl(sig_pipe[i], F_SETFL, O_NONBLOCK);
	}
	struct sigaction sa;
	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = on_sigchld;
	sa.sa_flags = SA_NOCLDSTOP | SA_RESTART;
	sigaction(SIGCHLD, &sa, NULL);
	struct sigaction su;
	memset(&su, 0, sizeof(su));
	su.sa_handler = on_sigusr1;
	su.sa_flags = SA_RESTART;
	sigaction(SIGUSR1, &su, NULL);
	signal(SIGPIPE, SIG_IGN);

	static struct tl_server srv;
	memset(&srv, 0, sizeof(srv));
	srv.listen_fd = -1;
	for (size_t i = 0; i < TL_SERVER_MAX_PENDING; i++)
		srv.pending[i].fd = -1;
	tam_vte_font_cache_init(&srv.fonts);
	tl_actions_init(&srv.actions);

	if (atom_wl_display_open(&srv.dpy) != 0) {
		fprintf(stderr, "tam-last: %s\n", srv.dpy.err);
		return 1;
	}

	char err[300];
	if (server_mode) {
		if (socket_path != NULL && socket_path[0] != '\0') {
			snprintf(srv.socket_path, sizeof(srv.socket_path),
				"%s", socket_path);
		} else if (tl_ipc_default_socket(srv.socket_path,
			   sizeof(srv.socket_path), err, sizeof(err)) != 0) {
			fprintf(stderr, "tam-last: %s\n", err);
			atom_wl_display_close(&srv.dpy);
			return 1;
		}
		srv.listen_fd = tl_ipc_listen(srv.socket_path, err,
			sizeof(err));
		if (srv.listen_fd < 0) {
			fprintf(stderr, "tam-last: %s\n", err);
			atom_wl_display_close(&srv.dpy);
			return 1;
		}
		struct sigaction st;
		memset(&st, 0, sizeof(st));
		st.sa_handler = on_sigterm;
		sigaction(SIGINT, &st, NULL);
		sigaction(SIGTERM, &st, NULL);
	} else {
		if (session_create(&srv, &req, -1, err, sizeof(err)) != 0) {
			fprintf(stderr, "tam-last: %s\n", err);
			atom_wl_display_close(&srv.dpy);
			tam_vte_font_cache_free(&srv.fonts);
			return 1;
		}
	}

	return run_server_loop(&srv);
}
