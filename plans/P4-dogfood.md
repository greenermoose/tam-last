# P4: Dogfood (0.3.x)

**Status:** not started.

## Goal

Fred uses tam-last as his terminal every day, with foot one key away.

## Versions

- **0.3.0** Packaged in `tamlinux-packages`; the Tamlinux terminal key
  can start tam-last; foot stays installed.
- **0.3.1** Daily-use polish gleaned from `ideas/kwi.md` (all items
  default to `consider`; decided 2026-11-28 to track here after `0.3.0`
  starts):
  - Procedural Powerline (`U+E0B0..E0BF`, `U+E0D2`, `U+E0D4`), git-branch
    (`U+F5D0..F60D`), and Legacy Computing sextant/wedge
    (`U+1FB00..1FB3B`+) symbols in `src/font/box.c`.
  - OSC `9;4` progress reporting in `src/osc.c` (bounded state 0–4,
    percent 0–100, surfaced subtly in title or thin progress strip).
  - Save scrollback and visible screen output to a file (`tl_term` ring
    dump, zero extra dependencies).
  - Linux `tcgetpgrp()` + `/proc/<pid>/comm` foreground-process close
    guard and length-bounded, sanitized fallback window title.
- **0.3.x** Fixes from daily use, each recorded in `bugs/`.

## Acceptance

- A week of daily use with no critical or high bugs open.
- Any `0.3.1` items promoted from `consider` to `adopt` have unit tests
  (including fuzz/bounds checks for OSC `9;4` and symbol coverage) and
  pass `make test` and `make sanitize`.

## Dependencies

- None added.

## Open points

- Whether tam-last enters Tamlinux alongside tam-pane (Tamlinux 0.7) or
  earlier. Fred decides; inclusion goes through `fred-stage include`.
- Which `0.3.1` items (currently `consider` in `ideas/kwi.md`) Fred wants
  to promote to `adopt` during dogfooding versus defer to P6.
