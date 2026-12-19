# Upterm

## What it is

Instant terminal sharing over SSH by Owen Ou, in Go; `Apache-2.0`.
Plain `ssh` client (optional WebSocket proxy); active (v0.41.1,
2026-11-05).
Repo: `https://github.com/owenthereal/upterm`.

Starts a local embedded `sshd`, opens an outbound reverse SSH tunnel to
a public or self-hostable relay (`uptermd`), and lets guests attach
with stock `ssh` authenticated via `--authorized-key` / GitHub keys;
supports read-only mode, detached sessions, and permission flags.
Evidence level: researched from upstream docs and web sources
(2026-12-19); not read from source.

## Ideas worth taking

- **Guests join with stock `ssh` + explicit public-key authorization
  (`--authorized-key`)** — adopt as the design standard for Tamlinux
  remote pair-debugging (no custom client or browser JS required).
- **Self-hostable relay behind NAT with granular opt-in flags**
  (`--allow-exec`, `--allow-sftp`, read-only option) — consider for a
  Tamlinux tester-support runbook.
- **Embedding SSH sharing inside `tam-last`** — reject.

## Tamlinux note

For helping testers on `slowhp`, `toughbook`, or remote machines behind
NAT, `upterm` with a self-hosted `uptermd` and explicit SSH keys is
the most pragmatic, auditable, standalone companion tool in the CSV.

## Things to avoid

- Unauthenticated public share URLs or mandatory third-party relays.
- Putting network servers inside `tam-last`.

## Where to look

`https://github.com/owenthereal/upterm`; `uptermd` self-hosting docs
and `--authorized-key` permissions.
