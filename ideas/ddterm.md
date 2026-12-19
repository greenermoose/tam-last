# ddterm

## What it is

A drop-down terminal implemented as a GNOME Shell extension by
Aleksandr Mezin (`amezin`), in JavaScript (GJS) plus a GTK/VTE helper
process (`com.github.amezin.ddterm`); `GPL-3.0-or-later` plus
components. Wayland-native on GNOME Shell only; active Dec 2026.
Repo: `https://github.com/ddterm/gnome-shell-extension-ddterm`.

Splits control (extension inside Mutter for hotkeys, monitor detection,
geometry, animations) from terminal rendering (standalone helper app
communicating via D-Bus). Evidence level: researched from upstream docs
and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Compositor controls geometry/hotkey; terminal stays a plain
  undecorated window** — adopt as architectural confirmation for
  `tam-pane` + `tam-last`. Running the terminal *outside* the
  compositor process also guarantees a terminal bug cannot crash the
  desktop shell.
- **Drag-resize edge for drop-down/scratchpad windows** — consider for
  `tam-pane`, not `tam-last`.

## Tamlinux note

`ddterm` proves the exact split Tamlinux already chose: `tam-pane` owns
scratchpad placement, monitor detection, and toggle shortcuts;
`tam-last` stays a separate, crash-isolated Wayland client process.

## Things to avoid

- Coupling terminal UI to a single compositor's JavaScript extension
  API (GNOME Shell / Mutter) or D-Bus.

## Where to look

`https://github.com/ddterm/gnome-shell-extension-ddterm`; helper/extension
process split architecture.
