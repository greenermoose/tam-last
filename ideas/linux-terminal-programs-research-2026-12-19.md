# Terminal programs for Linux: market research

**Date:** 2026-12-19  
**Catalog:** `linux-terminal-programs-2026-12-19.csv` — 122 rows  
**Prepared for:** Fred / Tamlinux (Wayland desktop on Arch for old computers; tam-pane compositor; tam-last terminal)

## Scope and method

Fred's request was comprehensive market research on terminal programs for Linux, listing those with interesting ideas for what a terminal program should do, with principal developer, programming language(s), and source-repo link. Fred confirmed: editor-embedded terminals only where the idea is distinct; historical/dead terminals with good ideas included and marked; no specific program he had in mind that must not be missed.

Scope applied:

- **Primary:** terminal emulators that run on Linux (cross-platform included if Linux is supported).
- **Adjacent, separated in the CSV:** multiplexers/session persistence; web/sharing/remote terminals; framebuffer/kernel-console replacements; serial terminals; embeddable terminal cores/libraries; editor-embedded terminals with a distinct idea; AI/blocks/notebook-style and other novel UX layers.
- **Excluded:** shells, ordinary CLI/TUI apps, macOS/Windows-only terminals, and pure re-skins with no distinct idea. Mainstream baselines (xterm, GNOME Terminal, Konsole, foot, Alacritty, kitty, WezTerm, Ghostty, etc.) are included even when conventional, because this is market research; otherwise the filter was a distinctive idea.
- **Method:** eight category batches researched in parallel, then deduplicated (Ptyxis, Terminology, Extraterm, and tmate each appeared in more than one batch and appear once). Developer, language, repo, status, and distinctive feature were checked against primary sources (repo README/about pages, project docs) and, where upstream is quiet, dated distro/package records. Load-bearing 2026 claims were spot-checked again at synthesis: Warp's client open-sourcing, libghostty-vt 1.0, KDE Kwi, and Wave v0.14.6.
- **Honest limits:** 122 rows is a genuinely broad catalog, not a census. The long tail (st forks, VTE wrappers, 2026 newcomers, small multiplexers) is sampled. Some founder names are handles only, some licences have mixed components, and a few canonical-repo questions are flagged in the CSV and in “Unverified items” below rather than asserted. Performance claims quoted from projects were not independently benchmarked, and none was measured on old hardware.

### Catalog counts (recomputed from the CSV)

| Category | Rows |
|---|---:|
| Terminal emulator | 52 |
| Web/sharing/remote | 15 |
| Embeddable core/library | 14 |
| Multiplexer/session | 13 |
| AI/blocks/novel UX | 10 |
| Serial terminal | 9 |
| Editor-embedded | 5 |
| Framebuffer/console | 4 |
| **Total** | **122** |

The CSV schema is `name,category,principal_developer,programming_languages,source_repo_url,interesting_ideas,display_platform,status,license,tamlinux_relevance`. Only one row has no public source repo: the JetBrains IDE terminal (proprietary IDE; its libghostty-vt component is MIT and has its own row). A few classic projects (xterm, rxvt-unicode, aterm, svte) distribute source from a project page rather than a canonical public git repo; those rows give the canonical project/source page and say so.

## Executive summary

Five findings matter most for a small Wayland terminal on old hardware:

