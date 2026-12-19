# libtsm

## What it is

A renderer-independent VT100–VT520 state machine library originally by
David Herrmann (kmscon project), in ISO C; `MIT` (with
`LGPL-2.1-or-later` component noted in some packaging — check file
headers before reuse). Linux-oriented, libc-only runtime; active
(4.8.1 packaged Dec 2026).
Repo: `https://github.com/kmscon/libtsm`.

Separates the byte parser/VTE (`tsm_vte_input`) from screen/history/
selection storage (`tsm_screen`) and tracks per-cell/row **age** for
damage diffing. Evidence level: researched from upstream docs and web
sources (2026-12-19); not read from source.

## Ideas worth taking

- **Monotonic cell/row "age" counter for damage tracking** — consider
  (P6, 1.1.1). Simpler than dirty-rect merging when multiple renderers
  or snapshot readers inspect the same screen at different rates: a
  reader just compares `row_age > last_drawn_age`.
- **Clean `tsm_vte` / `tsm_screen` split with libc-only runtime** —
  adopt as architectural confirmation (mirrors `tam-last`'s `src/vt.c`
  vs. `src/term.c`).
- **Replacing `src/vt.c` and `src/term.c` with `libtsm`** — reject
  (same reason as `havoc.md`: owning the parser and screen in
  `tam-last` is a core project goal).

## Tamlinux note

Unlike `libvterm`, `libtsm` is actively maintained (via `kmscon` 10).
Its monotonic age-counter damage model is a very clean C fit for
`P6 1.1.1`'s frame-snapshot boundary ("per-row identities/versions").

## Things to avoid

- Outsourcing the heart of `tam-last` to an external state machine.
- Assuming all files in `libtsm` share one license without checking
  headers.

## Where to look

`https://github.com/kmscon/libtsm`; `src/tsm/libtsm.h`, `tsm-vte.c`,
and `tsm-screen.c` (age/damage tracking).
