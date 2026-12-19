# Wave Terminal

## What it is

A hybrid block/widget terminal workspace by Mike Sawka / Command Line
Inc., in Go (backend + `wsh` CLI) and TypeScript/React/Electron
(`xterm.js` frontend); `Apache-2.0`. Cross-platform Electron; active
(v0.14.6, 2026-12-04 removed hosted AI provider).
Repo: `https://github.com/wavetermdev/waveterm/`.

Mixes terminal, editor, web preview, and BYOK/local AI blocks with
durable SSH and the `wsh` control-plane CLI. Evidence level: researched
from upstream docs and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Authenticated CLI control plane (`wsh`) injected into managed
  shells** — reject for `tam-last`, **consider** as a pattern for
  `tam-pane` or Tamlinux automation tools (token-gated IPC prevents
  arbitrary scripts from injecting commands into other windows).
- **Durable remote SSH jobs** — reject inside `tam-last`; use `ssh` +
  `tmux`/`shpool`.
- **Electron/React/web/editor/AI blocks** — reject.

## Tamlinux note

Wave's removal of its hosted AI provider in Dec 2026 is a good reminder
to keep local tools free of external hosted dependencies.

## Things to avoid

- Electron RAM/CPU footprint (unsuitable for old hardware) and mixing
  browser, editor, and AI chat inside the terminal emulator.

## Where to look

`https://github.com/wavetermdev/waveterm/`; `wsh` CLI docs and RPC
auth model.
