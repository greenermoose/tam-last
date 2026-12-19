# Extraterm

## What it is

A terminal emulator by Simon Edwards in TypeScript (moved from Electron
to Qt 6 + NodeGui in v0.60); `MIT`. Cross-platform Qt; maintained
(v0.82.0, 2026-05-10).
Repo: `https://github.com/sedwards2009/extraterm`.

Structures command/output pairs into collapsible "frames", offers a
scrollback minimap, regex colorizer, command palette, nested splits, and
built-in SSH. Evidence level: researched from upstream docs and web
sources (2026-12-19); not read from source.

## Ideas worth taking

- **Framed command output with exit status and collapse/pop-out** —
  consider (concept only). Full GUI frames don't fit `tam-last`'s grid,
  but tagging OSC 133 prompt ranges lets `tam-last` save or copy the
  *last command's output* as cleanly as `Ctrl+Shift+S` saves scrollback.
- **Feeding previous command output into a new command (`from`)** —
  reject for `tam-last` (belongs in the shell / `tam` tooling, e.g. a
  helper that reads saved or IPC-exported last-command output).
- **Scrollback minimap** — reject for `tam-last`. Unnecessary visual
  chrome and continuous redraw cost on small screens; `0.3.2`'s subtle
  scrollback offset indicator in the header bar stays lighter.
- **Regex output colorizer** — reject for `tam-last`. Adding regex
  scanning on the hot render/parse path risks ReDoS and CPU spikes on
  hostile output (`arch/principles.md`).
- **Command palette** — consider (low priority, keyboard-driven list of
  built-in actions like save scrollback, search, URL mode, reload).

## Tamlinux note

Extraterm's `from` idea (reusing the previous command's output as input
without re-running it) could be implemented cleanly as a tiny shell/tam
convention on top of OSC 133 + a bounded capture command — no Qt or
NodeGui required.

## Things to avoid

- Node.js + NodeGui (Qode) + Qt 6 stack: much lighter than Electron,
  still far heavier than `tam-last`'s libc + `libtam` target.
- Nested splits and built-in SSH client inside the terminal emulator.

## Where to look

`https://github.com/sedwards2009/extraterm`; Extraterm docs on Frames,
`from` command, and the Scroll Map.
