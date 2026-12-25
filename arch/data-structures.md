# Data structures

What tam-last 0.0.1 keeps in memory, module by module, and what comes
next.

## The application (`src/main.c`)

`struct app` holds one of each: the window, the screen, the font, the pty,
the keyboard state, the palette, focus, and key-repeat state. Sizes come
in two units: the window's size in logical pixels, which the compositor
sets, and the buffer's size in device pixels, which is the logical size
times the output's scale (in 120ths, from fractional-scale-v1). The font
is opened at 96 dpi times that scale, so cells, padding and glyphs are
all in device pixels, and the viewport shows the buffer at the logical
size. There is one window per process until the server mode (P3).

## The window (tam-atom's `atom/wl.h` and `atom/shm.h`)

`struct atom_wl_display` is the connection: the globals, the seat, who has
focus, the clipboard and the input method. `struct atom_wl_window` is one
window: its Wayland objects, the pending size, the frame callback id
(non-zero while a frame is in flight), and two `struct atom_buffer`. Each is
a shared-memory XRGB8888 image with a busy flag that `wl_buffer.release`
clears. A buffer of the wrong size is replaced when it is next needed.

Socket buffers, object ids and queued descriptors are libtam-wire's
(`tam_wire.h`).

## The screen (`include/tam-last/term.h`)

- `struct tl_cell`: code point, foreground, background (each a 32-bit
  color: default, palette index, or direct RGB in the low 24 bits), and
  16 bits of attributes. 16 bytes per cell; an 80 x 24 screen is 30 KiB.
- The grid is one array of `cols * rows` cells, row by row. Scrolling is
  a `memmove`. The right half of a wide character is a cell holding
  `TL_CELL_WIDE_TAIL`.
- The cursor, the pending-wrap flag (the last column was written; wrap
  before the next character), the pen, the saved cursor, the modes, a
  dirty flag, and a 256-byte buffer of replies to queries.
- `struct tl_vt`: the parser state, up to 32 parameters (each capped at
  65535, with a flag for colon sub-parameters), the private marker, the
  first intermediate byte, and up to 4 bytes of a pending UTF-8
  sequence.

0.0.4 replaces the single grid with pages of rows for scrollback.

## The font (`include/tam-last/font.h`, `ttf.h`)

- The font file is `mmap`ed read-only; `struct tl_ttf` keeps offsets of
  the tables we read and the chosen cmap subtable.
- `struct tl_outline`: growable arrays of points (x, y in font units,
  on-curve flag) and contour ends, reused for every glyph.
- The glyph cache is an open-addressed hash table keyed by code point and
  width in cells, holding one coverage mask per glyph, exactly cell-sized
  (`cell_w * span` by `cell_h` bytes). It doubles at 70% load up to 16384
  slots, then starts again empty. At 7 x 17 a mask is 119 bytes.

## The keyboard (`include/tam-last/keys.h`)

`struct tl_kbd`: a 128-bit bitmap of the evdev codes held now, and the
Caps Lock and Num Lock states. The layout is a constant table of
`{unshifted, shifted}` characters indexed by evdev code.
