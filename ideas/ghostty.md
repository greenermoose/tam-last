# Ghostty

## What it is

A cross-platform, GPU-accelerated terminal emulator by Mitchell
Hashimoto, in Zig (with Swift on macOS and GTK on Linux); `MIT`.
Wayland + X11, cross-platform; active Dec 2026.
Repo: `https://github.com/ghostty-org/ghostty`.

Pairs platform-native UIs over a shared core, now exported as
`libghostty-vt` (stable C ABI from 1.0, see `libghostty-vt.md`).
Evidence level: read selectively from local clone
`~/Code/cf-terminals/ghostty` (commit `47b5c20`, 2026-11-17) plus CSV
metadata.

## Ideas worth taking

- **Page-aligned, fixed-size memory pages for scrollback**
  (`src/terminal/page.zig`, `PageList.zig`) — consider (post-1.0,
  alternative to ring). OS-zeroed pages allocated and freed as a unit
  keep memory bounded and make idle scrollback compression and paged
  snapshots practical.
- **Idle scrollback compression & paged snapshot restore**
  (`include/ghostty/vt.h`, `src/terminal/compress/`, `c/snapshot.zig`)
  — consider (P6, 1.1.1). Drawing the visible screen before older
  history finishes restoring is a clean pattern if `tam-last` ever gains
  session save/restore.
- **Terminal core as a standalone library with a render-state snapshot**
  (`include/ghostty/vt/render.h`, `src/terminal/c/render.zig`) —
  consider (P6, 1.1.1). Mirrors `kwi.md`'s `Frame` boundary: rows,
  cells, cursor, and colors copied into a snapshot decouple VT state
  from Wayland/SHM.
- **One file per concern for key encoding**
  (`src/input/key_encode.zig`, `function_keys.zig`, `kitty.zig`) —
  adopt (P2); `tam-last` uses `src/keys/keymap.c`, `encode.c`, and
  `compose.c`.
- **Generated parse table** (`src/terminal/parse_table.zig`) — reject
  for now. An explicit `switch` per state in `src/vt.c` is easier to
  read, audit, and fuzz.
- **Per-terminal threads and SIMD parsing** — reject for now.
  `tam-last` stays single-threaded until measurements show a real
  bottleneck.

## Tamlinux note

`ghostty`'s single-instance daemon on Linux and strict UI-over-VT-core
split validate both `tam-last --server` and the `P6 1.1.1` `libtam`
boundary. Note that `ghostty`'s `src/terminal/c/` also includes a
Python schema verifier (`types-schema-verify.py`); Tamlinux uses Lua 5.5
for any verification scripts.

## Things to avoid

- GPU rendering and large GUI toolkits (GTK4/Swift), for the same
  reasons as `kitty.md` and `kwi.md`.
- Taking a Zig build dependency inside `tam-last` (`libghostty-vt.md`).

## Where to look

`~/Code/cf-terminals/ghostty/src/terminal/page.zig`, `PageList.zig`,
`Parser.zig`, `compress.zig`; `include/ghostty/vt.h`, `vt/render.h`,
`vt/snapshot.h`; `src/input/key_encode.zig`.
