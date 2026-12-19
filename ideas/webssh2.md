# WebSSH2

## What it is

A browser SSH/Telnet proxy by `billchurch`, in TypeScript
(Node/Express/Socket.IO + `xterm.js`); `MIT`. Web browser; active Dec
2026.
Repo: `https://github.com/billchurch/webssh2`.

Includes host-key TOFU checks and subnet allowlists. Evidence level:
starter note from CSV and known design (check against source before
acting).

## Ideas worth taking

- **Host-key TOFU and subnet allowlists** — good baseline web-SSH
  security practice (outside `tam-last`).
- **Node/Express/Socket.IO proxy** — reject for `tam-last` and heavy
  for Tamlinux compared to stock `ssh` or `upterm`.

## Things to avoid

- Handling raw SSH passwords in a web proxy when key auth exists.

## Where to look

`https://github.com/billchurch/webssh2`.
