# Lig

## What it is

A Linux-first, open-source terminal autocomplete companion (Fig
replacement) by Keven Gonçalves, in Rust and Python; `MIT`. Runs inside
any existing terminal (bash, zsh, fish, etc.); new in 2026 (v1.4.10
reported Dec 2026).
Repo: `https://github.com/KevenGoncalves/lig`.

Renders an IDE-style dropdown popup of subcommands, flags, and
arguments directly as terminal text for ~740 commands, claiming no
account, background service, or telemetry. Evidence level: researched
from upstream docs and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Terminal-text completion popup (works in *any* terminal, zero GUI
  overlay)** — reject inside `tam-last` (belongs in shells/CLI tools,
  not the terminal emulator), **consider** evaluating as an optional
  external companion for users who want Fig-style completions.
- **No account / no background service / no telemetry** — adopt.

## Tamlinux note

Because `lig` renders using plain terminal escapes inside an existing
PTY, it naturally exercises `tam-last`'s cursor addressing, DEC 2026
synchronized output, and key handling — a good compatibility test, and
a zero-coupling option compared to baking completion specs into
`tam-last`. Check whether the Python component is build-time-only
before packaging in Tamlinux (no Python in Tamlinux repos).

## Things to avoid

- Embedding command completion databases or shell-argument parsing
  inside the terminal emulator.

## Where to look

`https://github.com/KevenGoncalves/lig`; README, shell hooks, and
completion-spec format.
