# shpool

## What it is

A lightweight persistent shell session daemon by `shell-pool` / Ethan
Pailes, in Rust; `Apache-2.0`. Linux primary; active Dec 2026.
Repo: `https://github.com/shell-pool/shpool`.

"Think tmux, then aim lower": named persistent daemon sessions with NO
panes, tabs, or keybinding hijacking, passing raw output straight to
the native terminal so native scrollback, clipboard, and selection keep
working. Maintains a parallel lightweight VT state buffer only to
rehydrate the visible screen on reattach; supports systemd user socket
activation (`shpool.socket`) plus autodaemonization fallback.
Evidence level: researched from upstream docs and web sources
(2026-12-19); not read from source.

## Ideas worth taking

- **Sidecar VT state buffer strictly for reattach redraw (preserving
  native scrollback & clipboard)** — consider (long-term Tamlinux
  architecture). This is one of the best ideas in the entire CSV:
  when `tam-last` *is* the display, a headless VT module (`P6 1.1.1`)
  paired with a tiny persistence daemon lets sessions survive closing
  or restarting `tam-last` / `tam-pane` without sacrificing `tam-last`'s
  native scrollback, search, selection, or key path.
- **Socket activation with silent autodaemon fallback** — consider
  (same zero-libsystemd principle as `P6 1.1.0`).
- **Baking persistent detached shells directly into `tam-last`** —
  reject (keep persistence decoupled from the GUI window/font server).

## Tamlinux note

Strong candidate for evaluating *alongside* `tmux` (or as the design
blueprint for a future tiny C `tam-keep`/`tam-session` helper built on
`P6 1.1.1`'s headless VT core), especially for workflows where `tmux`
breaks native scrollback and kitty keys.

## Things to avoid

- Hijacking terminal scrollback, selection, and keybindings just to get
  session persistence.
- Hard systemd dependency without a plain autodaemon fallback.

## Where to look

`https://github.com/shell-pool/shpool`; design docs on the restore
buffer and systemd socket activation.
