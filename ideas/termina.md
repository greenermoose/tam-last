# Termina (Lyra)

## What it is

A minimal Warp-style block terminal by `Lyra-Language`, written in the
custom Lyra language (LLVM backend, SDL3 noted in CSV); `MIT`. Linux
AppImages and macOS; very new (announced 2026-12-16).
Repo: `https://github.com/Lyra-Language/termina`.

Focuses strictly on a pinned multiline input editor and per-command
blocks driven by OSC 133 / OSC 7 marks, with transparent fallback to
standard VT mode when shell integration is absent, and **no AI or
account**. Evidence level: researched from upstream docs and web sources
(2026-12-19); not read from source.

## Ideas worth taking

- **Minimal, standards-based OSC 133 + OSC 7 block model with graceful
  VT fallback** — consider (concept only). Keeping command boundaries
  strictly driven by standard OSC 133/7 marks (never fragile regex
  prompt scraping) ensures full-screen TUIs, SSH sessions, and plain
  shells keep working unmodified.
- **No AI, no account, no cloud bloat** — adopt.
- **Pinned multiline editor replacing `readline` + bracketed-paste
  submission** — reject for `tam-last`. Replaces standard shell line
  editing, breaks muscle memory, and fights `tam-clam`/readline/vi-mode
  prompts; `tam-last` exists to preserve direct byte-level key delivery.

## Tamlinux note

Interesting proof that "command blocks without AI or cloud" is a small,
focused feature. Note the custom Lyra compiler/toolchain makes the code
itself unsuitable for Tamlinux reuse.

## Things to avoid

- Intercepting and replacing the shell's own line editor (`readline`,
  `zle`, `tam-clam`) inside the terminal emulator.
- Taking dependencies on brand-new custom languages/toolchains.

## Where to look

`https://github.com/Lyra-Language/termina`; OSC 133/7 integration and
VT fallback design notes.
