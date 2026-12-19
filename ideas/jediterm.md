# JediTerm

## What it is

JetBrains' pure-Java Swing terminal emulator for IDEs; `LGPL-3.0`
(dual-license reports differ). JVM cross-platform; **legacy/superseded**
by `libghostty-vt` in JetBrains 2026.3.
Repo: `https://github.com/JetBrains/jediterm`.

Evidence level: starter note from CSV and known design.

## Ideas worth taking

- **Cautionary lesson only** — reject. Maintaining a separate
  pure-Java VT emulator lagged behind modern protocols (kitty keys,
  agent TUIs, OSC extensions) until JetBrains replaced it with
  `libghostty-vt` (`jetbrains-terminal.md`).

## Things to avoid

- Treating terminal emulation as a throwaway side module in a heavy VM.

## Where to look

`https://github.com/JetBrains/jediterm`.
