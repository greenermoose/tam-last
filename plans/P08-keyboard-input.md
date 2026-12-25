# P08 — Deliver composed text to the terminal once

**Status** — Done 2026-12-24, 0.3.24 and 0.3.26.

## Goal

Preserve terminal key encoding while following the session layout and
accepting whole strings from an input method or tam-pane.

## Design

- `on_ime_commit` in [main.c](../src/main.c) queues committed text
  straight to the program. A newline there runs a command, so multiline
  text must go through the paste path first (KB05). tam-pane's direct
  macro text (Tamlinux P40) waits for this.
- Preedit sends nothing. A committed string bypasses local Compose.
- Do not guess editable text from scrollback. Inserting at the prompt
  belongs to tam-clam.

## Slices

One prompt does one slice. Take the first `todo` slice whose needs are done.
The [slice
order](https://github.com/greenermoose/tamlinux/blob/dev/plans/P40-keyboard-actions.md#slice-order)
covers the other repositories. If other work has taken a version, use the
next free one and keep the KB number.

### KB05 — Treat inserted multiline text as a paste (0.3.24)

- **Status:** done 2026-12-24, 0.3.24
- **Who:** agent
- **Needs:** none
- **Claim:** src/main.c, src/window.c, tests/
- **Do:** on_ime_commit queues text straight to the program, so a newline
  runs a command. Send text holding a newline or other control character
  through the existing paste path, with bracketed paste when the program
  asked for it. Single-line text stays as it is. Check that the content
  purpose is terminal.
- **Check:** make test, with a PTY fixture that records bytes.
- **Done when:** A committed é or multi-code-point emoji reaches the
  program once. Multiline text arrives inside paste brackets when they are
  on and follows the ordinary paste rules when they are off. Nothing runs by
  itself in tam-clam.

### KB19 — Follow the session keyboard layout (0.3.26)

- **Status:** done 2026-12-24, 0.3.26
- **Who:** agent
- **Needs:** KB16
- **Claim:** libtam src/vte/ (the key code moved there in 0.3.25), src/wl/, src/window.c, src/main.c, src/config.c,
  tests/, arch/key-path.md
- **Do:** Use the session layout by default. An explicit --layout or setting
  still wins. Reset local Compose on layout and focus change. The
  duplicate layout files were removed in 0.3.25. This replaces the 2026-11-17
  choice to ignore the compositor's keymap; record that in ROADMAP Decided.
- **Check:** make test, with byte traces for AltGr, repeat, Ctrl keys and
  kitty mode.
- **Done when:** Each built-in layout sends the expected bytes with the
  engine on and off. Existing escape sequences are unchanged.

KB19 needed no libtam change: `src/main.c` picks the compiled layout and
the Compose key from the session keymap.

## Dependencies, risks and open points

Reuses libtam-keymap and the existing input-method callbacks. No desktop
service is needed for local Compose.
