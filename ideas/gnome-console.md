# GNOME Console (KGX)

## What it is

GNOME's minimal adaptive terminal emulator (originally from Phosh
mobile) by Zander Brown and GNOME contributors, in C;
`GPL-3.0-or-later`. Wayland + X11 via GTK4/VTE; active Dec 2026.
Repo: `https://gitlab.gnome.org/GNOME/console`.

Emphasizes few preferences, clean defaults, and adaptive narrow-screen
sizing. Evidence level: starter note from CSV and known design (check
against source before acting).

## Ideas worth taking

- **Small preference surface and clean defaults** — adopt (aligned with
  `tam-last`'s minimal `tam-last.ini`).
- **Visual distinction for `sudo`/root and remote sessions** —
  consider (same concept as `ptyxis.md`, rendered in `tam-last`
  `0.3.2`'s header bar).
- **GTK4/VTE/tabs** — reject.

## Things to avoid

- Adding dozens of tweakable knobs when sensible defaults work.

## Where to look

`https://gitlab.gnome.org/GNOME/console`; header-bar state styling and
minimal preferences design.
