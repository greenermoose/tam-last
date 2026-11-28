# Synthesis: the best ideas, by topic

Start here. Each line points to the file with the details.

## The key path

- Map evdev codes with our own tables, as the Linux console has always
  done (`linux-console.md`); the compositor's XKB keymap is not read.
  Decided by Fred on 2026-11-17. (P1, 0.0.1)
- Legacy encoding by formula, not by table (`foot.md`, `st.md`,
  `xterm.md`). (P1, 0.0.1)
- The kitty keyboard protocol for programs that ask (`kitty.md`), with a
  bounded flags stack. (P2, 0.1.0)
- Show every hop while it happens: `tam-last --keys`. Ours; no other
  terminal does this. (P2, 0.1.1)
- Keep the encoder and libtam's decoder tested as a pair. Ours.

## Text

- No FreeType: a glyf rasterizer of our own (havoc proves it works with
  stb_truetype, `havoc.md`), with vertical grid fitting. (P1, 0.0.1)
- A fallback TrueType font compiled in, so tam-last always starts
  (`havoc.md`). (consider, P1 0.0.5)
- Box-drawing characters drawn by code (`foot.md`). (P1, 0.0.5)
- Procedural Powerline, git-branch, and Legacy Computing sextant/wedge
  symbols (`kwi.md`). (consider, P4 0.3.1)

## The screen and memory

- Draw only on the frame callback, only when something changed
  (`foot.md`). (P1, 0.0.1)
- Scrollback as a ring of rows (`foot.md`, `alacritty.md`) or as pages
  (`ghostty.md`). (P1, 0.0.4)
- Scroll damage as pixel moves; possibly foot's zero-copy buffer
  scrolling (`foot.md`). (P1, 0.0.3)
- Save scrollback and screen output to a file (`kwi.md`). (consider,
  P4 0.3.1)

## Daily use and protocols

- OSC 9;4 progress reporting with bounded state and percent (`kwi.md`).
  (consider, P4 0.3.1)
- Linux `/proc` foreground-process close guard and bounded, sanitized
  fallback window title (`kwi.md`). (consider, P4 0.3.1)

## Structure

- The parser and screen never touch the display (`st.md`,
  `alacritty.md`), so they could one day be a libtam module with a
  renderer-agnostic frame snapshot (`ghostty.md`, `kwi.md`). (consider,
  P6 1.1.1)
- One small configuration file (`havoc.md`), read with `tam_ini`.
- Server mode for instant windows (`foot.md`). (P3, 0.2.3)
- Per-window OOM/cgroup isolation for server mode without D-Bus library
  dependencies (`kwi.md`). (consider, P6 1.1.0)

## What we leave out

- GPU rendering (`kitty.md`, `ghostty.md`, `alacritty.md`, `kwi.md`): it
  keeps the GPU awake for little gain at terminal sizes.
- Large GUI toolkits and frameworks (`ghostty.md`, `kwi.md`).
- Configuration by recompiling (`st.md`), embedded scripting languages
  (`kitty.md`, `wezterm.md`), multiplexing and tabs (`wezterm.md`,
  `kwi.md`).
