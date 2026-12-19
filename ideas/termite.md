# Termite

## What it is

A keyboard-centric GTK/VTE terminal emulator by Daniel Micay, in C++;
`LGPL-2.0-or-later` (exact variant unverified). Wayland + X11; archived
in 2021 in favor of Alacritty.
Repo: `https://github.com/thestinger/termite`.

Offered modal keyboard selection, URL hints, and scrollback completion/
search with no tabs or splits; famously required a `vte-ng` fork.
Evidence level: starter note from CSV and known design (check against
source before acting).

## Ideas worth taking

- **Keyboard-driven URL hints and scrollback search** — adopt (already
  implemented in `tam-last` P3, 0.2.2).
- **Modal keyboard selection & scrollback word completion** — consider
  (post-1.0, alongside `alacritty.md`'s vi mode).
- **No tabs or splits by design** — adopt.

## Tamlinux note

Termite's forced `vte-ng` fork is a cautionary tale for embedding a
toolkit widget that doesn't expose the hooks you need — validating
`tam-last`'s decision to own its own VT core.

## Things to avoid

- Depending on downstream-forked toolkit widgets (`vte-ng`) that stall
  when upstream diverges.

## Where to look

`https://github.com/thestinger/termite`; README and selection/hints
logic.
