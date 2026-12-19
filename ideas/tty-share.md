# tty-share

## What it is

A static Go terminal-sharing binary by `elisescu`; `MIT`. Browser and
terminal viewer; slow-moving (v2.4.1, Jan 2025; no E2E encryption yet).
Repo: `https://github.com/elisescu/tty-share`.

Shares a session over a secret URL via LAN or public relay, with
read-only mode and TCP forwarding. Evidence level: starter note from
CSV and known design (check against source before acting).

## Ideas worth taking

- **Single static binary + secret URL + read-only toggle** — reject.
  Good UX model, superseded in security by `termpair` (E2E AES-GCM) and
  `upterm` (stock SSH + key auth).

## Things to avoid

- Routing plaintext terminal sessions through a public relay without
  E2E encryption.

## Where to look

`https://github.com/elisescu/tty-share`.
