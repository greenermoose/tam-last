# tam-last roadmap

`tam-last` is Tamlinux's Wayland terminal emulator, written in C17 with
only libc and `libtam`.

- **Current version:** `0.3.30` (branch `dev`)
- **Progress:** 3 of 6 phases done (PH01–PH03 done; PH04 in progress)
- **Versioning:** Semantic versioning; during 0.x, minor marks a phase and
  patch marks milestones or fixes within it.

## Phase summary

| Phase | Versions | Goal | Plan | Status |
| --- | --- | --- | --- | --- |
| **PH01** | 0.0.x | Foundation: Wayland client, TrueType rasterizer, VT emulation, scrollback, looks | [P01-foundation.md](plans/P01-foundation.md) | Done (2026-11-22) |
| **PH02** | 0.1.x | Key path: kitty keyboard protocol, `--keys` trace, compiled layouts, IME | [P02-key-path.md](plans/P02-key-path.md) | Done |
| **PH03** | 0.2.x | Daily parity with foot: OSCs, sync output, search, server mode, `libtam` adoption | [P03-daily-parity.md](plans/P03-daily-parity.md) | Done (2026-11-26) |
| **PH04** | 0.3.x | Daily use in place of foot with daily-use polish and fixes | [P04-dogfood.md](plans/P04-dogfood.md) | In progress |
| **PH05** | 1.0.0 | Replace foot as Tamlinux's terminal (only on Fred's word) | [P05-tamlinux-terminal.md](plans/P05-tamlinux-terminal.md) | Foot is replaced; 1.0.0 waits for Fred |
| **PH06** | 1.1.x | Post-1.0 isolation and embedding: server-mode OOM scopes, headless VT boundary | [P06-polish-and-embedding.md](plans/P06-polish-and-embedding.md) | Planned |

## Decided

Fred decided these on 2026-11-17:

- `tam-last` is our own Wayland terminal in C, depending only on libc and
  `libtam`, giving full control over the key path from evdev to TUI apps.
- `foot` is the primary reference; other terminals are read for ideas.
- Keys are mapped from evdev codes by our own compiled-in keymap rather
  than reading the compositor's XKB keymap. (The layout choice was
  replaced on 2026-12-24, below.)
- Text is drawn from TrueType fonts by our own rasterizer; Fred compared
  0.0.2 side by side with `foot` and found it as crisp, so FreeType stays
  out.

Recorded on 2026-11-28:

- Fred has been using `tam-last` in place of `foot` since Tamlinux 0.7.0
  (2026-11-26), with `foot` kept installed as fallback while PH04 dogfooding
  runs.

Recorded on 2026-12-24 (KB19):

- `tam-last` follows the session's layout and `compose:` key, read from the
  compositor's keymap. A named layout still wins. Characters still come from
  compiled tables, without xkbcommon.

## Phases and milestones

### Phase PH01: Foundation (0.0.x) — [P01-foundation.md](plans/P01-foundation.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.0.1** | Skeleton: Wayland client, TrueType rasterizer, US keymap, pty shell, cursor/color/wide-char emulation | Done (2026-11-17) |
| **0.0.2** | Sharp text on scaled outputs via fractional-scale-v1 and viewporter (B1) | Done (2026-11-17) |
| **0.0.3** | Full-screen programs: alt screen, scroll regions, DEC line drawing, combining chars, cursor styles, damage tracking | Done (2026-11-21) |
| **0.0.4** | Scrollback, pointer and wheel, selection, clipboard/primary selection, bracketed paste, mouse reporting | Done (2026-11-21) |
| **0.0.5** | HiDPI, bold/italic faces, fallback font, drawn box/block chars, and `tam_ini` configuration | Done (2026-11-22) |

### Phase PH02: The key path (0.1.x) — [P02-key-path.md](plans/P02-key-path.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.1.0** | Kitty keyboard protocol: progressive flags, CSI u, release/repeat events, alternate keys, flags stack | Done |
| **0.1.1** | `tam-last --keys` trace mode showing every hop of a key press | Done |
| **0.1.2** | Compiled keyboard layouts with AltGr, dead keys, and compose | Done |
| **0.1.3** | Input methods via `text-input-v3` | Done |

### Phase PH03: Daily parity with foot (0.2.x) — [P03-daily-parity.md](plans/P03-daily-parity.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.2.0** | Window titles, OSC 7 (cwd), OSC 8 (links), OSC 52 (clipboard policy), color queries/changes | Done |
| **0.2.1** | Synchronized output (DEC 2026), DA2, XTVERSION, DECRQM, and terminfo entry | Done |
| **0.2.2** | Scrollback search, URL mode, and OSC 777/99 notifications | Done |
| **0.2.3** | Server mode with shared font cache and client IPC | Done |
| **0.2.4** | Honor depressed modifiers and align clipboard shortcuts | Done |
| **0.2.5** | Non-blocking selection reader, `libtam` shared-code adoption, and synthetic AltGr modifier masks | Done (2026-11-26) |

