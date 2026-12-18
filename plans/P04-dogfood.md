# P4: Dogfood (0.3.x)

**Status:** in progress (0.3.13, 2026-12-07). Fred has used tam-last daily since
Tamlinux 0.7.0. Foot left Tamlinux during 0.7.

## Goal

Fred uses tam-last as his terminal every day.

## Versions

- **0.3.0** *(done, 2026-11-26)* Built and installed from source into
  Tamlinux (`/usr/bin/tamlinux/tam-last`) starting in Tamlinux 0.7.0;
  Fred has been using `tam-last` in place of `foot` since Tamlinux 0.7.0,
  with `foot` kept installed as fallback.
- **0.3.1** *(done, 2026-11-28)* Daily-use polish adopted from
  `ideas/kwi.md`:
  - Procedural Powerline (`U+E0B0..E0BF`, `U+E0D2`, `U+E0D4`), git-branch
    (`U+F5D0..F60D`), and Legacy Computing sextant/wedge
    (`U+1FB00..1FB6F`) symbols in `src/font/symbols.c` via `tl_box_draw()`.
  - OSC `9;4` progress reporting in `src/osc.c` (strictly bounded state
    0–4 and percent 0–100, rendered as a subtle top-edge progress strip in
    `src/render.c`, zero animation timers).
  - Save scrollback and visible screen output to a UTF-8 file
    (`Ctrl+Shift+S`, writing mode `0600` with `O_EXCL` under
    `$XDG_STATE_HOME/tam-last/` or `~/.local/state/tam-last/`, with brief
    bottom-bar confirmation).
  - Linux `tcgetpgrp()` + `/proc/<pid>/comm` foreground-process close
    guard (`confirm-close = yes` default in `tam-last.ini`) and
    length-bounded, control-char-sanitized fallback window title when no
    OSC `0`/`2` title is set.
- **0.3.x** *(in progress)* Fixes from daily use, each recorded in `bugs/`.

## Acceptance

- A week of daily use with no critical or high bugs open (underway since
  Tamlinux 0.7.0, 2026-11-26).
- All `0.3.1` items have unit tests (including fuzz/bounds checks for
  OSC `9;4`, symbol coverage, scrollback dump/save, `/proc` comm
  sanitization, fallback title formatting, and `confirm-close` config) and
  pass `make test` and `make sanitize`.

## Dependencies

- None added (`readelf -d build/tam-last` lists only `libc.so.6` and
  `libm.so.6`).

## Decisions

- **2026-11-26 (Tamlinux 0.7.0):** `tam-last` entered Tamlinux alongside
  `tam-pane`; Fred began using `tam-last` in place of `foot` with `foot`
  retained as fallback.
- **2026-11-28:** All four `0.3.1` daily-use polish items promoted from
  `consider` to `adopt` and implemented.

## Open points

- None.
