# WeTTY

## What it is

A browser-based SSH/login terminal by Cian Butler, in TypeScript
(Node.js + `xterm.js`); `MIT`. Web browser; active (v4.2.1,
2026-10-25).
Repo: `https://github.com/butlerx/wetty`.

Uses WebSockets with Server-Sent Events (SSE) fallback and an
allowed-origin gate. Evidence level: starter note from CSV and known
design (check against source before acting).

## Ideas worth taking

- **SSE fallback when WebSockets are blocked by strict proxies** —
  minor web-networking note (not relevant to `tam-last`).
- **Node.js web-SSH proxy inside `tam-last`** — reject.

## Things to avoid

- Node.js runtime footprint for a simple remote-shell companion.

## Where to look

`https://github.com/butlerx/wetty`.
