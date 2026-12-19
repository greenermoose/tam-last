# Twin

## What it is

A text-mode windowing environment by Massimiliano Ghilardi, in C;
`GPL-2.0`. Terminal/console, X11, cross-platform; active-ish Dec 2026.
Repo: `https://github.com/cosmos72/twin`.

Provides overlapping text windows, mouse support, truecolor, networked
clients, and attach/detach displays across console/X11/itself.
Evidence level: starter note from CSV and known design (check against
source before acting).

## Ideas worth taking

- **Attach/detach display protocol separating app UI from display** —
  conceptual reference only (overlaps `tam-pane` and Wayland itself).
- **Overlapping text-mode desktop inside a terminal** — reject for
  `tam-last` (far too heavy and redundant under `tam-pane`).

## Things to avoid

- Building a second window manager inside a terminal emulator.

## Where to look

`https://github.com/cosmos72/twin`.
