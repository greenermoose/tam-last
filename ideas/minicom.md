# minicom

## What it is

The classic menu-driven serial communications program, maintained by
the Debian `minicom-team`, in C; `GPL-2.0-or-later`. Text console
serial; active (2.11.1, 2026-02-28).
Repo: `https://salsa.debian.org/minicom-team/minicom`.

Features Telix-style menus, ANSI/VT102, dialing directory, scripting,
timestamped capture, device lock files, and auto-ZMODEM via helpers.
Evidence level: starter note from CSV and known design (check against
source before acting).

## Ideas worth taking

- **Device lock files & timestamped capture** — standard serial
  hygiene (outside `tam-last`; `tio` covers modern workflows more
  cleanly).
- **Legacy modem/dialing menus in `tam-last`** — reject.

## Things to avoid

- Cluttered `Ctrl-A` modal menus when `tio` offers clean INI profiles
  and Lua scripts.

## Where to look

`https://salsa.debian.org/minicom-team/minicom`; `minicom(1)`.
