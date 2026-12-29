# Dependency ledger

Every library tam-last uses is listed here, with why it is needed and
which version removes it. The goal is the C library, libtam and
tam-atom's window code, and nothing else (`arch/principles.md`). Update this file in the same change
as any dependency change.

## Direct dependencies (0.0.1)

`readelf -d build/tam-last` lists only `libc.so.6` and `libm.so.6` as
NEEDED.

- **The C library** (glibc on Arch and Gentoo, musl on Alpine and Void)
  - **Why:** system calls and standard C. We use X/Open 7 interfaces
    (`-D_XOPEN_SOURCE=700`: `posix_openpt`).
  - **Planned exit:** none; it is the goal.
- **libm** (the C library's maths half)
  - **Why:** `sqrtf`, `floorf`, `ceilf`, `roundf` in the rasterizer and
    font metrics.
  - **Planned exit:** none; it is part of standard C.
- **libtam** (static, `$(LIBTAM_PREFIX)/lib/libtam.a`)
  - **Why:** `tam_uni`: UTF-8 decoding and character widths. The tests
    also use `tam_key` for the round trip. From 0.0.5, `tam_ini` for the
    configuration file and `tam_path` for its location. From 0.3.15,
    `libtam-keymap.a` (libtam 0.31.0 or later) matches Compose and
    dead-key sequences. From 0.3.25, `libtam-vte.a` (libtam 0.36.0 or
    later) is the terminal core. From 0.3.27, libtam 0.43.1 or later, as
    tam-atom needs.
  - **Planned exit:** none; it is the goal.
- **tam-atom** (static, `$(ATOM_PREFIX)/lib/libatom.a`, 0.6.20 or later)
  - **Why:** from 0.3.27, the window, input, clipboard and shared-memory
    code, and through it `libtam-wire`. tam-last had its own copy. The
    linker takes only those parts, so no widget is in the binary.
  - **Planned exit:** none.

## Build-time only

- **make and a C17 compiler.** Plain Make; no other build system.
- **ASan and UBSan** from the compiler, for `make sanitize`.
- **A POSIX sh** runs `tests/headless.sh`, and **tam-pane** (optional)
  is the compositor it runs under.
- **Kernel headers** (optional): `tests/test_keys.c` checks our evdev
  table against `linux/input-event-codes.h` when it is installed.

## Run time, not linked

- **A Wayland compositor** with `wl_compositor` version 4 or later,
  `wl_shm`, `xdg_wm_base` and a seat. With `wp_viewporter` and
  `wp_fractional_scale_manager_v1` as well, text is sharp on scaled
  outputs; without them, tam-last draws at scale 1.
- **A TrueType font** with glyf outlines.

## What other terminals use that we do not

- **libwayland-client and wayland-scanner:** libtam-wire
  and its generated protocol tables.
- **xkbcommon:** our own evdev table and layout (libtam's `src/vte/`). The
  compositor's XKB keymap is read by libtam-keymap, only to choose a layout
  and the Compose key.
- **FreeType, fontconfig, harfbuzz** (foot through fcft, and almost every
  other terminal): our own TrueType parser and rasterizer, and a short
  list of font paths. Fred decided on 2026-11-17 that FreeType would come
  in only if our text looked worse than foot's side by side; on the same
  day he found 0.0.2's text as crisp as foot's, so it stays out.
- **pixman** (foot): our own fills and alpha blending.
- **utf8proc** (foot, for grapheme clusters): libtam's `tam_uni` and the
  C library's `wcwidth` for now; grapheme clusters are an open point.
- **libtsm** (havoc): our own parser and screen.
- **tllist** (foot): plain arrays.
- **meson and ninja.**