### Phase PH04: Dogfood (0.3.x) — [P04-dogfood.md](plans/P04-dogfood.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.3.0** | Deployed in Tamlinux 0.7.0; Fred uses `tam-last` in place of `foot` (with `foot` kept as fallback) | Done (2026-11-26) |
| **0.3.1** | Daily-use polish: procedural Powerline/git-branch/Legacy Computing symbols, OSC `9;4` progress strip, scrollback save-to-file (`Ctrl+Shift+S`), and `/proc` foreground-process close guard & sanitized fallback title | Done (2026-11-28) |
| **0.3.2** | Client-side window header bar with live activity/title, subtle scrollback offset indicator, top-right `×` close button (`confirm-close` aware), and `header = yes`/`no` config | Done (2026-11-28) |
| **0.3.3** | Align renderer and emulator widths with `libtam` 0.17.0 Unicode 17.0.0 width table | Done (2026-11-28) |
| **0.3.4** | Show right-aligned `tam-last v0.3.4` label immediately before the `×` close button in the window header bar | Done (2026-11-28) |
| **0.3.5** | Build against `libtam` 0.20.7, now the floor | Done (2026-11-30) |
| **0.3.6** | Parse `size`, `pad`, `colorN` and `--size` with `libtam`'s strict `tam_parse` | Done (2026-11-30) |
| **0.3.7** | Grapheme clusters per cell (libtam P08): flags, ZWJ emoji, keycaps and combining marks share one cell sized by `tam_uni_cluster_width`; DEC mode 2027 (`CSI ? 2027 h/l`, DECRQM), on by default, `graphemes = yes`/`no` config | Done (2026-11-30) |
| **0.3.8** | Devanagari fallback font (`NotoSansDevanagari-Regular.ttf`) so Indic scripts never render as `.notdef` tofu; `TL_FONT_FALLBACK_MAX` 4 → 5 | Done (2026-11-30) |
| **0.3.9** | Plain `PgUp`/`PgDn` scrolls scrollback on the main screen (e.g. at the `tam-clam` prompt); alternate-screen and mouse-reporting apps still receive the key | Done (2026-12-02) |
| **0.3.10** | Drop the selection highlight when the terminal is cleared | Done (2026-12-05) |
| **0.3.11** | Keep the selection when only a modifier key is pressed, so copy works | Done (2026-12-05) |
| **0.3.12** | Log long waits for frame callbacks and free buffers | Done (2026-12-06) |
| **0.3.13** | Prefer plain JetBrains Mono with a Nerd Font symbols fallback | Done (2026-12-07) |
| **0.3.19–0.3.20** | Void symbols fallback and terminal exit status (B2) | Done |
| **0.3.21** | Footer row a program can ask for (OSC 7777), for tam-clam's key hints | Developed (2026-12-21); Fred's trial pending |
| **0.3.22** | Find the icon font in Gentoo's folder | Done (2026-12-22) |
| **0.3.23** | Dock the OSC 7777 footer flush to the bottom edge matching the window header chrome and focus dimming | Done (2026-12-23) |
| **0.3.24** | Treat inserted multiline/control IME text as a paste with bracketed paste when enabled (KB05) | Done (2026-12-24) |
| **0.3.25** | Move the terminal core to `libtam-vte`, shared with `tam-balm` | Done (2026-12-24) |
| **0.3.26** | Follow the session's keyboard layout and `compose:` key (KB19) | Done (2026-12-24) |
| **0.3.27** | Windows come from tam-atom, Wayland messages from libtam (LG06) | Done (2026-12-25) |
| **0.3.28** | Make runs without the timer when it cannot start | Done (2026-12-26) |
| **0.3.29** | Show the subdued Large Tamlinux tree wallpaper on unwritten backdrop cells (`wallpaper = yes`/`no` config, `libtam` 0.55.0) | Developed (2026-12-29); Fred's trial pending |
| **0.3.30** | The close X is the one every program window has (`tam-atom` 0.6.37, `libtam` 0.62.0) | Developed (2026-12-30) |
| **0.3.x** | Fixes from daily use, recorded in `bugs/` | In progress |

### Phase PH05: The Tamlinux terminal (1.0.0) — [P05-tamlinux-terminal.md](plans/P05-tamlinux-terminal.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **1.0.0** | `tam-last` replaces `foot` as Tamlinux's terminal (only on Fred's word) | Replaced in Tamlinux 0.7 (Foot removed, released as 0.7.27); the 1.0.0 number waits for Fred |

### Phase PH06: Post-1.0 isolation and embedding (1.1.x) — [P06-polish-and-embedding.md](plans/P06-polish-and-embedding.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **1.1.0** | Server-mode per-window OOM/cgroup isolation (optional user scope, zero library deps) | Planned |
| **1.1.1** | Headless VT + frame-snapshot boundary (`vt.c`/`term.c` extractable as a `libtam` module) | Extraction done early in 0.3.25 for `tam-balm`; snapshot interface planned |

## Keyboard slices · [P08](plans/P08-keyboard-input.md)

Treat inserted multiline text as a paste, then follow the session's keyboard
layout. Both slices are done.

| Version | Milestone | Status |
| --- | --- | --- |
| **0.3.24** | Treat inserted multiline text as a paste (KB05) | Done (2026-12-24) |
| **0.3.26** | Follow the session keyboard layout (KB19) | Done (2026-12-24) |

## How a milestone is done

A milestone is done when its acceptance checks in the phase plan pass and
Fred has tried the build. When a milestone lands, bump `VERSION`, update
the phase plan's status, and update this roadmap in the same change.
