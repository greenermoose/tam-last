# Synthesis: the best ideas, by topic

Start here. Each line points to the file with the details.

Updated 2026-12-19 after reviewing all **122 programs** in
[`linux-terminal-programs-2026-12-19.csv`](linux-terminal-programs-2026-12-19.csv)
(plus [`linux-console.md`](linux-console.md), 123 project reports total).
Existing `tam-last` decisions and plan/version tags (`P1`–`P6`) are
preserved; newly surfaced ideas default to `consider` until Fred picks
them for a plan.

## The key path

- Map evdev codes with our own tables, as the Linux console has always
  done ([`linux-console.md`](linux-console.md)); the compositor's XKB
  keymap is not read. Decided by Fred on 2026-11-17. (P1, 0.0.1)
- Legacy encoding by formula, not by table ([`foot.md`](foot.md),
  [`st.md`](st.md), [`xterm.md`](xterm.md)). (P1, 0.0.1)
- The kitty keyboard protocol for programs that ask
  ([`kitty.md`](kitty.md)), with a bounded flags stack. (P2, 0.1.0)
- One file per concern for key encoding ([`ghostty.md`](ghostty.md)).
  (P2)
- Show every hop while it happens: `tam-last --keys`. Ours; no other
  terminal does this. (P2, 0.1.1)
- Keep the encoder and `libtam`'s decoder tested as a pair. Ours.
- Never implement client-side global hotkeys under Wayland; global
  shortcuts and scratchpad toggling belong in `tam-pane`
  ([`guake.md`](guake.md), [`ddterm.md`](ddterm.md),
  [`yakuake.md`](yakuake.md), [`xfce-terminal.md`](xfce-terminal.md)).
- Never replace shell line editing (`readline`, `tam-clam`) with a
  terminal-owned multiline editor ([`termina.md`](termina.md),
  [`warp.md`](warp.md)).

## Text and rendering

- No FreeType: a glyf rasterizer of our own (havoc proves it works with
  `stb_truetype`, [`havoc.md`](havoc.md)), with vertical grid fitting.
  (P1, 0.0.1)
- A fallback font compiled in, so `tam-last` always starts — either
  small TrueType ([`havoc.md`](havoc.md)) or compact BDF bitmap header
  ([`yaft.md`](yaft.md)). (consider)
- Box-drawing characters drawn by code ([`foot.md`](foot.md)). (P1,
  0.0.5)
- Procedural Powerline, git-branch, and Legacy Computing sextant/wedge
  symbols ([`kwi.md`](kwi.md)). (P4, 0.3.1)
- Flat, cache-friendly cell grid ("character video memory" concept)
  ([`zutty.md`](zutty.md)).
- Skip locking/redrawing when PTY bytes yield zero visual state change
  ([`rio.md`](rio.md)), and keep zero steady-state `malloc()` inside
  the parser/print loop ([`libvterm.md`](libvterm.md)).
- Complex-script shaping and BiDi lessons if RTL or Indic conjuncts are
  ever required beyond `0.3.8`'s fallback font ([`mlterm.md`](mlterm.md),
  [`cosmic-terminal.md`](cosmic-terminal.md)). (consider, post-1.0)
- Handle `wl_output` hotplug/disconnect cleanly for anchored or scaled
  windows ([`xfce-terminal.md`](xfce-terminal.md)). (consider)

## The screen, scrollback, and memory

- Draw only on the frame callback, only when something changed
  ([`foot.md`](foot.md)). (P1, 0.0.1)
- Scrollback as a ring of rows ([`foot.md`](foot.md),
  [`alacritty.md`](alacritty.md)) or as OS-zeroed fixed-size memory
  pages ([`ghostty.md`](ghostty.md)). (P1, 0.0.4)
- Scroll damage as pixel moves; possibly foot's zero-copy buffer
  scrolling ([`foot.md`](foot.md)). (P1, 0.0.3)
- Idle in-RAM scrollback compression for deep history on low-RAM
  machines ([`ghostty.md`](ghostty.md), [`libghostty-vt.md`](libghostty-vt.md),
  [`terminology.md`](terminology.md)). (consider, post-1.0)
- Monotonic per-row **age** counters ([`libtsm.md`](libtsm.md)) and
  stable logical row IDs (`StableRowIndex`,
  [`wezterm-term.md`](wezterm-term.md); tracked refs,
  [`libghostty-vt.md`](libghostty-vt.md)). (consider, P6 1.1.1)
