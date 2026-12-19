# sakura

## What it is

A minimal GTK3/VTE terminal emulator by David Gómez Espinosa, in C;
`GPL-2.0`. Wayland + X11; maintained Dec 2026.
Repo: `https://github.com/dabisu/sakura`.

Adds tabs, per-tab colorsets, and a right-click context menu on top of
VTE. Evidence level: starter note from CSV and known design (check
against source before acting).

## Ideas worth taking

- **How thin a terminal wrapper can stay** — adopt as a sanity check
  against feature creep in `tam-last`.
- **Tabs, per-tab colorsets, and GTK context-menu configuration** —
  reject for `tam-last` (`tam-pane` owns layout; `tam_ini` owns
  config).

## Things to avoid

- Relying on GTK3/VTE instead of owning the VT core and Wayland path.

## Where to look

`https://github.com/dabisu/sakura`; `src/sakura.c`.
