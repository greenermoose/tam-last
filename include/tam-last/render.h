/* Drawing the grid into pixels. */
#ifndef TL_RENDER_H
#define TL_RENDER_H

#include <stdbool.h>
#include <stdint.h>

#include "tam-last/font.h"
#include "tam-last/search.h"
#include "tam-last/select.h"
#include "tam-last/term.h"
#include "tam-last/url.h"

/* Draw t into a width x height XRGB8888 image with pad pixels of margin.
 * focused draws the active cursor, otherwise an outline. */
void tl_render(const struct tl_term *t, struct tl_font *f,
	const struct tl_palette *pal, uint32_t *pixels, int width, int height,
	int pad, bool focused);

/* Draw only the rows where rows[y] is true, or everything when full is true. */
void tl_render_rows(const struct tl_term *t, struct tl_font *f,
	const struct tl_palette *pal, uint32_t *pixels, int width, int height,
	int pad, bool focused, const struct tl_sel *sel,
	const struct tl_search *search, const bool *rows, bool full);

/* Draw URL mode underlines and hint badges overlaid on the grid. */
void tl_render_urls(const struct tl_term *t, struct tl_font *f,
	const struct tl_palette *pal, uint32_t *pixels, int width, int height,
	int pad, const struct tl_url_mode *urls);

/* Draw a single-row status/overlay bar (e.g. for --keys) at grid row y_row. */
void tl_render_bar(struct tl_font *f, const struct tl_palette *pal,
	uint32_t *pixels, int width, int height, int pad, int y_row, int cols,
	const char *text);

/* Height in device pixels of the bottom footer bar (0 if font is NULL). */
int tl_footer_height(const struct tl_font *f, int pad);

/* Draw the program's bottom footer bar (OSC 7777) into a width x footer_h
 * strip flush to the window bottom, matching the window header chrome:
 * right aligned right, left clipped to the space before it. */
void tl_render_footer(struct tl_font *f, const struct tl_palette *pal,
	uint32_t *pixels, int width, int footer_h, int pad,
	const char *left, const char *right, bool focused);

/* Width of UTF-8 text in cells, as the bars draw it. */
int tl_render_text_cols(const char *text);

/* Draw (or clear) the subtle OSC 9;4 progress strip along the top edge.
 * Returns the pixel height of the strip touched (0 if height <= 0). */
int tl_render_progress(const struct tl_term *t, const struct tl_font *f,
	const struct tl_palette *pal, uint32_t *pixels, int width, int height);

struct tl_preedit {
	const char *text;       /* UTF-8 preedit text, or NULL/empty */
	int32_t cursor_begin;   /* byte offset in text, or -1 if hidden */
	int32_t cursor_end;     /* byte offset in text, or -1 if hidden */
};

/* Draw an active IME preedit string overlaid at the terminal cursor.
 * Returns the last grid row touched (or -1 if nothing was drawn). */
int tl_render_preedit(const struct tl_term *t, struct tl_font *f,
	const struct tl_palette *pal, uint32_t *pixels, int width, int height,
	int pad, const struct tl_preedit *pe);

/* Height in device pixels of the window header bar (0 if font is NULL). */
int tl_header_height(const struct tl_font *f, int pad);

/* Compute the top-right close-button rectangle in device pixels within a
 * width x header_h header strip. */
void tl_header_close_rect(int width, int header_h,
	int *x, int *y, int *w, int *h);

/* Draw the top window header bar with title text, optional scrollback offset
 * indicator (when scroll_offset > 0), right-aligned "tam-last v<VERSION>"
 * label, and top-right X close button. */
void tl_render_header(struct tl_font *f, const struct tl_palette *pal,
	uint32_t *pixels, int width, int header_h, int pad,
	const char *title, int scroll_offset, bool focused,
	bool close_hover, bool close_pressed);

#endif
