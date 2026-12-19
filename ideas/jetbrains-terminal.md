# JetBrains IDE terminal

## What it is

JetBrains' proprietary IDE terminal (Java/Kotlin UI over
`libghostty-vt` core, shipped default in 2026.3 replacing `JediTerm`);
no public IDE source (`libghostty-vt` is `MIT`). Cross-platform; active
Dec 2026.

Evidence level: starter note from CSV and known design.

## Ideas worth taking

- **Real-world proof that separating rendering/UI from a VT core works
  at scale** — adopt as validation for `P6 1.1.1`.
- **Feature-flag rollback (`JediTerm` fallback) during a core swap** —
  smart release-engineering discipline (relevant to Tamlinux's keeping
  `foot` as fallback during `tam-last` dogfooding).
- **Modern Kitty/OSC protocol support specifically for AI-agent TUIs**
  — adopt (already prioritized in `tam-last` `P2`–`P4`).

## Things to avoid

- Hand-rolling a slow, incomplete emulator inside a heavy JVM runtime
  (see `jediterm.md`).

## Where to look

JetBrains 2026.3 terminal release notes and `libghostty-vt.md`.
