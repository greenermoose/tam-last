# libghostty-vt

## What it is

The embeddable virtual terminal core extracted from Ghostty by Mitchell
Hashimoto and contributors; `MIT`. Written in Zig with a stable C ABI
(1.0 reached Nov 2026); platform-independent, no renderer, fonts, PTY,
or threads; also targets WASM.
Repo: `https://github.com/ghostty-org/ghostty`.

Evidence level: read from local clone `~/Code/cf-terminals/ghostty`
(commit `47b5c20`, 2026-11-17; `include/ghostty/vt.h` and `vt/*.h`).

## Ideas worth taking

- **Bytes-in / state-out C ABI with explicit callbacks**
  (`include/ghostty/vt.h`, `vt/terminal.h`, `vt/io.h`) — consider (P6,
  1.1.1). Clean blueprint for a future `libtam` VT module: feed PTY
  bytes in, receive typed callbacks for PTY replies, bell, title,
  OSC 52 clipboard policy, and unknown sequences.
- **Decoupled render-state snapshot** (`include/ghostty/vt/render.h`)
  — consider (P6, 1.1.1). Copies only dirty rows/cells, cursor, and
  colors into a frame view so renderers never lock or poke internal
  grid storage directly.
- **Paged snapshot encode/restore + idle scrollback compression**
  (`include/ghostty/vt/snapshot.h`, `src/terminal/compress/`) —
  consider (post-1.0). Restoring page by page lets a viewer draw the
  live screen before older scrollback decompresses.
- **Tracked grid references** (`include/ghostty/vt/grid_ref_tracked.h`)
  — consider. Pins a cell reference (e.g., selection or search hit) as
  the terminal scrolls beneath it.
- **Explicit allocator injection** (`include/ghostty/vt/allocator.h`)
  — consider (P6, 1.1.1). Passing allocator hooks makes testing memory
  bounds and OOM behavior straightforward.
- **Adopting `libghostty-vt` directly inside `tam-last`** — reject.
  `tam-last` exists to own every hop of the VT parser and key path in
  readable C17 with only `libc` and `libtam` — no Zig build dependency.

## Tamlinux note

If another Tamlinux tool (e.g. a log replay viewer, CI screen oracle, or
`tam-pane` embedded terminal) needs a full VT engine *today* before
`tam-last`'s `P6 1.1.1` `libtam` extraction exists, `libghostty-vt` is
the strongest MIT-licensed external core — weighed against its Zig
build requirement.

## Things to avoid

- Pulling Zig into `tam-last`'s plain Make + C17 build.
- Designing a giant generic ABI for `libtam` before a concrete consumer
  (`tam-pane`, `tam`, or a recorder) needs it (`P6` risk note).

## Where to look

`~/Code/cf-terminals/ghostty/include/ghostty/vt.h`, `vt/render.h`,
`vt/snapshot.h`, `vt/grid_ref_tracked.h`, `vt/allocator.h`;
`src/terminal/c/`.
