# COSMIC Terminal

## What it is

System76's native Wayland terminal emulator for the COSMIC desktop
(`cosmic-term`), in Rust; `GPL-3.0-only`. Wayland primary; active Dec
2026.
Repo: `https://github.com/pop-os/cosmic-term`.

Reuses `alacritty_terminal` as its VT core, `cosmic-text` + `glyphon` +
`wgpu` for GPU text shaping (with `softbuffer`/`tiny-skia` CPU
fallback), and `libcosmic` (`iced`) for UI and desktop-theme
integration. Evidence level: researched from upstream docs and web
sources (2026-12-19); not read from source.

## Ideas worth taking

- **Clean reuse of a headless VT core beneath a DE-native frontend** —
  adopt as validation of `P6 1.1.1`. Separating VT state from
  compositor/DE styling lets a single engine power standalone and
  embedded views.
- **System-wide theme consistency with the desktop** — adopt (already
  aligned with Tamlinux themes via `tam_ini`).
- **Ligatures and BiDi text shaping** — reject for now (requires
  HarfBuzz/cosmic-text-class complexity); revisit only if Fred asks for
  RTL or ligature shaping.
- **CPU fallback (`softbuffer`/`tiny-skia`) behind GPU renderer** —
  `tam-last` takes the simpler opposite stance: software-only SHM, no
  dual backend to maintain.

## Tamlinux note

Good peer comparison against Tamlinux's own compositor + terminal pair
(`tam-pane` + `tam-last`), showing how much smaller a C17/libc/`libtam`
stack stays compared to Rust + `wgpu` + `iced` + `cosmic-text`.

## Things to avoid

- Heavy Rust GUI/graphics dependency graph (`libcosmic`, `iced`,
  `wgpu`, `glyphon`, `cosmic-text`).

## Where to look

`https://github.com/pop-os/cosmic-term`; `alacritty_terminal`
integration and `cosmic-text` rendering backend.
