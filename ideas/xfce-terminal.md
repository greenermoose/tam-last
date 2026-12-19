# Xfce Terminal

## What it is

Xfce's lightweight GTK3/VTE terminal emulator, in C; `GPL-2.0-or-later`.
Wayland + X11; active (1.2.0, 2026-03-08).
Repo: `https://gitlab.xfce.org/apps/xfce4-terminal`.

Includes an optional `--drop-down` mode using `gtk-layer-shell` on
Wayland compositors implementing `wlr-layer-shell-v1`, per-tab colors,
and compact chrome mode. Evidence level: researched from upstream docs
and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Handling Wayland output hotplug/disconnect cleanly in anchored
  windows** (v1.2 fixes) — consider. Checking `wl_output` removal
  gracefully in `src/wl/` avoids crashes/mis-sizing when monitors
  unplug or flap (relevant to Tamlinux's DP-2/HDMI-A-1 stability work).
- **Compact chrome option** — adopt (already implemented in `tam-last`
  `0.3.2` via `header = yes/no`).
- **Built-in drop-down mode via `gtk-layer-shell` and per-tab colors**
  — reject for `tam-last` (belongs in `tam-pane` scratchpads).

## Tamlinux note

Good lesson for any Wayland scratchpad client: drop-down toggling must
be invoked via a compositor shortcut (`xfce4-terminal --drop-down`),
never by client-side key snooping.

## Things to avoid

- GTK3/VTE/`gtk-layer-shell` dependencies in `tam-last`.

## Where to look

`https://gitlab.xfce.org/apps/xfce4-terminal`; v1.2.0 release notes on
Wayland drop-down and output-disconnect handling.
