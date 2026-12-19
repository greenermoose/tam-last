# tmux

## What it is

The canonical client-server terminal multiplexer by Nicholas Marriott,
in C; `ISC`. Cross-platform Unix-like; active (3.8, Oct 2026).
Repo: `https://github.com/tmux/tmux`.

Provides detached persistent sessions, windows, panes, floating panes
(3.8), scriptable commands, and control mode (`-CC`) — a structured
text protocol (`%output`, `%begin`/`%end`, JSON layouts in 3.8) for
native GUI frontends. Evidence level: researched from upstream docs and
web sources (2026-12-19); not read from source.

## Ideas worth taking

- **First-class compatibility with `tmux` running inside `tam-last`** —
  adopt. Keep `tam-last`'s terminfo, truecolor, undercurl, DEC 2026
  sync output, OSC 8, OSC 52, and kitty keyboard protocol clean under
  `tmux` 3.8's automatic feature detection.
- **Control mode (`-CC`) protocol design** (`DCS 1000p`, async `%`
  notifications, sync `%begin`/`%end` replies, JSON layouts) — reject
  inside `tam-last` (keeps terminal free of multiplexing), **consider**
  only if `tam-pane` or a Tamlinux session manager ever wants to map
  persistent `tmux` sessions onto native windows.
- **Building a multiplexer inside `tam-last`** — reject.

## Tamlinux note

`tmux` is the standard supported persistence/multiplexing companion on
Tamlinux. Its `-CC` JSON layout format in 3.8 is a clean, well-tested
IPC contract if `tam-pane` ever integrates persistent remote sessions.

## Things to avoid

- Duplicating `tmux`'s window/pane/session server inside `tam-last`.
- Hijacking `tmux`'s prefix keys inside `tam-last`'s default keymap.

## Where to look

`https://github.com/tmux/tmux`; tmux wiki on Control Mode (`-CC`) and
3.8 JSON layout changes.
