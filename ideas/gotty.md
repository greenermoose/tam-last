# GoTTY

## What it is

A Go CLI-to-web terminal sharing tool originally by Iwasaki Yudai,
maintained fork by Søren L. Hansen; `MIT`. Web browser (`xterm.js` +
JavaScript); active fork Dec 2026.
Repo: `https://github.com/sorenisanerd/gotty`.

Gives each client a PTY (or shared), supports themes, Sixel, ZMODEM,
and origin checks. Evidence level: starter note from CSV and known
design (check against source before acting).

## Ideas worth taking

- **Origin checking and explicit security defaults on WebSocket
  terminals** — adopt as a checklist item for any future browser
  sharing helper.
- **Go runtime / web terminal inside `tam-last`** — reject (`ttyd` is
  smaller and C-based if a browser daemon is ever needed).

## Things to avoid

- Per-client unrestricted shell spawning without auth/origin checks.

## Where to look

`https://github.com/sorenisanerd/gotty`.
