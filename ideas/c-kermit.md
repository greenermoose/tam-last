# C-Kermit

## What it is

The revived transport-independent communications & scripting tool by
the Open Kermit / Columbia University Kermit Project, in C;
`BSD-3-Clause`. Text console serial/network; active revival (11.0.506,
2026-08-03).
Repo: `https://github.com/OpenKermit/ckermit`.

Covers serial/modem/Telnet/SSH/FTP/HTTP with expect automation, Kermit
file transfer, and charset translation. Evidence level: starter note
from CSV and known design (check against source before acting).

## Ideas worth taking

- **Expect-style automation decoupled from the underlying transport** —
  historical reference only; for new Tamlinux hardware work, `tio` +
  Lua is far smaller and simpler.
- **Bundling legacy network/file-transfer protocols** — reject for
  `tam-last`.

## Things to avoid

- Huge multi-protocol monoliths inside terminal tools.

## Where to look

`https://github.com/OpenKermit/ckermit`.
