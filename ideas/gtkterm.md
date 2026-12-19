# GtkTerm

## What it is

A GTK3/VTE graphical serial terminal by Julien Schmitt and Willem van
den Akker, in C; `GPL-3.0-or-later`. GUI serial; active (1.4, Sep
2026).
Repo: `https://github.com/wvdakker/gtkterm`.

Offers DTR/RTS/break controls, hex history, RS-485, device probing, and
`SIGUSR1`/`SIGUSR2` open/close hooks for flashing scripts. Evidence
level: starter note from CSV and known design (check against source
before acting).

## Ideas worth taking

- **Signal-driven port release/reacquire (`SIGUSR1`/`SIGUSR2`)** —
  clever pattern for hardware flashing scripts (keeps the serial
  monitor open while temporarily yielding the tty to a flasher). Out of
  scope for `tam-last`.
- **GTK3/VTE serial GUI** — reject.

## Things to avoid

- Embedding serial hardware controls inside a general-purpose terminal
  emulator.

## Where to look

`https://github.com/wvdakker/gtkterm`.
