# xterm

## What it is

The canonical X11 terminal emulator maintained by Thomas E. Dickey;
`MIT/X Consortium`-like license. In C, X11 only; active Dec 2026
(Patch 414 on 2026-12-06).
Project page: `https://invisible-island.net/xterm/xterm.html`.

"XTerm Control Sequences" (`ctlseqs`) is the de facto specification
every modern terminal follows alongside DEC manuals. Evidence level:
starter note from official documentation and CSV metadata (not read
from C source).

## Ideas worth taking

- **`ctlseqs` as the compatibility oracle** — adopt (P1). Where DEC
  manuals and xterm disagree, `tam-last` follows xterm because `TERM`
  identifies `xterm-256color` semantics.
- **The modifier parameter formula `1 + Shift + 2 Alt + 4 Ctrl + 8 Meta`**
  — adopt (P1, 0.0.1), in `src/keys/encode.c`.
- **Full VT102/VT220–VT520 edge-case test vectors** — consider. Checking
  `tam-last`'s `src/vt.c` and `src/term.c` against xterm's documented
  corner cases catches subtle TUI regressions.
- **`modifyOtherKeys`** — reject. The kitty keyboard protocol (`P2`,
  0.1.0) covers the same space cleanly without xterm's ambiguity.
- **Tektronix 4014 emulation and X resources** — reject. Dead weight for
  a modern Wayland terminal using `tam_ini`.

## Tamlinux note

Keep `xterm`'s `ctlseqs` (and `foot-ctlseqs(7)`) as the compatibility
checklist whenever `libtam` or `tam` apps introduce new escape handling.

## Things to avoid

- Modeling `tam-last`'s UI, config format, or codebase structure on
  `xterm`: decades of X11 compatibility baggage make it an oracle, not
  an architectural template.

## Where to look

`https://invisible-island.net/xterm/ctlseqs/ctlseqs.html`; the xterm
FAQ on terminfo and `TERM`.
