# dtach

## What it is

A tiny detach/reattach utility by Ned T. Crigler, in C;
`GPL-2.0-or-later`. Unix-like terminal/console; dormant (0.9 lineage).
Repo: `https://github.com/crigler/dtach`.

Acts as a pure raw byte-stream passthrough proxy over a Unix domain
socket with zero terminal emulation, zero screen buffer, multiple
attachers, and a single detach key (`Ctrl+\`). Evidence level:
researched from upstream docs and web sources (2026-12-19); not read
from source.

## Ideas worth taking

- **Raw PTY-to-Unix-socket persistence with zero emulation overhead**
  — reject inside `tam-last` (persistence is separable), **consider**
  as the minimal Unix primitive for Tamlinux when full `tmux` is
  overkill on constrained machines.
- **Explicit single-concern modularity** — adopt as design alignment:
  just as `dtach` avoids bundling tiling or VT emulation, `tam-last`
  avoids bundling session persistence or tiling.

## Tamlinux note

If Tamlinux wants lightweight crash-proof sessions for builds or serial
consoles without `tmux`'s complexity or `shpool`'s Rust footprint, a
`dtach`-like tiny C helper (or `abduco`) is the smallest option. Note
that without a redraw/state buffer, non-fullscreen shells rely on the
user pressing Enter/Ctrl+L after reattach.

## Things to avoid

- Assuming raw passthrough restores scrollback or shell screen state
  automatically (unlike `shpool` or `tmux`).
- Relying on dormant unmaintained code without auditing it first.

## Where to look

`https://github.com/crigler/dtach`; `dtach.1`, `master.c`, and
`attach.c`.
