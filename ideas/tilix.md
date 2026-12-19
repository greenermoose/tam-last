# Tilix

## What it is

A tiling GTK3/VTE terminal emulator by `gnunn1`, in D (via GtkD);
`MPL-2.0`. Wayland + X11; minimal maintenance (maintainers wanted;
1.9.6 in 2023).
Repo: `https://github.com/gnunn1/tilix`.

Supports tiling splits, drag-and-drop panes between windows,
synchronized input, and saved sessions/layouts. Evidence level: starter
note from CSV and known design (check against source before acting).

## Ideas worth taking

- **Saved session/layout schema** — reject for `tam-last`, **consider**
  as a reference for `tam-pane` workspace layout serialization.
- **Drag-and-drop pane tiling & synchronized input** — reject for
  `tam-last` (`tam-pane` owns tiling; `tmux` owns synchronized panes).

## Tamlinux note

Tilix's stalled maintenance underscores the risk of niche UI language
bindings (`GtkD`) for core desktop components.

## Things to avoid

- D/GtkD/GTK3/VTE stack and unmaintained tiling-terminal codebases.

## Where to look

`https://github.com/gnunn1/tilix`; JSON session layout schema and color
scheme format.
