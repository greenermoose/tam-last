# Hollow

## What it is

A GPU-accelerated terminal and multiplexer built on `libghostty-vt` by
Francis Belanger (`sudo-tee`), in Zig with LuaJIT config/plugins;
`MIT`. Windows/WSL primary; basic X11/XWayland on Linux (not fully
supported yet); active 2026.
Repo: `https://github.com/sudo-tee/hollow`.

Uses LuaJIT FFI for panes, overlays, widgets, keymaps, and event hooks,
plus a helper agent for WSL/SSH/container contexts. Evidence level:
researched from upstream docs and web sources (2026-12-19); not read
from source.

## Ideas worth taking

- **Thin host + `libghostty-vt` + clean plugin/event boundary** —
  interesting structural experiment validating decoupled VT cores.
- **LuaJIT FFI directly into internal VT structs** — reject for
  `tam-last` (Tamlinux standardized on **Lua 5.5**, not LuaJIT, and
  `tam-last` stays on `tam_ini` without an embedded VM).
- **Windows-first XWayland Linux support** — reject.

## Things to avoid

- Exposing raw C structs via LuaJIT FFI inside the terminal process
  (tight ABI coupling and crash/security blast radius).
- Relying on XWayland on a native Wayland desktop.

## Where to look

`https://github.com/sudo-tee/hollow`; Zig/LuaJIT/`libghostty-vt`
layering docs.
