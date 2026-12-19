# termit

## What it is

A lightweight tabbed terminal emulator by nonstop, in C with embedded
Lua; `GPL-3.0-or-later`. GTK3/VTE, Wayland + X11; active Dec 2026
(3.2 with Lua 5.4).
Repo: `https://github.com/nonstop/termit`.

All configuration, keybindings, menus, bookmarks, and sessions live in
an embedded Lua script (`~/.config/termit/rc.lua`). Evidence level:
researched from upstream docs and web sources (2026-12-19); not read
from source.

## Ideas worth taking

- **Clean minimal scripting API (`bindKey`, `addMenu`, `feed`,
  `copy`/`paste`, `currentTab`)** — reject for `tam-last` (stays on
  static `tam_ini` without an embedded Lua VM), **consider** as a
  precedent for Tamlinux Lua tooling elsewhere.
- **Explicit `wordCharExceptions` configuration** — consider (low
  effort). Letting users tune double-click word selection characters in
  `tam-last.ini` is tiny and handy.
- **Tabs and custom GTK menus** — reject. `tam-pane` owns window
  management and menus.

## Tamlinux note

`termit` is the closest small C+Lua terminal precedent to Tamlinux's
Lua 5.5 ecosystem. Its concise callback surface (`rc.lua`) is a good
model for scripting `tam-pane` or launcher wrappers *around* `tam-last`
rather than embedding Lua inside `tam-last` itself.

## Things to avoid

- Embedding a scripting VM inside the terminal emulator when static
  `tam_ini` covers terminal settings cleanly.
- GTK3/VTE runtime dependency.

## Where to look

`https://github.com/nonstop/termit`; `doc/rc.lua.example` and man page
API listing.
