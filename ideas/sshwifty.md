# Sshwifty

## What it is

A self-hosted Web SSH/Telnet proxy by `nirui`, in Go and JavaScript;
`AGPL-3.0`. Web browser (single Go binary); maintenance mode reported
Dec 2026.
Repo: `https://github.com/nirui/sshwifty`.

Evidence level: starter note from CSV and known design.

## Ideas worth taking

- **Single-binary self-hosting** — reject for `tam-last` and Tamlinux
  (already achieved more cleanly by `termpair` and `upterm`).

## Things to avoid

- Custom encrypted wire protocols instead of standard TLS/SSH/AES-GCM.
- AGPL-3.0 web proxies in maintenance mode.

## Where to look

`https://github.com/nirui/sshwifty`.
