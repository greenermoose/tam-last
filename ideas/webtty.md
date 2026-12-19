# WebTTY

## What it is

A peer-to-peer WebRTC terminal sharing tool by Max McDonnell, in Go
and JavaScript; `MIT`. Web browser and terminal; dormant-ish (last push
2024).
Repo: `https://github.com/maxmcd/webtty`.

Avoids a central relay via WebRTC SDP exchange and offers a one-way
encrypted upload mode. Evidence level: starter note from CSV and known
design (check against source before acting).

## Ideas worth taking

- **Relay-free P2P transport concept** — interesting for privacy, but
  WebRTC/SDP exchange UX and staleness make `upterm`/`termpair` more
  practical today.
- **WebRTC inside `tam-last`** — reject.

## Things to avoid

- Pulling WebRTC stacks into simple local/support terminal tools.

## Where to look

`https://github.com/maxmcd/webtty`.
