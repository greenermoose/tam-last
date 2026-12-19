# vtparse

## What it is

A minimal `no_std`-capable DEC ANSI parser state machine with UTF-8 by
Wez Furlong (inside WezTerm); `MIT`. Platform-independent library;
active (`0.7.0`, Apr 2025).
Repo: `https://github.com/wezterm/wezterm` (`vtparse/`).

Strictly categorizes bytes into VT actions for a `VTActor` callback
without assigning semantic meaning. Evidence level: read from local
clone `~/Code/cf-terminals/wezterm` (commit `e1eae81`, 2026-11-14;
`vtparse/src/lib.rs`).

## Ideas worth taking

- **Pure syntactic parser decoupled from semantic handling** — adopt
  (matches `tam-last`'s `src/vt.c` calling into `src/term.c` and
  `src/osc.c`).
- **`no_std` / zero-allocation state transitions** — adopt as a
  sizing/simplicity benchmark for `src/vt.c`.

## Things to avoid

- Mixing screen mutation, clipboard policy, or Wayland calls into the
  byte parser state machine.

## Where to look

`~/Code/cf-terminals/wezterm/vtparse/src/lib.rs`, `enums.rs`,
`transitions.rs`.
