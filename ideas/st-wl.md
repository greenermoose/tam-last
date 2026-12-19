# st-wl

## What it is

A Wayland port of suckless `st` by Michael Forney, in C using
`wld`/`neuwld`; inherited `MIT/X Consortium` (unverified for this
repo). Wayland; legacy port, activity unverified.
Repo: `https://github.com/michaelforney/st`.

Evidence level: starter note from CSV and known design (check against
source before acting).

## Ideas worth taking

- **Minimalist `st`-style Wayland client lineage** — reject. Historical
  reference only; `tam-last` already exceeds `st-wl` with native
  fractional scaling, TrueType rasterization, scrollback, IME, and
  kitty keyboard protocol.

## Things to avoid

- Depending on dormant `wld`/`neuwld` wrappers or unverified patch
  lineage forks.

## Where to look

`https://github.com/michaelforney/st`.
