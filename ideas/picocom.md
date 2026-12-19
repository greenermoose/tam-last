# picocom

## What it is

A minimal dumb serial terminal by Nick Patavalis and Wolfram Sang, in
C; `GPL-2.0-or-later`. Text console serial; maintained slowly (latest
2024-07).
Repo: `https://gitlab.com/wsakernel/picocom`.

Has zero emulation of its own (inherits the host terminal's VT),
`Ctrl-A` commands, external file-send hooks, and a reusable
terminal-management helper. Evidence level: starter note from CSV and
known design (check against source before acting).

## Ideas worth taking

- **Inheriting the host terminal's VT instead of re-implementing one**
  — adopt as Unix-philosophy alignment: serial tools talk raw bytes,
  `tam-last` renders VT.
- **External file-transfer helpers (`--send-cmd`)** — clean boundary
  (keeps ZMODEM out of both serial tool and terminal emulator).

## Things to avoid

- Re-implementing ANSI/VT emulation inside serial utilities.

## Where to look

`https://gitlab.com/wsakernel/picocom`.
