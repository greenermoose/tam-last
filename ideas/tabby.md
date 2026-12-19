# Tabby

## What it is

An Electron-based terminal, SSH, Telnet, and serial client by Eugeny,
in TypeScript; `MIT`. Cross-platform Electron; active Dec 2026.
Repo: `https://github.com/Eugeny/tabby`.

Offers connection manager, plugins, splits, profiles, themes, Zmodem,
and a web version. Evidence level: starter note from CSV and known
design (check against source before acting).

## Ideas worth taking

- **Saved connection/profile sets** — reject for `tam-last` (handled
  better via `~/.ssh/config` and `tam-dock` Quick Launch).

## Things to avoid

- Electron memory/startup weight and bundling SSH/Telnet/serial/web
  clients inside one terminal emulator.

## Where to look

`https://github.com/Eugeny/tabby`.
