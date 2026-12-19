# mtm

## What it is

Micro Terminal Multiplexer by Rob King (`deadpixi`), in C (`ncursesw` +
`libtmt`); `GPL-3.0-or-later`. Unix-like terminal/console; dormant
(1.2.1, 2021).
Repo: `https://github.com/deadpixi/mtm`.

Roughly 1,000 lines of C using a recursive binary-space-partition
(`NODE`) tree, `select()` event loop, compile-time keybindings, and
zero modes or persistence. Evidence level: researched from upstream
docs and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Tiny BSP `NODE` tree for splits + single `select()`/`poll()` loop**
  — reject for `tam-last` (no splits), **consider** as a clean minimal
  data-structure reference for simple split-layout code (`tam-pane` or
  a rescue console tool).
- **Decoupling ANSI grid state (`libtmt`) from layout (`mtm.c`)** —
  adopt as architectural confirmation for `P6 1.1.1`.

## Things to avoid

- Compile-time-only keybindings and assuming `ncurses` covers modern
  kitty keys/truecolor/graphemes cleanly.

## Where to look

`https://github.com/deadpixi/mtm`; `mtm.c` (`NODE` struct, `reshape`,
`draw`).
