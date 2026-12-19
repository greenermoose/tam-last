# WezTerm

## What it is

A GPU- and software-rendered terminal emulator and multiplexer by Wez
Furlong, in Rust; `MIT`. Wayland + X11, cross-platform; nightly active
Dec 2026 (last stable 2024-02-03).
Repo: `https://github.com/wezterm/wezterm`.

Includes embedded Lua configuration/events/plugins, built-in multiplexer
domains (local, SSH, TLS, Unix), named workspaces, and reusable crates
(`wezterm-term`, `termwiz`, `vtparse` — each has its own report).
Evidence level: read selectively from local clone
`~/Code/cf-terminals/wezterm` (commit `e1eae81`, 2026-11-14) plus CSV
metadata.

## Ideas worth taking

- **Shared terminal library with line editor, key decoding, and surface
  deltas** (`termwiz/src/lib.rs`, `lineedit/`, `keymap.rs`, `input.rs`)
  — consider. Matches the split `tamlinux` already builds between
  `libtam` (`tam_key`, `tam_tty`) and applications.
- **Stable logical row IDs across scrollback and resize**
  (`wezterm-term`, `StableRowIndex`) — consider (P6, 1.1.1). Useful for
  keeping selections, search hits, and snapshot diffs anchored while
  output scrolls.
- **Named workspaces / session sets** — reject for `tam-last`; belongs
  in the compositor (`tam-pane`) or a session launcher.
- **Built-in multiplexer domains (local/SSH/TLS/Unix)** — reject for
  `tam-last`. Keeps the terminal small and focused.
- **Embedded Lua configuration and event hooks** — reject for
  `tam-last`. `tam-last` stays on static `tam_ini` for predictable
  startup and zero scripting surface in the terminal process.

## Tamlinux note

WezTerm's Lua-driven workspace/event API is a strong reference for
`tam-pane` or Tamlinux Lua scripting layers — *outside* `tam-last`. Its
`Surface` change-log delta model in `termwiz` is also relevant to any
future `libtam` screen-diff or recording helper.

## Things to avoid

- Doing everything in one binary (GPU engine + multiplexer + SSH/TLS
  client + Lua runtime + font shaper). Large Rust footprint and slower
  release cadence.

## Where to look

`~/Code/cf-terminals/wezterm/termwiz/src/lib.rs`, `input.rs`,
`lineedit/`; `term/src/terminal.rs`, `screen.rs`; `vtparse/src/lib.rs`.
