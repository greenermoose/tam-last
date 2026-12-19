# Zutty

## What it is

A minimal X11 terminal emulator ("Zero-cost Unicode Teletype") by Tom
Szilagyi, in C++; `GPL-3.0-or-later`. X11 only; maintained Dec 2026.
Repo: `https://github.com/tomscii/zutty`.

Models the terminal screen as flat "character video memory" inside an
OpenGL ES 3.1 Shader Storage Buffer Object (SSBO), rendered directly by
a compute shader for near-zero CPU rendering cost on low-end/ARM boards.
Evidence level: researched from upstream docs and web sources
(2026-12-19); not read from source.

## Ideas worth taking

- **Flat, cache-friendly cell grid ("character video memory")**
  (`Vterm` -> `CharVdev`) — adopt (already aligned with `tl_term`'s
  compact cell array). Treating the screen as a flat array of codepoint
  + fg/bg + attribute flags with minimal indirection keeps CPU cache
  misses tiny even without a GPU.
- **Minimal codebase targeting low-end/low-energy systems** — adopt as
  a shared design philosophy.
- **OpenGL ES 3.1 compute-shader rendering** — reject for `tam-last` on
  primary desktops (keeps GPU awake, excludes pre-GLES-3.1 hardware, and
  pulls in GL/EGL dependencies). Revisit only if benchmarks on a
  specific low-end ARM/old laptop ever prove CPU SHM blitting is the
  bottleneck.

## Tamlinux note

Good benchmark comparison target when testing `tam-last` throughput and
idle power on `slowhp` and `toughbook` (older hardware). Note that
Zutty requires GLES 3.1, so very old GPUs that lack compute shaders
still need a software path like `tam-last`'s.

## Things to avoid

- X11-only windowing and hard GLES 3.1 compute-shader requirement.
- Assuming GPU rendering is always cheaper than damage-tracked SHM CPU
  blitting when idle.

## Where to look

`https://github.com/tomscii/zutty`; Zutty's design notes on `CharVdev`
and compute-shader rendering.
