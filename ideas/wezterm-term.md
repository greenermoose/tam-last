# wezterm-term

## What it is

The internal Rust terminal-state crate (`term/`) inside WezTerm by Wez
Furlong; `MIT`. Platform-independent library; active in tree (no
semver `crates.io` releases).
Repo: `https://github.com/wezterm/wezterm` (`term/`).

Offers `advance_bytes()`, Sixel/iTerm2 image tracking, OSC 8
hyperlinks, and stable logical row indices (`StableRowIndex`). Evidence
level: read selectively from local clone
`~/Code/cf-terminals/wezterm` (commit `e1eae81`, 2026-11-14).

## Ideas worth taking

- **Stable logical row IDs (`StableRowIndex`)** — consider (P6, 1.1.1).
  Keeping logical row identities stable across scrollback eviction and
  resize simplifies selection pinning, search highlights, and snapshot
  diffing.
- **Simple `advance_bytes()` feed entry point** — adopt (matches
  `tam-last`'s `src/vt.c` byte-feed design).
- **Direct dependency on `wezterm-term`** — reject (no stable crate
  release, Rust dep, and feature-heavy for `tam-last`).

## Things to avoid

- Using an internal, unversioned monorepo crate as an external API
  dependency.

## Where to look

`~/Code/cf-terminals/wezterm/term/src/terminal.rs`, `screen.rs`,
`color.rs`, `terminalstate/`.