1. **The terminal is splitting into layers, and the winning layer boundary is “bytes in, state out.”** libghostty-vt reached 1.0 on 2026-11-06 with a stable C ABI, no renderer/fonts/PTY/threads, and adopters including JetBrains IDEs and KDE's new Kwi terminal; Neovim has an approved (not yet merged, as of the sources checked) PR to replace libvterm with it. Whether tam-last adopts a core or writes its own, designing to that boundary — parser/state separate from renderer, PTY, and UI — is the single most transferable architectural lesson in the catalog. Small C cores (libvterm, libtsm) remain the lightweight reference points; VTE and QTermWidget show the opposite, widget-coupled model.
2. **Semantic shell integration is the main UX frontier, and it is cheap.** OSC 133 prompt/command marks, OSC 7 working directory, OSC 8 hyperlinks, and exit-status reporting let a terminal offer prompt jumping, command blocks, copy/rerun of one command's output, and visible success/failure — without AI, accounts, or a browser engine. Warp popularised blocks, but Extraterm, Contour, VS Code, foot, Lume, and the three-day-old Termina (Lyra) show the same idea at very different weights. For tam-last, marks first, blocks as a view over marks, is the cheap-first sequence.
3. **Session persistence is separating from both emulator and multiplexer.** The old split (dtach/abduco persistence + dvtm tiling; tmux doing everything) is being re-cut by shpool (persistence only, preserves native scrollback), Contour/tty7 (daemon-owned sessions surviving window/reboot), Zellij (resurrection + layouts), and WezTerm/kitty (named workspaces/session files). Fred's home/business/Rotary window sets are a compositor-level version of the same need: named, visible, restorable sets. The terminal-side lesson is to make session identity and state visible and scriptable, not to bury it in tabs.
4. **Wayland breaks client-only tricks; the compositor must own placement, hotkeys, and context.** Drop-down terminals prove it: Guake/Tilda/Yakuake degrade or need compositor-bound shortcuts on Wayland, while ddterm (a GNOME Shell extension) and Yakuake-under-KWin work because the compositor cooperates. The same applies to visible tags, scratchpads, and per-set window state in tam-pane: if tam-last needs global toggle, edge placement, or set membership display, that is a tam-pane protocol, not a tam-last feature.
5. **Weight is the market's main fault line.** Electron terminals (Tabby, Hyper — archived 2026-11-04 — electerm, Wave's front end) and cloud/AI-coupled products (Warp's proprietary Oz/cloud even after the AGPL client release on 2026-04-28) buy UX with footprint and dependence that old computers cannot pay. The counter-tradition — foot, havoc, st, Zutty's compute-shader video memory, ttyd's small C daemon, tio's Lua-scripted serial tool — shows how much idea density fits in a small native program. Tamlinux's opening is exactly there: modern semantics, old-hardware manners.

## Idea taxonomy

### Semantic prompts and command blocks
Warp (blocks as selectable/shareable units, editor-like input), Extraterm (frames that collapse, pop out, and feed output into new commands), Contour (blocks with exit-status rail, folding, timestamps), DomTerm (terminal content as a structured document, sessions saved as HTML), Lume/OTTY/Termina (OSC 133 blocks at smaller scale), NexusTerm (commands as searchable notebook blocks with Markdown runbook export). The spectrum runs from “marks in a normal scrollback” to “the scrollback is a document.” Only the former is cheap.

### Graphics protocols
Kitty graphics/keyboard protocols (kitty, Ghostty, Contour, Kwi), Sixel (foot, mlterm heritage, ttyd, GoTTY, Rio, yaft experimentally), iTerm2 inline images (WezTerm, Rio), ReGIS (Contour), Terminology's custom inline media and `tysend` file transfer, Cool Retro Term/Rio/kitty shaders. Fragmentation is real: three image protocols plus custom escapes. A small terminal should pick at most one modern protocol (Kitty graphics is the momentum leader in this catalog) and treat Sixel as legacy compatibility, or skip graphics entirely at first.

### Shell integration / OSC
foot (prompt jumping, output piping), VTE termprops, VS Code (command decorations, cwd tracking, finish notifications), Ptyxis (container/sudo/SSH context indicators), Black Box/ROXTerm (search, OSC 52 workarounds), ttyd/GoTTY (Sixel/ZMODEM in browser), GtkTerm (signal-driven port control). OSC 7/8/52/133/777-family marks are the shared vocabulary; the value is in visible state — where am I, what ran, did it fail, what is this window attached to — which maps directly onto Fred's visible-tags requirement.

### Multiplexing, session persistence, remote
tmux (control mode), Zellij (layouts, resurrection, WASM plugins, web multiplayer), GNU Screen (multiuser heritage), Byobu (friendly layer over tmux/Screen), dtach/abduco/dvtm (separated primitives), shpool (persistence preserving native scrollback), vtm (Lua, nesting, DirectVT over SSH), Twin (text-mode windowing), mtm/neercs (tiny/experimental). Remote/sharing: ttyd, GoTTY, WeTTY, Shell In A Box, sshx, Upterm, tmate, TermPair, tty-share, WebTTY, Warpgate, Gate One, Butterfly, WebSSH2, Sshwifty, Teleconsole (dead). The design axes are: who owns the session (window, daemon, relay), what the relay can see (tmate/tty-share plaintext vs sshx/TermPair end-to-end vs Upterm stock-ssh), and whether sharing is self-hostable (TermPair/Upterm/ttyd yes; sshx hosted-only).

### Scripting, config, remote control
WezTerm (full Lua config/events/plugins), termit (all config in embedded Lua), Hollow (LuaJIT plugin API — version conflict with Tamlinux's Lua 5.5/5.4-compatible rule), tio (Lua expect/send), rxvt-unicode (embedded Perl), kitty (remote-control protocol, Python kittens), Wave `wsh` (CLI-to-GUI control plane), Contour (control API/MCP/WASM extensions), Zellij (WASM plugins), Hyper (npm plugins, archived), VS Code (extension API), Neovim (Lua/RPC terminal-as-buffer). Two models: embed a language (Lua fits Tamlinux; Perl/Python/npm do not) or expose a control socket/CLI (kitty, Wave, Contour, tmux control mode). The second is cheaper and language-neutral; the first is where Fred's Lua interest pays off if the API surface is small.

### GPU rendering vs software/minimal
GPU: Ghostty, kitty, WezTerm, Alacritty, Rio (WebGPU), Contour, Kwi (Qt Scene Graph), Zutty (compute-shader video memory, X11-only), COSMIC Terminal (cosmic-text), Cool Retro Term (CRT shaders). Software/minimal: foot, havoc, st/st-wl/wterm, xterm, rxvt family, LXTerminal, yaft, fbpad. GPU rendering buys throughput and effects but raises the hardware floor (Contour's OpenGL 3.3/AES-NI, Rio's WebGPU/Vulkan). Zutty is the interesting middle: GPU does almost everything, CPU almost nothing, aimed at low-end systems — but the idea needs a Wayland port, not adoption.

### Font shaping, ligatures, complex scripts
mlterm (BiDi, Indic, encodings, input methods — the deepest reference), COSMIC Terminal (ligatures + bidi via cosmic-text), foot (text-input-v3 IME), Ghostty/kitty/Kwi (ligatures, fractional scaling), kmscon (font backends down to built-in 8x16). For Tamlinux, correct IME (text-input-v3 + input-method-v2 for Fcitx5/IBus, per earlier research) matters more than ligatures; mlterm is the cautionary measure of how deep “correct text” goes.

### Search, scrollback, navigation
foot (scrollback search, URL mode), Termite (modal hjkl selection, hints), Contour (Vi/hint modes), Black Box (regex backlog search), Terminology (scrollback miniview, compressed scrollback), Extraterm (minimap), VS Code/Neovim (search/yank output as text), Butterfly (native browser scroll/search). Keyboard-first selection and prompt-to-prompt jumping are high-value, low-weight; minimaps are visible-state candy that may suit tam-pane thumbnails better than tam-last.

### Tiling, drop-down, quake
Terminator/Tilix (tiling splits, broadcast input, saved layouts), Konsole/QTerminal/Deepin (splits), Yakuake/Guake/Tilda/ddterm/Xfce drop-down (quake), dvtm/fbpad (console tiling/tags). Broadcast input and saved layouts transfer; drop-down transfers only as a compositor feature (see Executive summary).

### AI assistance
Warp (integrated agent, metered/cloud), Wave (BYOK/local after v0.14.6 removed hosted AI), Butterfish (PTY wrapper, capital-letter prompt, Goal Mode), Lume (BYOK/local inline), NexusTerm (ReAct agent + MCP with approval), inshellisense/Lig (completion, not chat), tty7 (agent-aware panes). The composable pattern (Butterfish/Lig beside the emulator) fits Tamlinux better than building AI into tam-last; approval-gated execution (NexusTerm) is the safety pattern worth copying if AI ever touches command execution.

### Widgets and notebook workspaces
Wave (widget blocks: terminal/editor/web/AI), OTTY (file explorer, Quick Launch), NexusTerm/DomTerm (notebook/document), Tabby/electerm (connection-manager workstations), Deepin/PuTTY (saved sessions). Useful as session-set models; as implementation bases they are uniformly heavy.

### Sharing and recording
sshx/TermPair (E2E link sharing), Upterm/tmate (SSH pairing), ttyd/GoTTY (command-to-web), Warpgate (session recording/replay, audit), vt100 crate (diff-to-escape re-emission), xterm.js serialize/headless (reconnect replay). For Tamlinux tester support, a self-hostable E2E or stock-ssh route (TermPair/Upterm model) beats a hosted relay; recording is a support/audit feature, not a daily-driver one.

### Accessibility
VTE (a11y in the widget), Kwi (accessibility as a stated design goal vs Konsole), GNOME Console (adaptive/small-screen), mlterm (input methods), CuteCom (line-oriented, no cryptic shortcuts). Honest note: accessibility depth was the least-verified dimension in this pass; claims above are the ones sources stated, not an audit.

### Serial and console
Serial: tio (Lua automation, device identity, auto-reconnect), picocom (minimal, reusable library), minicom (menus, capture), C-Kermit (script language over any transport), GtkTerm (signal control), CuteCom/moserial (line-oriented, dual ASCII/hex), PuTTY (saved sessions), pySerial miniterm (URL ports). Console: kmscon (DRM/KMS userspace VT, GPU handoff), fbterm/yaft/fbpad (framebuffer, tags, baked fonts). For Sustainable Practice refurbishment and rescue work, tio + kmscon are the two rows with direct operational value.

### Embeddable cores
libghostty-vt, libvterm, libtsm, alacritty_terminal, wezterm-term/termwiz/vtparse, vte/vt100 Rust crates, pyte, VTE, QTermWidget, xterm.js, JediTerm (superseded). Layering lesson: parser (vtparse, vte crate) → surface/state (termwiz, vt100, libvterm, libtsm, libghostty-vt) → widget (VTE, QTermWidget, xterm.js) → app. Tam-last should own the app layer, borrow or mimic the state layer, and keep the boundary C-shaped even if the implementation is its own.

## Market segments

| Segment | Who it serves | Representative rows | Weight / dependence |
|---|---|---|---|
| Native lightweight | Old hardware, Wayland purists, minimalists | foot, havoc, st, LXTerminal, Xfce Terminal, Zutty (X11) | Small; no account/cloud |
| Desktop-environment default | Distro users who never choose a terminal | GNOME Terminal, Ptyxis, Console, Konsole, COSMIC Terminal, Pantheon, Deepin | Medium; toolkit/DE-coupled |
| Power-user GPU | Developers wanting protocols, layouts, scripting | Ghostty, kitty, WezTerm, Alacritty, Rio, Contour, Kwi | Medium; GPU floor varies |
| Blocks/AI/agentic | Developers who want command objects and agents | Warp, Wave, Lume, OTTY, tty7, Butterfish, Extraterm | Heavy and/or cloud-coupled, except small newcomers |
| Electron workstation | Cross-platform SSH/serial/connection management | Tabby, electerm, Hyper (archived) | Heavy |
| Multiplexer/session | SSH, persistence, pair work, console tiling | tmux, Zellij, Screen, shpool, dtach/abduco/dvtm, vtm | Small to medium |
| Web/sharing/remote | Support, pairing, browser access, bastions | ttyd, sshx, Upterm, TermPair, tmate, Warpgate | Small daemon to heavy bastion |
| Console/serial | Rescue, embedded, refurbishment, bare metal | kmscon, fbpad, yaft, tio, picocom, minicom, C-Kermit | Small |
| Embeddable core | IDEs, editors, other terminals, test harnesses | libghostty-vt, libvterm, libtsm, xterm.js, VTE, pyte | Library; varies |
| Editor-embedded | People who live in an editor | VS Code, Zed, Neovim, JetBrains, Emacs vterm | Host-editor weight |

## Deep dives: the most instructive programs

**foot** (Daniel Eklöf, C, MIT, Wayland). The closest existing answer to “small native Wayland terminal done right”: daemon/client mode, scrollback search, URL mode, shell-integration prompt jumping, text-input-v3, sixel, synchronized updates, multi-seat. Tradeoff: it is a reference, not a base — Tamlinux already has tam-last — but every foot feature is a checklist question for tam-last, and its footprint proves the class is viable on old hardware.

**Ghostty + libghostty-vt** (Mitchell Hashimoto, Zig, MIT). The app matters less than the library: stable C ABI at 1.0 (2026-11-06), bytes-in/state-out, reflow, Kitty protocols, no threads/renderer/PTY, MIT with no copyleft in the dependency tree per upstream. JetBrains and Kwi adoption is the market signal. Tradeoffs: building needs a specific Zig toolchain; SIMD parser footprint on very old CPUs needs measuring; one secondary claim that GitHub is now a mirror was not verified, so the CSV gives the GitHub repo that was opened and current.

**kitty** (Kovid Goyal, C/Python/Go, GPL-3.0). Session files, named layouts, remote-control protocol, and the graphics/keyboard protocols half the catalog now implements. The remote-control/session-set model is directly relevant to home/business/Rotary sets. Tradeoff: Python/GPU weight; GPL.

**WezTerm** (Wez Furlong, Rust, MIT). The Lua-config existence proof at full scale, plus multiplexer domains and named workspaces. Tradeoffs: large footprint, no stable release since 2024-02-03 (nightlies active), Wayland quality in late-2026 nightlies unverified. Mine the Lua API shape; do not adopt the stack.

**Contour** (Christian Parpart, C++, Apache-2.0). The established terminal that absorbed the new ideas: daemon persistent sessions, layouts, command blocks with folding, control API/MCP/WASM extensions, tmux gateway both ways. Tradeoff: Qt/OpenGL 3.3/AES-NI floor excludes the oldest Tamlinux targets. Best single “what does the frontier look like assembled?” reference.

**Warp** (Zach Lloyd, Rust, AGPL client since 2026-04-28, cloud proprietary). Blocks and editor-like input, now readable source. Tradeoffs: AGPL, GPU/cloud gravity, X11 forced by default on Linux in docs checked, product scope now an agentic development environment. Design comparator, not a base. Do not describe it as simply closed-source any more; do not describe it as fully open either — server/Oz/inference remain proprietary.

**Wave Terminal** (Mike Sawka / Command Line Inc., Go/TypeScript, Apache-2.0). Widget blocks, durable SSH, and especially `wsh`: a CLI control plane from shell to GUI workspace. v0.14.6 (2026-12-04) removed hosted AI; BYOK/local only. Tradeoff: Electron/xterm.js front end. Steal `wsh`'s idea for tam-pane/tam-last control; leave the stack.

**Extraterm** (Simon Edwards, TypeScript, MIT). Framed output as reusable data — collapse, pop out, feed previous output into new commands — predating Warp blocks and still maintained (v0.82.0, 2026-05-10). Tradeoff: TypeScript/Qt/NodeGui weight. The idea that output is an object you can pipe, not just look at, is the deepest block lesson.

**Zutty** (Tom Szilagyi, C++, GPL-3.0-or-later, X11 only). Character video memory in an OpenGL ES 3.1 compute shader; near-zero CPU rendering for low-end/low-energy systems. Tradeoff: X11-only, so for Tamlinux it is a rendering-model study for tam-pane/tam-last, not a candidate terminal.

**Kwi** (Eike Hein / KDE, C++/QML, GPL/LGPL split). Official KDE project, v0.1.0 2026-11-20, libghostty-vt + KPty + Qt Scene Graph GPU renderer + embeddable QML module/KPart. Developer-reported 3–35x Konsole benchmarks are project claims, not independently verified here. Tradeoff: very fresh Qt/KDE dependency floor. Value: proof a desktop project can rebuild its terminal around an embeddable core instead of extending its incumbent.

**Ptyxis** (Christian Hergert, C, GPL-3.0-or-later). Container-labelled tabs/profiles, restorable tabs, sudo/SSH indicators, separate agent helper. The visible-context model — this tab is in that container, with that privilege — is the DE-terminal idea most relevant to visible tags/sets. Tradeoff: GTK4/VTE/GNOME stack, no splits.

**COSMIC Terminal** (System76, Rust, GPL-3.0-only). The closest peer project: a new Wayland desktop building compositor and terminal together, alacritty_terminal core plus cosmic-text renderer, ligatures/bidi. Study the core/renderer split and what a Rust Wayland desktop chose to reuse vs write.

**tmux / Zellij / shpool / dtach+abduco+dvtm.** Four points on the persistence spectrum: tmux (everything, control mode, ISC, active 3.8), Zellij (discoverable UX, layouts, resurrection, WASM plugins, Rust weight), shpool (persistence only, native scrollback preserved), and the separated C primitives (dtach/abduco persistence, dvtm tiling/tags, all dormant but tiny and readable). Tamlinux does not need to write a multiplexer; it needs a position on who owns sessions and how sets are named/restored.

**ttyd / sshx / Upterm / TermPair.** Four sharing architectures: tiny C self-hosted daemon (ttyd), hosted E2E canvas (sshx, self-hosting unsupported), stock-ssh through a self-hostable relay (Upterm), blind-relay E2E single binary (TermPair). For tester support on refurbished machines, the self-hostable options are the only ones Tamlinux could actually operate; relay-plaintext designs (tmate, tty-share) need explicit warnings.

**kmscon + fbpad + tio.** The rescue/console/serial trio: kmscon as modern userspace VT with GPU handoff to the compositor, fbpad's single-letter tags and framebuffer-region cooperation as a miniature of the tag problem, tio's Lua expect/send plus device-identity/auto-reconnect for hardware bring-up. All three speak to Sustainable Practice machines that arrive broken, old, or headless.

**termit + Hollow + Neovim :terminal.** Lua in three roles: termit's all-config-in-Lua (Lua 5.4, GTK/VTE), Hollow's LuaJIT plugin API on libghostty-vt (Windows-first, XWayland on Linux — conflicts with Tamlinux direction and Lua version rule), Neovim's Lua/RPC terminal-as-buffer. Together they bound the design space for Lua in tam-last: config and small automation yes; plugin platform only with a deliberately tiny API.

**Termina (Lyra), Lume, OTTY, tty7.** The 2026 newcomer pattern: take blocks/editor-input/daemon-sessions without Warp's cloud. Termina is the minimal standards-based version (OSC 133/7, VT fallback, no AI/account, announced 2026-12-16, custom Lyra toolchain risk); Lume adds QR phone pairing; OTTY is native Rust alpha; tty7 is daemon-owned agent-aware panes. All are young; treat as idea sources and watch-list, not dependencies. Note the name collisions: another Termina (Java/JavaFX) and another Otty (closed, macOS) exist and are not the rows in the CSV.

**xterm, rxvt-unicode, mlterm, st, havoc.** The baselines and minimalists: xterm as compatibility oracle (Patch 414, 2026-12-06), urxvt for daemon+Perl extensions, mlterm for complex scripts/IME depth, st for compile-time-config minimalism, havoc for the smallest Wayland-native design. Historical rows (aterm, rxvt, mrxvt, Termite, Hyper, Teleconsole, Shell In A Box, fbterm, Butterfly, Gate One, neercs) are marked historical/dormant/archived in the CSV; their ideas are noted, their code should not be revived without audit.

## Lessons for tam-last / Tamlinux

These are proposals for Fred to accept, adapt, or reject — not recorded decisions. Sequenced cheap-first.

### Adopt (cheap, high value)
1. **Shell-integration marks before blocks.** OSC 133 prompt/command boundaries, OSC 7 cwd, OSC 8 links, exit-status capture. Enables prompt jumping, copy-one-command-output, visible failure, and later blocks as a view. Evidence: foot, VS Code, VTE, Termina's fallback design.
2. **Visible context in the terminal chrome.** Show cwd/host/container/set membership and foreground-process state where the user already looks. Evidence: Ptyxis indicators, kitty session/layout names, fbpad tag summary. This is the terminal half of Fred's visible-tags need; the compositor half belongs to tam-pane.
3. **A control socket/CLI before a plugin system.** Scriptable create/focus/send/capture/list operations (kitty remote control, Wave `wsh`, tmux control mode, Contour API). Language-neutral, testable, and usable from Lua without embedding Lua everywhere.
4. **Keyboard-first search/selection/hints.** Scrollback search, prompt jumping, URL hints, modal selection. Evidence: foot, Termite, Contour. Small code, daily payoff, no GPU needed.
5. **Ship/support tmux; do not write a multiplexer.** Document tmux (and optionally shpool-style persistence) as the session layer while tam-pane owns window sets. Evidence: tmux control mode, Byobu's layer model, dtach/abduco separation.
6. **Rescue path: kmscon + tio in the toolbox.** A userspace VT fallback if tam-pane fails, and a Lua-scriptable serial tool for refurbished hardware. Evidence: kmscon GPU handoff, tio device identity/automation.

### Adapt (valuable, needs Tamlinux-shaped design)
7. **Core/renderer/PTY separation with a C-shaped boundary.** Whether tam-last uses libghostty-vt, libtsm/libvterm, or its own engine, keep bytes-in/state-out so the core can be tested headlessly (pyte-style oracle), reused in a console fallback, or swapped. Decision Fred owns: adopt libghostty-vt (MIT, stable ABI, Zig build cost, SIMD on old CPUs to measure) vs small C core (libtsm/libvterm lineage, older feature set) vs own engine (full control, full protocol burden — JediTerm's lag is the cautionary tale).
8. **Named, restorable session sets across tam-pane + tam-last.** Kitty session files, WezTerm workspaces, Zellij layouts/resurrection, Contour daemon sessions, tty7 daemon panes — adapted to home/business/Rotary sets spanning three monitors, with set membership visible on every window. Persistence owner (compositor, terminal daemon, tmux) is an explicit design choice, not an accident.
9. **Lua for config and small automation, tiny API.** Termit/WezTerm/tio as bounds; Lua 5.5 written 5.4-compatible per Fred's rule; no LuaJIT embedding (Hollow is the counterexample). Config, keybindings, session-set definitions, serial expect/send — not an unbounded plugin platform at first.
10. **Drop-down/scratchpad as a tam-pane protocol.** ddterm/Yakuake-under-KWin vs Guake-on-Wayland is the evidence. Global toggle, edge placement, monitor choice, and focus-loss behaviour belong to the compositor; tam-last supplies the surface.
11. **One graphics protocol at most, later.** Kitty graphics if any (momentum: kitty/Ghostty/Contour/Kwi/libghostty-vt), Sixel only as legacy. Graphics must degrade to nothing on old GPUs; Zutty's shader model is a study topic for rendering, not a requirement.
12. **Tester-support sharing, self-hostable and E2E or stock-ssh.** TermPair/Upterm models; ttyd for a localhost browser demo. Never a relay that sees plaintext without saying so (tmate/tty-share caveat); never hosted-only (sshx caveat).

### Avoid
13. **Electron/browser-engine core** for tam-last (Tabby/Hyper/electerm/Wave front end, DomTerm/NexusTerm weight). Browser tech belongs in the optional demo/support route (ttyd/xterm.js), not the daily terminal on old hardware.
14. **Cloud/AI dependence in the terminal itself.** Warp's metered agent and Wave's removed hosted AI show the gravity. If AI comes, composable and BYOK/local (Butterfish/Lume pattern), approval-gated for execution (NexusTerm pattern), removable without breaking the terminal.
15. **Protocol and config sprawl.** Three image protocols, custom escapes (Terminology), giant preference surfaces (Tilda), and name collisions (GNOME VTE vs Rust vte crate; two Terminas; two Ottys) are documentation and maintenance taxes. Small, named, versioned surfaces win.
16. **Client-only Wayland workarounds** for hotkeys/placement/context. If it needs compositor knowledge, design the tam-pane protocol instead of faking it in tam-last.
17. **Reviving dormant code without audit.** Shell In A Box, fbterm, Gate One, Butterfly, mrxvt (known CVE history), and similar rows are idea sources. Their status is marked in the CSV for exactly this reason.

## Anti-patterns and tradeoffs

- **Electron weight:** fastest path to cross-platform UX, worst fit for old computers; Hyper's archival (2026-11-04) also shows sponsor-dependence risk.
- **AI/cloud dependence:** hosted inference, accounts, telemetry, and metered agents turn a terminal into a service client; open-sourcing the client (Warp) does not open the service.
- **Protocol fragmentation:** Kitty vs Sixel vs iTerm2 images; custom escapes; shell-integration dialects. Each addition is a permanent compatibility burden — xterm's ctlseqs and JediTerm's shortfall measure that burden.
- **Config complexity:** compile-time config (st, yaft, mtm) is honest but excludes non-programmer testers; giant GUI preferences (Tilda, Terminator) are discoverable but sprawling; Lua config (termit, WezTerm) is powerful and needs sandboxing/version discipline.
- **Daemon/session ownership confusion:** window-owned, daemon-owned, multiplexer-owned, and relay-owned sessions behave differently on crash, reboot, and SSH drop. Products that hide the owner (or the relay's visibility) create support and privacy surprises.
- **GPU floor creep:** WebGPU/OpenGL 3.3/AES-NI requirements quietly exclude the machines Tamlinux exists to revive. Any rendering choice needs a software path measured on old hardware, not a benchmark on a new one.
- **Fork-and-stall:** Tilix (maintainers wanted), Termite (archived for Alacritty), tmate (old tmux fork), LilyTerm (fork migration cost) — small terminals die by maintenance, not by missing features. Dependency choices (VTE private APIs, unpublished crates like wezterm-term, custom toolchains like Lyra) decide survivability.

## Catalog summary

The full catalog is `linux-terminal-programs-2026-12-19.csv` (122 rows; counts by category in the table near the top, recomputed from the file). Highlights by category:

- **Terminal emulator (52):** modern GPU/cross-platform (Ghostty, kitty, WezTerm, Alacritty, Rio, Contour, Warp, Wave, Tabby, Hyper, Extraterm, Zutty, Kwi, electerm); Wayland-native/lightweight/classic (foot, st, sakura, mlterm, rxvt-unicode, xterm, aterm, Eterm, LilyTerm, termit, Cool Retro Term, havoc, wterm, svte, Termite, ROXTerm, st-wl, rxvt, mrxvt); desktop-environment/tiling/drop-down (GNOME Terminal, Ptyxis, GNOME Console, Black Box, Konsole, Yakuake, Xfce Terminal, MATE Terminal, LXTerminal, QTerminal, Terminator, Tilix, Guake, Tilda, ddterm, Deepin Terminal, Pantheon Terminal, COSMIC Terminal, Terminology).
- **Multiplexer/session (13):** tmux, Zellij, GNU Screen, Byobu, dtach, abduco, dvtm, tmate, mtm, neercs, Twin, shpool, vtm.
- **Web/sharing/remote (15):** ttyd, GoTTY, WeTTY, Shell In A Box, sshx, Upterm, Teleconsole, Gate One, Butterfly, WebSSH2, Sshwifty, Warpgate, tty-share, TermPair, WebTTY.
- **Framebuffer/console (4):** kmscon, fbterm, yaft, fbpad.
- **Serial terminal (9):** minicom, picocom, tio, PuTTY (Linux), CuteCom, GtkTerm, moserial, C-Kermit, pySerial miniterm.
- **Embeddable core/library (14):** VTE, libvterm, libghostty-vt, alacritty_terminal, wezterm-term, QTermWidget, xterm.js, libtsm, termwiz, vtparse, pyte, vte (Rust crate), vt100 (Rust crate), JediTerm.
- **Editor-embedded (5):** VS Code integrated terminal, Zed terminal, Neovim :terminal, JetBrains IDE terminal, Emacs vterm.
- **AI/blocks/novel UX (10):** Butterfish, Lume, OTTY (otty-shell), Termina (Lyra), tty7, Hollow, DomTerm, inshellisense, Lig, NexusTerm.

Excluded after checking, briefly: shells and AI/agent CLIs that run inside terminals (Nushell, fish, aichat, Codex/Claude Code class); Fig and Amazon Q/Kiro CLI (autocomplete/agent layers, shut down or transitioned, not Linux terminals); macOS/Windows-only terminals (iTerm2, Windows Terminal, mintty, closed Otty, cmux as checked); generic remote-desktop/bastion/tunnel tools without a terminal focus; PTY-spawning and TUI-output libraries that are not emulator cores; pure st/VTE re-skins. A few small/new multiplexers and 2026 newcomers found in sweeps were left out where maintainership, licence, or distinctiveness could not be verified to the standard of the included rows; the catalog is broad, not a census.

## Unverified items (flagged, not asserted)

- Ghostty: a secondary claim that development moved off GitHub in 2026 (GitHub as mirror) was not verified; CSV gives the opened, current GitHub repo.
- Wave: autonomous AI command execution was still “coming soon” in sources checked; not credited as mature. Warp: exact current version is a moving weekly channel; status is dated instead.
- WezTerm Wayland quality in late-2026 nightlies; Contour/Extraterm/Tabby/electerm per-compositor native-Wayland behaviour; OTTY and Termina (Lyra) exact Linux display backend; PuTTY Linux native Wayland; Deepin/COSMIC X11 completeness; QTerminal drop-down detail.
- Founder/full names for handle-only developers (gnunn1, lanoxx, Tetralet, nonstop, majestrate, hugomyb, l0ng-ai, billchurch, nirui, elisescu, warp-tech) — handles/orgs given, names not guessed. Yakuake/Guake founder attribution likewise.
- Licence exact variants where packaging and upstream differ: rxvt-unicode, Eterm, Termite, Pantheon Terminal, libtsm component, JediTerm dual-licence reports, Shell In A Box exception expression, fbpad (ISC from AUR only), st-wl inherited licence, mixed-component projects (Konsole, Yakuake, QTerminal, Deepin, ddterm, Tilda). Verify file-by-file before copying code.
- Canonical-repo ambiguities: Terminology (GitHub vs Enlightenment git), Eterm, st-wl among forks, neercs (SourceForge vs original), libvterm (Launchpad/tarballs, no modern git upstream verified), fbterm (upstream vs Debian maintenance), GtkTerm/picocom moves (rows use current homes).
- Status details resting on secondary/package sources: tmux floating panes, Zellij releases after v0.45.1, Byobu version numbering, tmate public-server shutdown, Twin version, Ptyxis maintainer step-back, Black Box last commit, CuteCom 1.0.0 sighting, C-Kermit December version, pySerial recent activity, DomTerm/Hollow latest release dates, Neovim libghostty-vt PR merge timing, vte/vt100 crate latest versions, ttyd upstream commit pace, GoTTY exact latest tag, Sshwifty maintenance mode.
- All performance comparisons (Ghostty/Alacritty, Kwi vs Konsole, Zutty, Rio) are project/secondary claims, not benchmarks run for this report, and none on old hardware.

## Open questions for Fred

The work above is delivered under the confirmed scope; these are choices Fred may want to change or direct next, not blockers:

1. **Core decision:** should tam-last adopt libghostty-vt, build on a small C core (libtsm/libvterm lineage), or keep its own engine behind a libghostty-shaped boundary? A measured spike on the oldest target machine (build cost, RSS, SIMD fallback) would settle the footprint question.
2. **Blocks:** marks-only (prompt jumping, copy output, exit status) or full command blocks as objects? Termina-style minimal blocks are the middle option.
3. **Session ownership:** tam-pane window sets only, terminal daemon, tmux/shpool underneath, or a layered combination? This decides restore-after-reboot behaviour.
4. **Lua surface:** config/keybindings/session-sets only, or also automation (tio-style expect/send, control-socket scripting)? Any plugin ambition beyond that?
5. **Graphics:** Kitty graphics protocol, Sixel legacy, both, or neither for the first tester release?
6. **Sharing/support:** is a self-hostable E2E/ssh pairing tool (TermPair/Upterm model) or a ttyd-style browser demo wanted for Tamlinux testers, and who would operate any relay?
7. **Serial/console:** should tio/kmscon-class tools be part of the Tamlinux rescue/refurbishment kit, or documented as external recommendations?
8. **Catalog depth:** any category to expand in a follow-up sweep (small multiplexers, 2026 newcomers, accessibility audit, measured footprints on old hardware), or any row Fred wants verified deeper before relying on it?

## Sources

Primary sources are the repo/project links in the CSV `source_repo_url` column, which doubles as the source list. Additional load-bearing sources checked at synthesis:

- Warp client open-sourcing (2026-04-28, AGPL client / MIT UI crates / proprietary cloud): https://github.com/warpdotdev/warp
- libghostty-vt 1.0 stable C ABI (2026-11-06): https://mitchellh.com/writing/libghostty-1-0
- Kwi introduction and v0.1.0 official KDE project (2026-11-01 / 2026-11-20): https://blogs.kde.org/2026/11/01/introducing-kwi/ and https://invent.kde.org/utilities/kwi
- Wave v0.14.6 removing hosted AI (2026-12-04): https://docs.waveterm.dev/releasenotes

Status and version claims are as of 2026-12-19 and were cross-checked against upstream repos/docs and dated distro/package records (Arch, Fedora, Debian, Alpine, Gentoo, openSUSE, Nix, Homebrew) where upstream pages were sparse. Anything resting only on secondary sources is listed under “Unverified items.”
