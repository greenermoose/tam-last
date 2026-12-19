# libvterm

## What it is

A toolkit-free C99 VT220/xterm terminal emulator state machine by Paul
"LeoNerd" Evans; `MIT`. Platform-independent library; stable/slow
(0.3.3 packaged).
Canonical host: `https://launchpad.net/libvterm`.

Used historically by Neovim, Vim, and `emacs-vterm`. Emits fine-grained
damage/mover/bell/resize callbacks (`VTermScreenCallbacks`) and avoids
`malloc()` during steady-state operation. Evidence level: researched
from upstream docs and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Zero steady-state heap allocation during parsing/printing** —
  adopt as a design principle for `tam-last`'s `src/vt.c` and
  `src/term.c` (especially under fuzzing and high-throughput `cat`).
- **Explicit damage/mover/control callback struct
  (`VTermScreenCallbacks`)** — consider (P6, 1.1.1). Clean C99 pattern
  for decoupling VT state from any Wayland or headless consumer.
- **Using `libvterm` as a test oracle for VT edge cases** — consider.
  Comparing `tam-last`'s `src/vt.c` output against `libvterm` on tricky
  sequences is cheap and catches regressions.
- **Replacing `tam-last`'s own `vt.c`/`term.c` with `libvterm`** —
  reject. `libvterm` is slow-moving and lacks modern reflow, kitty
  keyboard, and graphics; Neovim itself is migrating away toward
  `libghostty-vt`.

## Tamlinux note

Great reference for the shape of a tiny C VT library ABI (`P6 1.1.1`),
but do not adopt `libvterm` as a new Tamlinux dependency.

## Things to avoid

- Depending on a stalled C library for core terminal emulation when
  modern protocols (DEC 2026/2027, kitty keys, OSC 133/9;4) keep
  evolving.

## Where to look

`https://launchpad.net/libvterm`; `include/vterm.h`
(`VTermScreenCallbacks`).
