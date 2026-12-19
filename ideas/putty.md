# PuTTY (Linux)

## What it is

Simon Tatham's classic SSH/Telnet/serial client and `pterm` GTK GUI,
in C; `MIT`. Linux GTK GUI; active (0.85, 2026-08-16).
Repo: `https://git.tartarus.org/?p=simon/putty.git`.

Evidence level: starter note from CSV and known design.

## Ideas worth taking

- **Saved per-session configuration presets** — reject for `tam-last`
  (use `~/.ssh/config` and `tio` profiles). `PuTTY` remains well-
  engineered C, though `ssh` + `tio` + `tam-last` already cover Linux.

## Things to avoid

- Duplicating a GUI SSH/serial/Telnet session manager inside `tam-last`.

## Where to look

`https://git.tartarus.org/?p=simon/putty.git`.
