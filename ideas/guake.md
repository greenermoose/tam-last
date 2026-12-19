# Guake

## What it is

A GNOME-oriented Quake-style drop-down terminal in Python and C;
`GPL-2.0-or-later`. Native global hotkey on X11; requires a
compositor-bound shortcut on Wayland; maintained slowly Dec 2026.
Repo: `https://github.com/Guake/guake`.

Features `F12` toggle, tabs/splits, multi-monitor placement, and a pin
toggle against focus-loss hiding. Evidence level: researched from
upstream docs and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Pin-against-focus-loss toggle for scratchpads** — reject for
  `tam-last`, **consider** for `tam-pane` scratchpads so a quick
  reference terminal can stay visible while clicking another window.
- **Architectural lesson: client-side global hotkeys fail on Wayland**
  (`libkeybinder3` vs. Wayland input isolation) — adopt as a settled
  design rule. Never attempt client-side key grabbing; `tam-pane` owns
  global shortcuts.

## Tamlinux note

Guake's Wayland failure mode (working only over XWayland clients,
broken over native Wayland clients) confirms why Tamlinux keeps global
hotkeys and scratchpad geometry strictly inside `tam-pane`.

## Things to avoid

- X11 global hotkey listeners (`libkeybinder`) and XWayland-dependent
  window positioning.
- Python + GTK/VTE + D-Bus weight.

## Where to look

`https://github.com/Guake/guake`; Arch Wiki / Guake Wayland docs on
`guake-toggle` via compositor shortcuts.
