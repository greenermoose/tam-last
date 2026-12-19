# abduco

## What it is

A minimal session attach/detach tool by Marc André Tanner, in C; `ISC`.
Unix-like terminal/console; dormant/slow (0.6, 2016).
Repo: `https://github.com/martanne/abduco`.

Provides raw PTY session persistence over Unix sockets plus a session
list, with zero emulation or tiling; designed to pair cleanly with
`dvtm` via `$ABDUCO_CMD`. Evidence level: researched from upstream docs
and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Clean persistence / tiling split (`abduco` + `dvtm`)** — adopt as
  architectural validation. Mirrors Tamlinux's separation between
  `tam-last` (display/VT), `tam-pane` (tiling/workspaces), and optional
  session persistence.
- **Session listing & `$ABDUCO_CMD`-style default command hook** —
  consider (for any lightweight Tamlinux session wrapper).
- **Embedding session persistence directly inside `tam-last`** — reject.

## Tamlinux note

Prefer `ISC`-licensed `abduco` over `GPL-2.0-or-later` `dtach` as a
reference if Tamlinux ever writes its own tiny C session daemon.

## Things to avoid

- Monolithic re-implementation of multiplexing and persistence inside
  one terminal binary.

## Where to look

`https://github.com/martanne/abduco`; `abduco.c` and `abduco.1`.
