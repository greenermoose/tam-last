# Tilda

## What it is

A configurable drop-down terminal emulator by `lanoxx`, in C;
`GPL-2.0-or-later` majority. Primarily X11 (Wayland limited/unverified);
slow-moving Dec 2026.
Repo: `https://github.com/lanoxx/tilda`.

Offers extensive position, size, and appearance settings with tabs on
GTK/VTE. Evidence level: starter note from CSV and known design (check
against source before acting).

## Ideas worth taking

- **Percentage-based scratchpad sizing & anchor edge** — reject for
  `tam-last`, **consider** as a config concept for `tam-pane`
  scratchpad rules.
- **X11 drop-down positioning inside the client** — reject (fails on
  Wayland; see `guake.md`, `ddterm.md`, `yakuake.md`).

## Things to avoid

- Large drop-down appearance knob surfaces and X11-bound positioning.

## Where to look

`https://github.com/lanoxx/tilda`; drop-down geometry options.
