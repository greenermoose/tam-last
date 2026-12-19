# rxvt-unicode

## What it is

`urxvt`, a Unicode-capable fork of `rxvt` by Marc A. Lehmann, in C++
with embedded Perl; `GPL-3.0-only` per current packaging (older sources
differ). X11 only; active Dec 2026 (9.32).
Project page: `https://software.schmorp.de/pkg/rxvt-unicode.html`.

Notable for `urxvtd`/`urxvtc` daemon-client sharing across multiple
windows and displays, embedded Perl extensions, line rewrap on resize,
multi-font fallback, and a privilege-separated helper. Evidence level:
researched from upstream docs and web sources (2026-12-19); not read
from source.

## Ideas worth taking

- **Shared daemon with lightweight client (`urxvtd` / `urxvtc`)** —
  adopt (already implemented in `tam-last` P3, 0.2.3). Sharing font
  caches across windows gives instant startup and lower RAM.
- **Line rewrap on resize (and its cautionary bug history)** — consider.
  `rxvt-unicode` 9.31 had notable prompt/cursor misalignment bugs in
  its rewrap logic — a reminder to keep soft-wrap flags explicit per
  row and fuzz resize/reflow thoroughly if `tam-last` adds reflow.
- **Per-window isolated extension state over shared compiled code** —
  reject for `tam-last` (no embedded interpreter), but worth noting as
  a pattern if a Tamlinux daemon ever embeds Lua scripts.
- **Multi-font fallback list** — adopt (already implemented in
  `tam-last` with `TL_FONT_FALLBACK_MAX = 5`).
- **Embedded Perl interpreter & Xresources configuration** — reject.
  Heavy runtime, security surface, and X11-specific config format.

## Tamlinux note

`urxvtd`'s multi-window crash blast radius mirrors the risk noted in
`tam-last`'s `P6 1.1.0` plan (one runaway or crashing window in a
single daemon can hurt siblings). Keep server mode optional and isolate
child processes.

## Things to avoid

- X11-only architecture and embedding Perl inside the terminal daemon.
- Fragile reflow heuristics without comprehensive property tests.

## Where to look

`https://software.schmorp.de/pkg/rxvt-unicode.html`; `urxvtd(1)`,
`urxvtperl(3)`, and distro `lines-rewrap` bug reports.
