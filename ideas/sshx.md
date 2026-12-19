# sshx

## What it is

A collaborative web-based terminal sharing tool by Eric Zhang, in Rust
and TypeScript; `MIT`. Web browser (Linux/macOS host); live service
(v0.4.1, Feb 2025; self-hosting unsupported/discouraged upstream).
Repo: `https://github.com/ekzhang/sshx`.

Provides a shareable E2E-encrypted link (Argon2 + AES-GCM, key in URL
fragment), zero-knowledge relay mesh, infinite zoomable HTML5 canvas
with multiple windows and live cursors, and Mosh-style predictive echo.
Evidence level: researched from upstream docs and web sources
(2026-12-19); not read from source.

## Ideas worth taking

- **Key-in-URL-fragment E2E encryption (`#key`) over a blind relay** —
  consider (for Tamlinux remote tester-support tools, *not* `tam-last`).
- **Predictive local echo** — reject for `tam-last` (local PTY latency
  is negligible; predictive echo adds complexity and visual artifacts).
- **Infinite zoomable canvas, multiplayer cursors, cloud relay
  dependency** — reject for `tam-last` and avoid third-party relays
  for Tamlinux support.

## Tamlinux note

Strong UX inspiration for remote tester debugging, but `sshx`'s lack of
supported self-hosting makes `upterm` or `termpair` much safer fits
for Tamlinux.

## Things to avoid

- Relying on a third-party hosted relay service you don't control for
  privileged or diagnostic terminal sessions.
- Complex canvas/multiplayer UI in a local terminal emulator.

## Where to look

`https://github.com/ekzhang/sshx`; architecture overview on E2EE and
predictive echo.
