# Ptyxis

## What it is

A container-oriented terminal emulator for GNOME by Christian Hergert,
in C; `GPL-3.0-or-later`. GTK4/VTE, Wayland + X11; active Dec 2026
(default in Fedora/RHEL/Ubuntu).
Repo: `https://gitlab.gnome.org/chergert/ptyxis`.

Built around Podman, Toolbox, Distrobox, and JHBuild profiles, pinned
and restorable tabs, a searchable tab overview, `sudo`/SSH visual
indicators, and a host-side helper (`ptyxis-agent`). Evidence level:
researched from upstream docs and web sources (2026-12-19); not read
from source.

## Ideas worth taking

- **Subtle `sudo` / SSH context indicator in the header bar** —
  consider (post-1.0). `tam-last` already inspects the foreground
  process via `tcgetpgrp()` + `/proc/<pid>/comm` (`0.3.1`) and renders
  a header bar (`0.3.2`). Tinting the header strip or showing a tiny
  marker when running `sudo`/`su` or `ssh` gives clear safety feedback
  at zero extra subprocess cost.
- **Host-side agent boundary (`ptyxis-agent`)** — reject for `tam-last`
  (not sandboxed inside Flatpak), but worth noting as a clean pattern
  for separating privileged/host PTY spawning from UI rendering.
- **Container profiles, pinned/restorable tabs, and tab overview** —
  reject for `tam-last`; belongs in a session launcher or `tam-pane`.

## Tamlinux note

Visual `sudo`/SSH/remote indicators in `tam-last`'s existing header bar
(or `tam-pane` window borders) prevent costly mistakes when juggling
local and remote/elevated windows.

## Things to avoid

- GTK4 + libadwaita + VTE dependency stack.
- Baking container-runtime discovery directly into the terminal core.

## Where to look

`https://gitlab.gnome.org/chergert/ptyxis`; `ptyxis-agent` design and
foreground-process indicator handling.
