# Neovim :terminal

## What it is

Neovim's built-in editor terminal emulator, in C, Lua, and Vim script;
`Apache-2.0` (with Vim license for inherited code). Cross-platform;
active Dec 2026.
Repo: `https://github.com/neovim/neovim`.

Exposes a terminal as an ordinary editable buffer with modal
navigation, search, and yank, scripted via Lua/RPC. Historically used a
forked `libvterm`; actively transitioning to `libghostty-vt` (major PRs
`#39773`/`#43184` in 2026, adding a Zig build requirement). Evidence
level: researched from upstream docs and web sources (2026-12-19); not
read from source.

## Ideas worth taking

- **Terminal scrollback behaving like a searchable, yankable buffer** —
  consider (via `dvtm.md`'s pipe-to-editor idea or `alacritty.md`'s
  optional vi mode, not by turning `tam-last` into a text editor).
- **Cautionary migration lesson (`libvterm` -> `libghostty-vt`)** —
  adopt as architectural wisdom: outsourcing a VT core creates painful
  callback/behavior mismatches and new toolchain dependencies (Zig)
  when you eventually outgrow it.
- **Lua/RPC scripting inside the terminal host** — reject for
  `tam-last`; fits `tam` / `tam-pane` instead.

## Tamlinux note

Good validation for keeping `tam-last`'s `src/vt.c` in-tree in plain
C17, while building `tam-last`'s `0.3.1` scrollback save and `P6 1.1.1`
snapshot API so Tamlinux editors/viewers (`tam-view`, `tam`) can open
or embed terminal output cleanly.

## Things to avoid

- Turning a terminal emulator into a full modal editor.
- Taking on hidden fork-maintenance debt or heavy cross-language build
  requirements for core VT parsing.

## Where to look

`https://github.com/neovim/neovim`; `src/nvim/terminal.c` and the
`libghostty-vt` migration PR discussion (`#39773` / `#43184`).
