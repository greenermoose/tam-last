# tmate

## What it is

A `tmux` fork for instant SSH terminal sharing by Nicolas Viennot /
`tmate-io`, in C; `ISC`. Linux/macOS/Unix-like; low activity (2.4.0
line; public servers reported shut down 2025).
Repo: `https://github.com/tmate-io/tmate`.

Adds read-only/read-write share tokens and a self-hostable relay on top
of `tmux`. Evidence level: starter note from CSV and known design
(check against source before acting).

## Ideas worth taking

- **Separate read-only vs. read-write share tokens** — adopt as a
  security requirement for any Tamlinux remote-support tool.
- **Forking a whole multiplexer for sharing** — reject. Maintaining a
  long-lived fork (`tmate` stalled) is far costlier than a focused
  standalone helper like `upterm` or `termpair`.

## Tamlinux note

With public `tmate` servers shut down and the fork lagging `tmux` 3.8,
prefer `upterm` (stock `ssh`) or `termpair` (E2E browser) for tester
support.

## Things to avoid

- Depending on stale forks or defunct hosted relays.

## Where to look

`https://github.com/tmate-io/tmate`.
