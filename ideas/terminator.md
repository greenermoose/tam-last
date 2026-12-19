# Terminator

## What it is

A tiling/grid terminal emulator built on GTK3/VTE, originally by Chris
Jones and Matt Rose, in Python; `GPL-2.0-only`. Wayland + X11; active
(2.1.6, Sep 2026).
Repo: `https://github.com/gnome-terminator/terminator`.

Known for hierarchical tiling splits, color-coded terminal groups,
broadcast input (`Off` / `Group` / `All`), saved INI layouts with
per-pane startup commands, Python plugins, and D-Bus control.
Evidence level: researched from upstream docs and web sources
(2026-12-19); not read from source.

## Ideas worth taking

- **Broadcast / grouped input** — reject for `tam-last` (dangerous in a
  single-window terminal and conflicts with compositor focus isolation),
  **consider** only as an explicit, visibly badged opt-in workflow
  outside `tam-last` (e.g. `tmux synchronize-panes` or parallel SSH
  tools).
- **Declarative saved layouts with startup commands** — reject for
  `tam-last`; belongs in `tam-pane` / Tamlinux session launchers.
- **TUI/GUI preferences dialog & Python plugin system** — reject.

## Tamlinux note

If Fred ever wants synchronized input across multiple SSH windows,
`tmux` already provides it safely inside a multiplexer pane without
teaching `tam-last` or `tam-pane` to spray keystrokes blindly.

## Things to avoid

- Python + GTK3 + VTE + D-Bus stack.
- Silent/unbadged input broadcasting (high risk of accidental destructive
  commands in hidden panes).

## Where to look

`https://github.com/gnome-terminator/terminator`; Terminator docs on
grouping/broadcasting and INI layout serialization.
