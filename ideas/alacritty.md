# Alacritty

## What it is

A minimal, GPU-accelerated terminal emulator in Rust by Joe Wilm,
Christian Duerr, and Kirill Chibisov; `Apache-2.0` (with MIT dual-license
on parser crates). Wayland + X11, cross-platform; active Dec 2026.
Repo: `https://github.com/alacritty/alacritty`.

The parser is the separate `vte` crate; the headless terminal core is
`alacritty_terminal` (see `alacritty-terminal.md`). Evidence level:
read from local clone `~/Code/cf-terminals/alacritty` (commit `aa5d942`,
2026-11-06) plus CSV metadata.

## Ideas worth taking

- **Grid as a ring buffer of rows with a zero offset**
  (`alacritty_terminal/src/grid/storage.rs`) — adopt (P1, 0.0.4). Same
  core idea as `foot`'s ring; avoids moving rows on scroll.
- **Separate, reusable parser and headless core**
  (`alacritty_terminal/src/lib.rs`, `term/mod.rs`) — adopt; `vt.c` and
  `term.c` already stay independent of Wayland, supporting the planned
  `P6 1.1.1` headless snapshot boundary.
- **Delegate tabs, splits, and session management to the WM/multiplexer**
  — adopt. Matches Tamlinux's `tam-pane` boundary directly.
- **Vi mode for moving through and yanking from scrollback**
  (`alacritty_terminal/src/vi_mode.rs`) — consider (post-1.0). Clean
  enum of motions (`Up`, `Down`, `First`, `Last`, word/semantic moves)
  maps well onto `tl_sel` and `tl_term` without adding tabs or splits.
- **WebAssembly build target for the core** (commit `aa5d942`) — reject
  for `tam-last`. No browser runtime goal inside `tam-last` itself.

## Tamlinux note

Alacritty's explicit "terminal only, WM does tiling" boundary is the
exact contract between `tam-last` and `tam-pane`. Its `ViMotion` model
could also stay consistent with `tam`'s key navigation conventions.

## Things to avoid

- GPU rendering (OpenGL ES 2.0+): keeps the GPU awake for little gain at
  terminal sizes; `tam-last`'s SHM software path stays simpler and cooler.
- Heavy live-reloading config language and Rust toolchain weight.

## Where to look

`~/Code/cf-terminals/alacritty/alacritty_terminal/src/grid/`,
`alacritty_terminal/src/vi_mode.rs`, `alacritty_terminal/src/term/`,
`alacritty/src/input/keyboard.rs`.
