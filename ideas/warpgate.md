# Warpgate

## What it is

A smart bastion/PAM proxy for SSH, HTTPS, Kubernetes, databases, RDP,
and VNC by `warp-tech`, in Rust and TypeScript; `Apache-2.0`. Web +
native clients; active (v0.32.0, 2026-12-08).
Repo: `https://github.com/warp-tech/warpgate`.

Evidence level: starter note from CSV and known design.

## Ideas worth taking

- **Session recording/audit trail concept** — reject for `tam-last`
  (far outside terminal scope; relevant only to enterprise bastion
  deployments).

## Things to avoid

- Treating multi-protocol PAM bastions as terminal emulator design
  references.

## Where to look

`https://github.com/warp-tech/warpgate`.
