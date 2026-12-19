# LXTerminal

## What it is

LXDE's lightweight GTK3/VTE terminal emulator, in C; `GPL-2.0-or-later`.
Wayland + X11; slow-moving (0.4.1 packaged 2025).
Repo: `https://github.com/lxde/lxterminal`.

Shares a single OS process across all open terminal windows and tabs
via a Unix domain socket to cut memory usage on low-end machines; offers
`--no-remote` to opt into an isolated process. Evidence level:
researched from upstream docs and web sources (2026-12-19); not read
from source.

## Ideas worth taking

- **Single shared process over a Unix socket for memory savings** —
  adopt (already implemented in `tam-last` P3, 0.2.3 via server mode
  and `src/ipc.c`).
- **Explicit opt-out flag (`--no-remote`) for process isolation** —
  consider. Ensuring `tam-last` can always run standalone outside
  `--server` keeps debugging, environment isolation, and crash
  containment trivial.

## Tamlinux note

LXTerminal also highlights the classic trade-off of single-process
terminals: one crash or OOM kills every window. That exact trade-off
motivates `tam-last`'s `P6 1.1.0` optional per-window OOM/cgroup scope.

## Things to avoid

- Mandatory single-process mode with no standalone fallback.
- GTK3/VTE dependencies.

## Where to look

`https://github.com/lxde/lxterminal`; socket IPC and `--no-remote`
handling.
