# Deepin Terminal

## What it is

Deepin's Qt/DTK terminal emulator (`linuxdeepin`), in C++;
`GPL-3.0-or-later`. Wayland + X11 via Qt/DTK (completeness unverified);
active Dec 2026.
Repo: `https://github.com/linuxdeepin/deepin-terminal`.

Combines workspace windows, remote/SSH host management, Quake mode,
splits, and theming. Evidence level: starter note from CSV and known
design (check against source before acting).

## Ideas worth taking

- **Bundled SSH manager, Quake mode, splits, and workspace manager** —
  reject for `tam-last` (belongs in `~/.ssh/config`, `tam-pane`, and
  `tam-dock` Quick Launch).

## Things to avoid

- Heavy Qt/DTK desktop framework stack and all-in-one feature sprawl.

## Where to look

`https://github.com/linuxdeepin/deepin-terminal`.
