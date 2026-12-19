# vt100 (Rust crate)

## What it is

A compact in-memory screen model built on the Rust `vte` parser by
Jesse Luehrs (`doy`); `MIT`. Headless cross-platform library; active
(`0.17.0`, Oct 2026).
Repo: `https://github.com/doy/vt100-rust`.

Exposes `contents_formatted()`, `contents_diff(prev)`, `rows_diff()`,
and `state_diff()` to emit the minimal ANSI escape bytes needed to
transition a screen from one snapshot to another. Evidence level:
researched from upstream docs and web sources (2026-12-19); not read
from source.

## Ideas worth taking

- **Diff-to-escape-bytes (`contents_diff` / `state_diff`)** — consider
  (P6, 1.1.1 / companion tools). Re-emitting only changed cells/modes
  as ANSI bytes is a tiny, super-clean primitive for session reattach
  redraw (like `shpool.md`), screen recording, or headless multiplexing.
- **Direct Rust dependency inside `tam-last`** — reject.

## Tamlinux note

A small C equivalent of `contents_diff()` over `tam-last`'s `P6 1.1.1`
frame snapshot would be a neat building block for a tiny Tamlinux
reattach daemon or terminal recorder.

## Things to avoid

- Full-screen redraw dumps when reattaching or recording when a diff
  stream prevents flicker and shrinks output.

## Where to look

`https://github.com/doy/vt100-rust`; `docs.rs/vt100` (`Screen::contents_diff`,
`state_diff`, `rows_diff`).
