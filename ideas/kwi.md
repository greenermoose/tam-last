# kwi

## What it is

A modern, GPU-accelerated terminal emulator for KDE Plasma and other
desktops by Eike Hein (introduced November 2026), in C++ and QML with a
CMake build; libraries (`ghostty-qt`, `ghostty-qt-quick`, `kwi-terminal`)
are `LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL`, and
the application is `GPL-2.0-only OR GPL-3.0-only OR
LicenseRef-KDE-Accepted-GPL`.

Built as a clean 4-layer stack: `libghostty-vt` (external Zig/C VT core) ->
`libs/ghostty-qt` (headless Qt wrapper producing renderer-agnostic `Frame`
snapshots, `HistoryReader`, and `Search`) -> `libs/ghostty-qt-quick` (Qt
Quick Scene Graph Vulkan/OpenGL renderer, `Symbols`, `PreeditLayout`) ->
`libs/kwi-terminal` (public QML embedding module `org.kde.kwi.terminal`
with `SessionTitleFormatter`, `OutputSaveJob`, `ProcessScope`,
`SshMetadataResolver`, `TerminalAccessible`), consumed by both the
standalone app and a `KPart` plugin. Read from source on 2026-11-28
(commit `6168c53f` in `UPSTREAM.md`).

## Ideas worth taking

- **Expanded procedural symbols** (`libs/ghostty-qt-quick/src/Symbols.cpp`)
  — consider (P4, 0.3.1). `tam-last` already draws Box Drawing
  (`U+2500..257F`), Block Elements (`U+2580..259F`), and Braille
  (`U+2800..28FF`) in `src/font/box.c`. Extending procedural drawing to
  Powerline separators (`U+E0B0..E0BF`, `U+E0D2`, `U+E0D4`), git-branch
  symbols (`U+F5D0..F60D`), and Unicode Legacy Computing sextants and
  wedges (`U+1FB00..1FB3B`+) keeps prompt and TUI seams pixel-aligned at
  every fractional scale without FreeType, HarfBuzz, or Nerd Font fallback
  quirks.
- **OSC 9;4 progress reporting** (`libs/ghostty-qt/src/Terminal.h`:
  `Progress`) — consider (P4, 0.3.1). Increasingly emitted by build tools,
  package managers, and agent CLIs. Easy to parse in `src/osc.c` with
  strict bounds (state 0–4, percent 0–100) and surface subtly in the title
  or a thin progress strip.
- **Save scrollback and screen output to a file**
  (`libs/kwi-terminal/src/OutputSaveJob.h`,
  `libs/ghostty-qt/src/HistoryReader.h`) — consider (P4, 0.3.1). Dumping
  `tl_term`'s scrollback ring plus visible screen to a file via a shortcut
  or action needs zero extra dependencies and is handy during daily use.
- **Foreground-process inspection, close guard, and sanitized fallback
  title** (`src/RunningCommandCheck.h`,
  `libs/kwi-terminal/src/process/NativeProcessInfo.cpp`,
  `libs/kwi-terminal/src/SessionTitleFormatter.h`) — consider (P4, 0.3.1).
  On Linux, `tcgetpgrp()` plus `/proc/<pid>/comm` directly from C lets
  `tam-last` warn before closing a window with an active non-shell command
  and format a length-bounded, control-char-sanitized fallback window title
  when the shell has not sent OSC 0/2.
- **Per-session process scope / OOM isolation**
  (`libs/kwi-terminal/src/process/ProcessScope.cpp`) — consider
  (P6, 1.1.0). Directly relevant to `tam-last --server` (0.2.3): when one
  server process spawns many shells, keeping them in the server's cgroup
  means an OOM kill in one runaway build can threaten sibling windows.
  Must remain optional (e.g., `systemd-run --user --scope` or launcher
  handoff) with no D-Bus or systemd library dependencies.
- **Renderer-agnostic `Frame` snapshot and embeddable VT boundary**
  (`libs/ghostty-qt/src/Frame.h`, `libs/ghostty-qt-quick/`,
  `libs/kwi-terminal/`) — consider (P6, 1.1.1). Reinforces `ghostty.md`'s
  note on keeping `vt.c` and `term.c` strictly decoupled from Wayland so
  they can become a `libtam` module with a clean frame-snapshot interface
  (including per-row identities/versions) for `tam-pane` or other Tamlinux
  tools.

## Things to avoid

- **Heavy toolkit and framework stack** (Qt 6.11+, KDE Frameworks 6.29+,
  Kirigami, CMake, D-Bus): runs counter to `tam-last`'s libc + `libtam` +
  plain Make principles.
- **Outsourcing VT emulation (`libghostty-vt`) and input (`QtInput.cpp`):**
  `tam-last` exists to own every hop of the key path and VT parser in
  readable C.
- **GPU rendering via Qt Scene Graph (Vulkan/OpenGL):** same reason as
  `kitty.md`, `ghostty.md`, and `alacritty.md` — keeps the GPU awake for
  little gain at terminal sizes.
- **In-terminal tabs, splits, KPart, and GUI settings dialogs:** `tam-pane`
  owns window management and layouts; configuration stays in `tam_ini`.
- **External shell scripts for process inspection (`data/process/*.sh`)
  and spawning `ssh -G` for title updates (`SshMetadataResolver.cpp`):**
  unnecessary subprocess churn; direct `/proc` reads in C suffice.

## Where to look

`libs/ghostty-qt/src/Frame.h`, `Terminal.h`, `HistoryReader.h`;
`libs/ghostty-qt-quick/src/Symbols.cpp`, `PreeditLayout.h`;
`libs/kwi-terminal/src/OutputSaveJob.h`, `SessionTitleFormatter.h`,
`process/ProcessScope.cpp`, `process/NativeProcessInfo.cpp`;
`src/RunningCommandCheck.h`.
