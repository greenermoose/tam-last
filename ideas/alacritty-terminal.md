# alacritty_terminal

## What it is

The headless Rust terminal-core crate extracted inside the Alacritty
repository; `Apache-2.0`. Platform-independent library; active (`0.26.0`,
2026-04-06).
Repo: `https://github.com/alacritty/alacritty` (`alacritty_terminal/`).

Provides the grid/ring storage, scrollback, damage tracking, Vi mode,
search, selection, PTY, and event-loop modules with zero GUI renderer.
Evidence level: read selectively from local clone
`~/Code/cf-terminals/alacritty` (commit `aa5d942`, 2026-11-06).

## Ideas worth taking

- **Clean headless core API (`grid`, `selection`, `vi_mode`,
  `term/search.rs`, `sync.rs`)** — adopt as structural inspiration for
  `P6 1.1.1`. Reused successfully by both `cosmic-term` and `tty7`.
- **Separate `sync.rs` helper for DEC 2026 synchronized output** —
  mirrors `tam-last`'s `0.2.1` implementation cleanly.
- **Depending on the Rust crate directly from `tam-last`** — reject
  (`tam-last` is pure C17 + `libc` + `libtam`).

## Things to avoid

- Coupling the grid/VT core to a windowing or GPU crate.

## Where to look

`~/Code/cf-terminals/alacritty/alacritty_terminal/src/lib.rs`,
`grid/`, `selection.rs`, `vi_mode.rs`, `term/mod.rs`, `sync.rs`.
