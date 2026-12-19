# ROXTerm

## What it is

A GTK3/VTE terminal emulator by Tony Houghton, in C;
`GPL-2.0-or-later` with `LGPL` parts. Wayland + X11; active (3.18.3,
Nov 2026).
Repo: `https://github.com/realh/roxterm`.

Offers GNOME-Terminal-like profiles without GNOME deps, a separate
configuration GUI process, per-profile CSS, and OSC 52 via PTY
interception. Evidence level: starter note from CSV and known design
(check against source before acting).

## Ideas worth taking

- **Separate configuration process** — reject for `tam-last` (a single
  `tam_ini` file needs no GUI config app), **consider** as a general
  principle if any Tamlinux tool ever adds a settings UI.
- **OSC 52 clipboard policy** — adopt (already implemented directly in
  `tam-last` `src/osc.c` without PTY interception hacks).

## Things to avoid

- Intercepting PTY traffic outside the VT parser just to work around a
  widget library's missing OSC 52 support.
- GTK3/VTE dependency stack.

## Where to look

`https://github.com/realh/roxterm`; profile separation and OSC 52
handling.