- Explicit soft-wrap flags and thorough fuzzing before ever adding
  resize reflow — avoid `urxvt` 9.31's cursor/prompt misalignment bugs
  ([`rxvt-unicode.md`](rxvt-unicode.md)).
- Save scrollback and screen output to a file ([`kwi.md`](kwi.md),
  [`fbpad.md`](fbpad.md)). (P4, 0.3.1)
- Pipe scrollback directly to `$EDITOR` / `tam-view` for full modal
  search/yank without building an editor into `tam-last`
  ([`dvtm.md`](dvtm.md), [`neovim-terminal.md`](neovim-terminal.md)).
  (consider)

## Daily use, shell integration, and protocols

- `xterm`'s `ctlseqs` (plus `foot-ctlseqs(7)`) as the compatibility
  oracle ([`xterm.md`](xterm.md), [`foot.md`](foot.md)). (P1 / P3)
- OSC `9;4` progress reporting with bounded state and percent
  ([`kwi.md`](kwi.md)). (P4, 0.3.1)
- Linux `/proc` foreground-process close guard and bounded, sanitized
  fallback window title ([`kwi.md`](kwi.md)). (P4, 0.3.1)
- **OSC 133 semantic prompt markers** (`A`/`B`/`C`/`D` + exit code) for
  jump-to-prompt, subtle exit-status gutter dot, elapsed duration, and
  copy-last-command-output — standards-based, zero regex scraping,
  graceful plain-VT fallback ([`contour.md`](contour.md),
  [`lume.md`](lume.md), [`otty.md`](otty.md), [`termina.md`](termina.md),
  [`extraterm.md`](extraterm.md), [`vs-code-terminal.md`](vs-code-terminal.md)).
  (consider, post-1.0)
- **Subtle header-bar indicator for `sudo`/SSH sessions** driven by
  `tam-last`'s existing `/proc` inspection ([`ptyxis.md`](ptyxis.md),
  [`gnome-console.md`](gnome-console.md), [`konsole.md`](konsole.md)).
  (consider, post-1.0)
- **Agent/command status signal** (*working* / *needs input* / *done*)
  via standard OSC (`9;4`, `7501`, `777`/`99`) rather than hardcoded
  per-agent hooks ([`tty7.md`](tty7.md), [`contour.md`](contour.md)).
  (consider, post-1.0)
- **Opt-in silence notification & visual bell** for unfocused builds
  that don't emit OSC notifications ([`qterminal.md`](qterminal.md)).
  (consider; must keep idle timers zero when disarmed)
- **`Shift+Click` range selection** ([`qterminal.md`](qterminal.md)),
  **`wordCharExceptions`** config ([`termit.md`](termit.md)),
  **Vi scrollback navigation / modal selection**
  ([`alacritty.md`](alacritty.md), [`termite.md`](termite.md)), and
  **clickable `path:line:col` hints** ([`zed-terminal.md`](zed-terminal.md)).
  (consider)
- Keep `tam-last` clean under `tmux` 3.8 feature auto-detection
  ([`tmux.md`](tmux.md)).

## Structure and embedding

- The parser and screen never touch the display ([`st.md`](st.md),
  [`alacritty.md`](alacritty.md), [`alacritty-terminal.md`](alacritty-terminal.md),
  [`vtparse.md`](vtparse.md), [`vte-rust.md`](vte-rust.md)), so they
  can become a `libtam` module with a renderer-agnostic frame snapshot
  ([`ghostty.md`](ghostty.md), [`libghostty-vt.md`](libghostty-vt.md),
  [`kwi.md`](kwi.md), [`libvterm.md`](libvterm.md)). (consider, P6 1.1.1)
- Explicit allocator hooks, paged snapshot encode/restore
  ([`libghostty-vt.md`](libghostty-vt.md)), and minimal diff-to-escape
  re-emission (`contents_diff`, [`vt100-rust.md`](vt100-rust.md);
  `Surface` deltas, [`termwiz.md`](termwiz.md)). (consider, P6 1.1.1)
- **Cautionary core-ownership lesson:** outsourcing VT emulation creates
  fork maintenance (`vte-ng`, [`termite.md`](termite.md)), stalls
  ([`libvterm.md`](libvterm.md), [`jediterm.md`](jediterm.md)), or
  forces painful cross-language toolchain migrations (`libghostty-vt`
  adding Zig to Neovim, [`neovim-terminal.md`](neovim-terminal.md)).
