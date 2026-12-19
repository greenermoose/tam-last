# tio

## What it is

A modern serial device terminal for embedded/hardware work by Martin
Lund, in C with embedded Lua; `GPL-2.0-or-later`. Text console serial;
active (3.9, 2025-04-13; 2026 commits).
Repo: `https://github.com/tio/tio`.

Defaults to `115200 8n1`, auto-reconnects, selects first-new/latest
device, targets hardware stably via `/dev/serial/by-id/` or 4-char
base62 USB Topology IDs (TID), supports INI profiles, hex/timestamp
logging, socket/pipe redirection, and embedded Lua `expect`/`write`
automation. Evidence level: researched from upstream docs and web
sources (2026-12-19); not read from source.

## Ideas worth taking

- **Embedded Lua `expect`/`write` automation + INI profiles** —
  reject inside `tam-last` (serial I/O is a separate CLI tool),
  **consider** `tio` itself as Tamlinux's go-to serial companion.
- **Stable hardware identity via `/dev/serial/by-id/` and Topology ID
  (TID)** — consider (pattern for any Tamlinux hardware/refurbishing
  runbooks so USB re-enumeration doesn't break scripts).
- **Hex/timestamp session logging and auto-reconnect** — reject for
  `tam-last`; belongs in serial tools.

## Tamlinux note

`tio` is the clear best-in-class serial tool for Tamlinux hardware
bring-up and refurbished laptops (`bosgame`, `slowhp`, `toughbook`) —
and it already uses Lua for automation, matching Tamlinux's Lua 5.5
culture.

## Things to avoid

- Mixing serial modem/port management into `tam-last`.

## Where to look

`https://github.com/tio/tio`; `tio(1)`, Lua scripting API (`expect`,
`write`, `msleep`, `set`), and Topology ID docs.
