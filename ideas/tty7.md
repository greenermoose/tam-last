# tty7

## What it is

A daemon-backed, agent-aware terminal workbench by `l0ng-ai`, in Rust
(Zed's `gpui` + forked `alacritty_terminal` + `russh`); `Apache-2.0`.
Linux AppImage (X11/Wayland libs), cross-platform GPU; new in 2026
(commits through Dec 2026).
Repo: `https://github.com/l0ng-ai/tty7`.

A background daemon owns PTYs and panes surviving window close/restart;
lightweight hooks detect ~26 coding-agent CLIs to show live status dots
(*working* / *needs input* / *done*) and git diff context; a CLI
(`tty7 split`, `send`, `capture`, `wait`) lets scripts or agents drive
other panes by stable ID (`%42`, `@7`). Evidence level: researched from
upstream docs and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Compact pane status indicator (*working* / *needs input* / *done*)**
  — consider (concept only, via standard OSC `9;4` / `7501` / title
  hooks rather than agent-specific hooks inside `tam-last`). Fred runs
  multiple agent CLIs daily; knowing which window needs attention
  without switching workspaces is genuinely valuable.
- **Daemon-owned PTYs surviving UI quit/crash** — reject inside
  `tam-last` itself (see `shpool.md` for decoupled persistence).
- **Scriptable CLI verbs (`split`, `send`, `capture`, `wait`) with
  stable pane IDs** — reject for `tam-last`; **consider** for
  `tam-pane` IPC (note: only with explicit user authorization for
  input injection).
- **Embedded `gpui`, `russh`/SFTP, and agent-CLI telemetry hooks** —
  reject for `tam-last`.

## Tamlinux note

`tty7`'s *needs input* / *done* status idea fits nicely into `tam-dock`
or `tam-pane` window borders if driven by standard OSC signals (e.g.
OSC `9;4`, OSC 777/99) rather than brittle per-agent integrations.

## Things to avoid

- Hardcoding integrations for ~26 specific agent CLIs inside the
  terminal emulator.
- Allowing unauthenticated scripts to `send` keystrokes into arbitrary
  privileged terminal panes.

## Where to look

`https://github.com/l0ng-ai/tty7`; daemon architecture, agent status
state machine, and `tty7` CLI control verbs.