- One small configuration file ([`havoc.md`](havoc.md)), read with
  `tam_ini`; keep the preference surface tight
  ([`gnome-console.md`](gnome-console.md),
  [`pantheon-terminal.md`](pantheon-terminal.md)).
- Server mode for instant windows ([`foot.md`](foot.md),
  [`rxvt-unicode.md`](rxvt-unicode.md), [`lxterminal.md`](lxterminal.md),
  [`mlterm.md`](mlterm.md)). (P3, 0.2.3) Keep an explicit standalone
  opt-out flag like `--no-remote` ([`lxterminal.md`](lxterminal.md)).
- Per-window OOM/cgroup isolation for server mode without D-Bus library
  dependencies ([`kwi.md`](kwi.md), [`rxvt-unicode.md`](rxvt-unicode.md)).
  (consider, P6 1.1.0)
- **Zero-trust untrusted output:** never allow escape sequences to
  execute code (reject APC `\e_lua:...`, [`vtm.md`](vtm.md)).
- Use `tam-last`'s own headless `vt.c`/`term.c` (plus Lua 5.5) as a TUI
  test oracle rather than Python `pyte` ([`pyte.md`](pyte.md)), and
  optionally compare edge cases against `libvterm`
  ([`libvterm.md`](libvterm.md)).

## Beyond `tam-last`: ideas for the rest of Tamlinux

These belong in `tam-pane`, `libtam`, rescue consoles, or companion
CLI tools — keeping `tam-last` itself small and focused:

| Area | Best idea & reference | Target owner |
| --- | --- | --- |
| **Session persistence (preserving native scrollback)** | Parallel VT restore buffer + socket activation with autodaemon fallback ([`shpool.md`](shpool.md)); tiny raw C primitive ([`abduco.md`](abduco.md), [`dtach.md`](dtach.md)); `tmux` 3.8 `-CC` JSON layouts ([`tmux.md`](tmux.md)) | Companion tool / `tmux` / `tam-pane` (reuses `P6 1.1.1`) |
| **Safe session resurrection** | Never auto-run restored commands without a "Press ENTER to run..." guard ([`zellij.md`](zellij.md)) | `tam-pane` / session launcher |
| **Drop-down / scratchpad terminal** | Compositor-owned hotkey, anchor edge, monitor tracking, pin-on-focus-loss, drag-resize ([`ddterm.md`](ddterm.md), [`yakuake.md`](yakuake.md), [`guake.md`](guake.md), [`tilda.md`](tilda.md)) | `tam-pane` (launching `tam-last --server`) |
| **Scriptable pane control** | Token-gated CLI verbs (`split`, `send`, `capture`, `wait`) with stable pane IDs ([`tty7.md`](tty7.md), [`wave-terminal.md`](wave-terminal.md), [`contour.md`](contour.md)) | `tam-pane` IPC |
| **Lua config/automation precedent** | Clean small Lua callback APIs ([`termit.md`](termit.md), [`tio.md`](tio.md)) — use Lua 5.5, never LuaJIT FFI into internal C structs ([`hollow.md`](hollow.md)) | `tam-pane` / companion tools |
| **Remote tester support** | Stock `ssh` + `--authorized-key` + self-hosted reverse tunnel ([`upterm.md`](upterm.md)), or single-binary AES-GCM blind relay with `#key` fragment ([`termpair.md`](termpair.md)); read-only default ([`ttyd.md`](ttyd.md), [`tmate.md`](tmate.md)) | Standalone support runbook |
| **Fallback / rescue console** | Userspace DRM/KMS + `libseat` + clean `kmscon-launch-gui` handoff ([`kmscon.md`](kmscon.md)); `dvtm` + `abduco` on bare VTs ([`dvtm.md`](dvtm.md)); `fbpad`'s tag/split/`FBDEV` model ([`fbpad.md`](fbpad.md)) | Rescue / VT docs (Fred approval required) |
| **Serial bring-up & hardware refurb** | `115200 8n1` default, auto-reconnect, `/dev/serial/by-id/` + Topology ID (TID), INI profiles, Lua `expect`/`write` ([`tio.md`](tio.md)); `SIGUSR1/2` release for flashing ([`gtkterm.md`](gtkterm.md)) | Hardware runbooks (`tio` package) |
| **CLI autocomplete / AI wrappers** | Plain PTY wrappers working inside *any* terminal ([`lig.md`](lig.md), [`butterfish.md`](butterfish.md)) | Optional user tools, outside `tam-last` |

