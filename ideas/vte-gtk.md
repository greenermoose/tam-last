# VTE (GTK)

## What it is

GNOME's embeddable GTK3/GTK4 terminal widget library, in C++;
`LGPL-3.0-or-later`. Wayland + X11 via GTK; active (0.84.3 Dec 2026).
Repo: `https://gitlab.gnome.org/GNOME/vte`.

Combines PTY management, VT emulation, reflow, OSC 8, shell-integration
`termprops`, and accessibility (ATK/AT-SPI) inside one widget. Evidence
level: starter note from CSV and known design (check against source
before acting).

## Ideas worth taking

- **Shell-integration `termprops` (typed properties emitted via OSC)**
  — consider as a clean concept alongside OSC `9;4` and OSC `133` for
  surfacing shell metadata safely with strict bounds.
- **Accessibility tree boundary** — note for long-term post-1.0
  consideration (avoiding GTK/AT-SPI coupling inside `tam-last` core).
- **Embedding VTE inside `tam-last`** — reject. Violates libc +
  `libtam` and own-the-path principles.

## Things to avoid

- Using VTE when you need control over key encoding, rasterization, or
  zero-toolkit dependencies (see `termite.md`'s `vte-ng` fork lesson).

## Where to look

`https://gitlab.gnome.org/GNOME/vte`; `termprops` documentation.
