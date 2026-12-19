# termwiz

## What it is

A Rust terminal utility crate inside WezTerm by Wez Furlong; `MIT`.
Platform-independent library; active (`0.23.3`, Oct 2026).
Repo: `https://github.com/wezterm/wezterm` (`termwiz/`).

Provides a semantic escape parser (decode and re-encode), a `Surface` /
`Cell` model with a `Change` delta log, input decoding, `lineedit`, and
capability probing (`Capabilities`). Evidence level: read from local
clone `~/Code/cf-terminals/wezterm` (commit `e1eae81`, 2026-11-14;
`termwiz/src/lib.rs`).

## Ideas worth taking

- **Round-trip semantic escape decode/re-encode + `Surface` `Change`
  delta log** — consider (P6, 1.1.1). Clean pattern for synchronizing
  a screen snapshot or testing encoder/decoder pairs (like `tam-last`
  and `libtam`'s `tam_key` round-trip tests).
- **Shared line editor and key decoder library** (`lineedit/`,
  `keymap.rs`, `input.rs`) — mirrors `libtam`'s role in Tamlinux.
- **Direct Rust crate dependency** — reject for `tam-last`.

## Things to avoid

- Conflating a full terminal emulator with an app-side TUI toolkit
  (`termwiz` keeps them cleanly layered).

## Where to look

`~/Code/cf-terminals/wezterm/termwiz/src/lib.rs`, `input.rs`,
`keymap.rs`, `lineedit/`, `render/`.
