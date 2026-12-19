# Pantheon Terminal

## What it is

elementary OS's minimal GTK/VTE terminal emulator, in Vala;
`GPL-3.0-only` per Arch (older LGPL records differ). Wayland + X11;
active Dec 2026.
Repo: `https://github.com/elementary/terminal`.

Emphasizes restrained preferences, tabs, and following the system color
scheme via Granite/GTK/VTE. Evidence level: starter note from CSV and
known design (check against source before acting).

## Ideas worth taking

- **Restrained DE-default preferences & automatic system palette** —
  adopt as UX philosophy (matches `tam-last`'s tight `tam-last.ini`).
- **Granite/Vala/GTK/VTE stack & tabs** — reject.

## Things to avoid

- Unnecessary settings bloat; stick to defaults that match the rest of
  the desktop.

## Where to look

`https://github.com/elementary/terminal`.
