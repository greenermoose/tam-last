# GNOME Terminal

## What it is

GNOME's traditional terminal emulator, in C and C++ (split unverified);
`GPL-3.0-or-later`. Wayland + X11 via GTK/VTE; active Dec 2026.
Repo: `https://gitlab.gnome.org/GNOME/gnome-terminal`.

Canonical reference consumer of VTE with profiles, tabs, reflow on
resize, and `dconf`/`gsettings` configuration. Evidence level: starter
note from CSV and known design (check against source before acting).

## Ideas worth taking

- **Resize reflow compatibility behavior** — consider as a behavioral
  reference if `tam-last` ever adds soft-wrap reflow.
- **`dconf`/`gsettings` config, tabs, and profile dialogs** — reject;
  `tam-last` uses plain-text `tam_ini` and delegates window/tab sets to
  `tam-pane`.

## Things to avoid

- Heavy GNOME/GTK/VTE/D-Bus/`dconf` desktop stack.

## Where to look

`https://gitlab.gnome.org/GNOME/gnome-terminal`; VTE behavior notes.
