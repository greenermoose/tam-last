# Zellij

## What it is

A modern terminal workspace and multiplexer by Aram Drevekenin and
`zellij-org`, in Rust; `MIT`. Cross-platform terminal/console; active
(v0.45.1, Aug 2026).
Repo: `https://github.com/zellij-org/zellij`.

Features a discoverable modal UI, declarative KDL layouts with
templates/swap layouts, floating/stacked panes, session resurrection
(with a safety banner before re-running commands), WASM plugins, and a
built-in authenticated HTTPS web client. Evidence level: researched
from upstream docs and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Safe session resurrection ("Press ENTER to run..." guard)** —
  consider (concept only, for Tamlinux session restore tools). Restoring
  layout/cwd/command text without silently re-executing destructive
  commands is a great safety principle.
- **Declarative workspace layout templates & swap layouts** — reject
  for `tam-last`; **consider** for `tam-pane` workspace/session sets.
- **Discoverable keybinding hint bar** — consider only as a minimal
  optional help line in `tam-last` (e.g. during search/URL mode) so
  users don't have to memorize chords.
- **WASM plugins, built-in web server, and multiplexing** — reject for
  `tam-last`.

## Tamlinux note

Zellij's "Press ENTER to run" resurrection guard is the single best UX
safety idea to borrow if Tamlinux builds persistent session restore in
`tam-pane` or a launcher. Measure Rust/WASM RAM footprint before
recommending Zellij itself on old hardware (`slowhp`/`toughbook`).

## Things to avoid

- Heavy WASM plugin runtime and built-in HTTPS web server inside a
  terminal emulator.
- Silently re-executing saved commands on session restore.

## Where to look

`https://github.com/zellij-org/zellij`; Zellij docs on Session
Resurrection, KDL Layouts, and Swap Layouts.
