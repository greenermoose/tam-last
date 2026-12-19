# Rio

## What it is

A GPU-accelerated terminal emulator by Raphael Amorim, in Rust (built
on the Sugarloaf WebGPU renderer and `alacritty/vte` parser); `MIT`.
Wayland + X11, cross-platform, and browser/WASM target; active Dec 2026.
Repo: `https://github.com/raphamorim/rio/`.

Evidence level: researched from upstream docs and web sources
(2026-12-19); not read from source.

## Ideas worth taking

- **Skip locking/redrawing when PTY bytes yield zero visual state
  change** — adopt as a good discipline (matches `tam-last`'s
  frame-callback + dirty-only redraw loop).
- **Explicit damage flags for grapheme-cluster updates** — adopt
  (aligns with `tam-last` `0.3.7` DEC 2027 clusters).
- **WebGPU renderer, RetroArch fragment shaders, WASM target, splits**
  — reject for `tam-last`. WebGPU excludes older GPUs and keeps the GPU
  awake; splits belong in `tam-pane`.

## Things to avoid

- Hard WebGPU/`wgpu` floor on older laptops (`slowhp`/`toughbook`).
- Bundling shader effects and split-pane management in the terminal.

## Where to look

`https://github.com/raphamorim/rio/`; Sugarloaf docs on damage-aware
rendering.
