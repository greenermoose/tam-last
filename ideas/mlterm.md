# mlterm

## What it is

Multi Lingual Terminal Emulator by Araki Ken, in C; `BSD-3-Clause`.
Supports X11, Wayland, Linux framebuffer, and SDL2 from one core;
active Dec 2026 (3.9.6).
Repo: `https://github.com/arakiken/mlterm/`.

Known for multilingual encodings, BiDi (FriBidi), Indic/combining script
shaping, many input methods, daemon/client mode (`mlclient`), split
screen, optional SSH2/SCP/ZModem, and VTE/`libvterm`-compatible
libraries. Evidence level: researched from upstream docs and web sources
(2026-12-19); not read from source.

## Ideas worth taking

- **Complex-script & BiDi lessons** — consider (post-1.0). `tam-last`
  `0.3.8` added `NotoSansDevanagari-Regular.ttf` fallback and `0.3.7`
  added grapheme clusters, but still does not shape Indic conjuncts or
  reorder RTL (Arabic/Hebrew) text. Study `mlterm`'s approach to grid
  cell alignment and logical vs. visual cursor movement if Fred ever
  needs RTL or shaped Indic rendering.
- **Clean multi-backend UI abstraction (`--with-gui=...`)** — consider
  (P6, 1.1.1). Reinforces keeping `vt.c`/`term.c` strictly independent
  of Wayland so the same core could someday drive a framebuffer rescue
  terminal or headless tool.
- **Daemon/client startup model (`mlterm --daemon` / `mlclient`)** —
  adopt (already implemented in `tam-last` P3, 0.2.3).
- **Variable-column width (`vaafont`)** — reject for now. Breaks the
  predictable monospace cell grid expected by TUIs.
- **Built-in SSH2/SCP/ZModem and legacy character encodings** — reject.
  UTF-8 only keeps `tam-last` small and auditable; SSH belongs to `ssh`.

## Tamlinux note

If Tamlinux ever needs a lightweight framebuffer rescue terminal with
rich script/IME support, `mlterm`'s fb backend is a stronger reference
than building one from scratch.

## Things to avoid

- Massive compile-time option matrix (multiple encodings, toolkits,
  built-in SSH/SCP/ZModem) and external shaping libraries (`FriBidi`,
  `HarfBuzz`, `M17N`) in `tam-last`'s minimal core.

## Where to look

`https://github.com/arakiken/mlterm/`; docs on BiDi, input methods,
Wayland/framebuffer backends, and `make vte`.