## Top picks to consider next for `tam-last`

| Priority | Idea | Source(s) | Effort | Notes |
| --- | --- | --- | --- | --- |
| 1 | OSC 133 prompt marks (`A`/`B`/`C`/`D` + exit code): jump-to-prompt, subtle status dot, copy-last-output | `contour.md`, `lume.md`, `otty.md`, `termina.md` | Small | Zero extra deps; plain-VT fallback |
| 2 | Header-bar `sudo`/SSH visual warning tint from existing `/proc` check | `ptyxis.md`, `gnome-console.md`, `konsole.md` | Tiny | Reuses `0.3.1` `/proc` + `0.3.2` header bar |
| 3 | Pipe scrollback to `$EDITOR` / `tam-view` | `dvtm.md`, `neovim-terminal.md` | Tiny | Extends `0.3.1` save-to-file (`Ctrl+Shift+S`) |
| 4 | Per-row monotonic `age` counter + stable row IDs in `P6 1.1.1` snapshot API | `libtsm.md`, `wezterm-term.md`, `libghostty-vt.md` | Small | Wait for a real consumer per `P6` |
| 5 | `Shift+Click` range selection & `wordCharExceptions` INI option | `qterminal.md`, `termit.md` | Tiny | Small daily-use polish |
| 6 | Compact OSC-driven *needs input* / *done* status signal (compare OSC `9;4` vs `7501`) | `tty7.md`, `contour.md` | Small | Great for multi-agent workflows |
| 7 | Optional compiled-in tiny fallback glyph set (OFL TTF or BDF header) | `havoc.md`, `yaft.md` | Small | Guarantees `tam-last` starts with no fonts |
| 8 | Output `wl_output` hotplug audit + `--no-remote` standalone guarantee | `xfce-terminal.md`, `lxterminal.md` | Small | Robustness on DP-2/HDMI-A-1 flapping |

## What we leave out

- GPU rendering ([`kitty.md`](kitty.md), [`ghostty.md`](ghostty.md),
  [`alacritty.md`](alacritty.md), [`kwi.md`](kwi.md),
  [`rio.md`](rio.md), [`zutty.md`](zutty.md)): keeps the GPU awake or
  excludes older hardware for little gain at terminal sizes.
- Large GUI toolkits, WebViews, Electron, and JVM stacks
  ([`ghostty.md`](ghostty.md), [`kwi.md`](kwi.md),
  [`extraterm.md`](extraterm.md), [`lume.md`](lume.md),
  [`wave-terminal.md`](wave-terminal.md), [`tabby.md`](tabby.md),
  [`hyper.md`](hyper.md), [`electerm.md`](electerm.md),
  [`jediterm.md`](jediterm.md)).
- Configuration by recompiling ([`st.md`](st.md), [`wterm.md`](wterm.md),
  [`yaft.md`](yaft.md)), embedded scripting VMs ([`kitty.md`](kitty.md),
  [`wezterm.md`](wezterm.md), [`rxvt-unicode.md`](rxvt-unicode.md),
  [`termit.md`](termit.md), [`hollow.md`](hollow.md)), and escape-triggered
  code execution ([`vtm.md`](vtm.md)).
- Multiplexing, tabs, splits, SSH/serial managers, and built-in web
  servers ([`wezterm.md`](wezterm.md), [`kwi.md`](kwi.md),
  [`tmux.md`](tmux.md), [`zellij.md`](zellij.md),
  [`konsole.md`](konsole.md), [`terminator.md`](terminator.md),
  [`ttyd.md`](ttyd.md)).
- Cloud accounts, telemetry, hosted relays, and embedded AI clients
  ([`warp.md`](warp.md), [`sshx.md`](sshx.md),
  [`butterfish.md`](butterfish.md), [`nexusterm.md`](nexusterm.md)).
- Custom non-standard escape suites ([`terminology.md`](terminology.md))
  and CRT shader eye-candy ([`cool-retro-term.md`](cool-retro-term.md)).

## Index of all 123 reports

