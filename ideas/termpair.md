# TermPair

## What it is

E2E-encrypted browser terminal sharing by Chad Smith, rewritten from
Python to a single Rust binary (+ embedded TypeScript/xterm.js web
assets) in v1.1/v1.2; `MIT`. Web browser (Linux/macOS/Windows host);
active (v1.2.0, Mar 2026).
Repo: `https://github.com/cs01/termpair`.

Uses AES-GCM authenticated encryption with the key stored only in the
URL fragment (`#key`), so the self-hostable relay server remains blind
to terminal plaintext. Evidence level: researched from upstream docs
and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Single-binary self-hostable blind relay with AES-GCM + `#key`
  fragment** — consider as a browser-friendly alternative to `upterm`
  for Tamlinux tester support (no Python runtime, no cloud account).
- **Browser sharing inside `tam-last`** — reject.

## Tamlinux note

Between `upterm` (stock `ssh` client, key-auth) and `termpair`
(browser viewer, E2E blind relay), both are far better companion
candidates for Tamlinux support than `sshx` (no self-host) or `tmate`
(stale/public servers shut down).

## Things to avoid

- Rolling custom crypto protocols (compare `sshwifty.md`); AES-GCM
  with unique nonces and out-of-band fragment keys is the sane bar.
- Putting web/crypto stacks inside `tam-last`.

## Where to look

`https://github.com/cs01/termpair`; Rust rewrite architecture and E2E
encryption protocol description.
