# GNU Screen

## What it is

The original Unix terminal multiplexer, maintained by Amadeusz Sławiński,
Alexander Naumov, and the GNU Project, in C; `GPL-3.0-or-later`.
Cross-platform Unix-like console/terminal; active (5.0.3, 2026-11-25).
Repo: `https://git.savannah.gnu.org/git/screen.git`.

Provides detach/reattach, virtual consoles, split screen, multiuser
sharing, and direct serial-line attachment heritage. Evidence level:
starter note from CSV and known design (check against source before
acting).

## Ideas worth taking

- **Serial/console attachment compatibility & detach/reattach heritage**
  — keep `tam-last`'s terminfo and legacy VT sequences clean when
  running GNU `screen` inside it.
- **Embedding multiplexer/serial features in `tam-last`** — reject
  (`tmux` and `tio` cover these better outside `tam-last`).

## Tamlinux note

Useful legacy/rescue reference on machines where `screen` is already
installed or used for quick serial attach, though `tmux` + `tio` are
preferred on Tamlinux.

## Things to avoid

- Copying GNU Screen's decades-old VT/configuration complexity.

## Where to look

`https://git.savannah.gnu.org/git/screen.git`; `screen(1)`.
