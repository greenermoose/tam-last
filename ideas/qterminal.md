# QTerminal

## What it is

LXQt's lightweight Qt 6 terminal built on `QTermWidget` (`libqtermwidget6`),
in C++; `GPL-2.0-or-later` with `BSD-3-Clause` components. Wayland +
X11; active (2.5.0, Nov 2026).
Repo: `https://github.com/lxqt/qterminal`.

Supports drop-down mode, tabs, splits, bookmarks, OSC 8 hyperlinks,
silence notifications, visual bell, `Shift+Click` range selection, and
D-Bus control. Evidence level: researched from upstream docs and web
sources (2026-12-19); not read from source.

## Ideas worth taking

- **Silence / activity monitoring notification** (alert when output
  stops in an unfocused window) — consider (post-1.0, low cost).
  Complements OSC 777/99 notifications (`0.2.2`) when monitoring long
  builds or downloads that do not emit OSC sequences. Must use idle
  timeout carefully so idle terminals still sleep with zero timers.
- **Visual bell option** — consider (tiny flash or header-bar tint
  instead of audio, zero extra deps).
- **`Shift+Click` range selection** — consider (small improvement to
  `src/select.c`).
- **OSC 8 hyperlinks** — adopt (already in `tam-last` P3, 0.2.0).
- **Drop-down hacks, tabs, splits, D-Bus** — reject for `tam-last`.

## Tamlinux note

QTerminal 2.5's cleanup of X11-specific focus/exit hacks reinforces
that Wayland drop-down UX belongs in `tam-pane` rather than in
toolkit-level client workarounds.

## Things to avoid

- Qt 6 and `QTermWidget` dependencies.
- Polling timers running on every idle window (guard any silence watch
  so it is opt-in and disarmed once triggered).

## Where to look

`https://github.com/lxqt/qterminal`; LXQt 2.5 release notes for
`qterminal` and `qtermwidget`.
