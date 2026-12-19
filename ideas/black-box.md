# Black Box

## What it is

A GTK4/VTE terminal emulator by Paulo Queiroz (`raggesilver`), in Vala;
`GPL-3.0-or-later`. Wayland + X11 via GTK4/VTE; maintained slowly Dec
2026.
Repo: `https://gitlab.gnome.org/raggesilver/blackbox`.

Focuses on visual polish, Tilix-compatible color schemes, and regex
scrollback search. Evidence level: starter note from CSV and known
design (check against source before acting).

## Ideas worth taking

- **Interoperable color-scheme file conventions** (like Tilix JSON
  palettes) — consider only as a simple theme-generator input for
  Tamlinux themes, not a new parser inside `tam-last` (`tam_ini`
  already holds the 16 colors + fg/bg).
- **Regex scrollback search** — reject for now (literal/case-insensitive
  search in `src/search.c` stays fast and ReDoS-free).

## Things to avoid

- Vala + GTK4 + VTE stack and complex runtime regex engines on large
  scrollback buffers.

## Where to look

`https://gitlab.gnome.org/raggesilver/blackbox`; scheme format and
search UX.