- **Terminal emulators (52):** [alacritty](alacritty.md),
  [aterm](aterm.md), [black-box](black-box.md),
  [contour](contour.md), [cool-retro-term](cool-retro-term.md),
  [cosmic-terminal](cosmic-terminal.md), [ddterm](ddterm.md),
  [deepin-terminal](deepin-terminal.md), [electerm](electerm.md),
  [eterm](eterm.md), [extraterm](extraterm.md), [foot](foot.md),
  [ghostty](ghostty.md), [gnome-console](gnome-console.md),
  [gnome-terminal](gnome-terminal.md), [guake](guake.md),
  [havoc](havoc.md), [hyper](hyper.md), [kitty](kitty.md),
  [konsole](konsole.md), [kwi](kwi.md), [lilyterm](lilyterm.md),
  [lxterminal](lxterminal.md), [mate-terminal](mate-terminal.md),
  [mlterm](mlterm.md), [mrxvt](mrxvt.md),
  [pantheon-terminal](pantheon-terminal.md), [ptyxis](ptyxis.md),
  [qterminal](qterminal.md), [rio](rio.md), [roxterm](roxterm.md),
  [rxvt](rxvt.md), [rxvt-unicode](rxvt-unicode.md),
  [sakura](sakura.md), [st](st.md), [st-wl](st-wl.md),
  [svte](svte.md), [tabby](tabby.md), [terminator](terminator.md),
  [terminology](terminology.md), [termit](termit.md),
  [termite](termite.md), [tilda](tilda.md), [tilix](tilix.md),
  [warp](warp.md), [wave-terminal](wave-terminal.md),
  [wezterm](wezterm.md), [wterm](wterm.md),
  [xfce-terminal](xfce-terminal.md), [xterm](xterm.md),
  [yakuake](yakuake.md), [zutty](zutty.md)
- **Multiplexers / session tools (13):** [abduco](abduco.md),
  [byobu](byobu.md), [dtach](dtach.md), [dvtm](dvtm.md),
  [gnu-screen](gnu-screen.md), [mtm](mtm.md), [neercs](neercs.md),
  [shpool](shpool.md), [tmate](tmate.md), [tmux](tmux.md),
  [twin](twin.md), [vtm](vtm.md), [zellij](zellij.md)
- **Web / sharing / remote (15):** [butterfly](butterfly.md),
  [gate-one](gate-one.md), [gotty](gotty.md),
  [shell-in-a-box](shell-in-a-box.md), [sshwifty](sshwifty.md),
  [sshx](sshx.md), [teleconsole](teleconsole.md),
  [termpair](termpair.md), [tty-share](tty-share.md), [ttyd](ttyd.md),
  [upterm](upterm.md), [warpgate](warpgate.md),
  [webssh2](webssh2.md), [webtty](webtty.md), [wetty](wetty.md)
- **Framebuffer / console (5):** [fbpad](fbpad.md),
  [fbterm](fbterm.md), [kmscon](kmscon.md),
  [linux-console](linux-console.md) *(outside CSV)*, [yaft](yaft.md)
- **Serial terminals (9):** [c-kermit](c-kermit.md),
  [cutecom](cutecom.md), [gtkterm](gtkterm.md), [minicom](minicom.md),
  [moserial](moserial.md), [picocom](picocom.md), [putty](putty.md),
  [pyserial-miniterm](pyserial-miniterm.md), [tio](tio.md)
- **Embeddable cores / libraries (14):**
  [alacritty-terminal](alacritty-terminal.md),
  [jediterm](jediterm.md), [libghostty-vt](libghostty-vt.md),
  [libtsm](libtsm.md), [libvterm](libvterm.md), [pyte](pyte.md),
  [qtermwidget](qtermwidget.md), [termwiz](termwiz.md),
  [vt100-rust](vt100-rust.md), [vte-gtk](vte-gtk.md),
  [vte-rust](vte-rust.md), [vtparse](vtparse.md),
  [wezterm-term](wezterm-term.md), [xterm-js](xterm-js.md)
- **Editor-embedded (5):** [emacs-vterm](emacs-vterm.md),
  [jetbrains-terminal](jetbrains-terminal.md),
  [neovim-terminal](neovim-terminal.md),
  [vs-code-terminal](vs-code-terminal.md),
  [zed-terminal](zed-terminal.md)
- **AI / blocks / novel UX (10):** [butterfish](butterfish.md),
  [domterm](domterm.md), [hollow](hollow.md),
  [inshellisense](inshellisense.md), [lig](lig.md), [lume](lume.md),
  [nexusterm](nexusterm.md), [otty](otty.md), [termina](termina.md),
  [tty7](tty7.md)
