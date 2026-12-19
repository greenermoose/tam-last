# pyte

## What it is

An in-memory VTXXX terminal emulator in pure Python by Selectel /
Sergei Lebedev; `LGPL-3.0-only`. Headless cross-platform library;
stable/slow (0.8.2, 2023).
Repo: `https://github.com/selectel/pyte`.

Provides a simple screen/stream API for scraping and testing TUIs.
Evidence level: starter note from CSV and known design (check against
source before acting).

## Ideas worth taking

- **Headless in-memory VT oracle for automated TUI testing** —
  consider *the pattern* in **Lua 5.5 / C** (using `tam-last`'s own
  headless `vt.c` + `term.c` in CI), **not** Python `pyte` (no Python
  in Tamlinux repositories).

## Things to avoid

- Adding Python dependencies to Tamlinux test suites.

## Where to look

`https://github.com/selectel/pyte` (design reference only).
