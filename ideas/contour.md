# Contour

## What it is

A modern C++ terminal emulator by Christian Parpart; `Apache-2.0`.
Wayland + X11 via Qt, cross-platform; active Dec 2026.
Repo: `https://github.com/contour-terminal/contour`.

Features Vi/hint modes, a persistent session daemon with detach/reattach,
named layouts, OSC 133 command blocks with exit-status gutter/folding,
DEC mode 2034 semantic block queries, OSC 7501 status signals, a Control
API, MCP server (`contour mcp`), and tmux control-mode gateway.
Evidence level: researched from upstream docs and web sources
(2026-12-19); not read from source.

## Ideas worth taking

- **OSC 133 semantic prompt & command block markers** (`A`/`B`/`C`/`D`
  with exit code) — consider (post-1.0). Tiny addition to `src/osc.c`
  enabling jump-to-previous/next prompt, exit-status gutter dots, and
  long-running command completion alerts without changing shell behavior
  when unused.
- **OSC 7501 program status signals** — consider. Worth comparing with
  OSC `9;4` progress (already in `0.3.1`) for surfacing running/waiting/
  error states in the header bar.
- **DEC mode 2034 / structured block query** — reject for `tam-last`
  core (JSON query over scrollback adds complexity and attack surface),
  revisit only if a `tam` agent workflow needs structured output without
  screen scraping.
- **Control API / CLI verbs (`ls`, `new`, `split`, `send`, capture) &
  MCP server** — reject for `tam-last`; belongs in `tam-pane` or a
  separate session daemon.
- **Persistent daemon owning tabs/panes/PTYs** — reject for `tam-last`
  (`tam-last --server` shares font cache, not persistent detached
  sessions); see `shpool.md` and `dtach.md` for lighter persistence.
- **Vi/hint selection mode** — consider alongside `alacritty.md`.

## Tamlinux note

Contour's separation between persistent daemon, OSC 133 block markers,
and CLI control plane is a useful architectural blueprint for
`tam-pane` + optional agent orchestration — keep `tam-last` itself as a
thin, stateless-per-window display.

## Things to avoid

- Heavy Qt + OpenGL floor, WASM extensions, and MCP/control-plane
  server logic baked directly into the terminal emulator binary.
- ReGIS/Sixel/Kitty graphics unless Fred explicitly asks for inline
  images.

## Where to look

`https://github.com/contour-terminal/contour`; Contour docs on OSC 133,
DEC Mode 2034, OSC 7501, and daemon/session persistence.
