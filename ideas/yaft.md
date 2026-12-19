# yaft

## What it is

Yet Another Framebuffer Terminal by `haru` (`uobikiemukot`), in C;
`MIT`. Linux framebuffer (plus X/Android ports); dormant (0.2.9, README
2018).
Repo: `https://github.com/uobikiemukot/yaft`.

Tiny near-zero-dependency C terminal supporting 8/15/16/24/32 bpp,
UTF-8/wide chars, 256 colors, compile-time BDF glyph headers
(`mkfont_bdf`), and experimental DRCS/Sixel. Evidence level: researched
from upstream docs and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Compiled-in bitmap glyph header (`mkfont_bdf` -> `glyph.h`)** —
  consider (tiny zero-dependency fallback alternative to `havoc.md`'s
  embedded TrueType font so `tam-last` can always render ASCII/box
  glyphs even if no `.ttf` exists on disk).
- **Near-zero-dependency C framebuffer architecture** — historical
  reference if Tamlinux ever builds a minimal rescue console tool.
- **Experimental DRCS and Sixel** — reject for now unless Fred requests
  inline bitmap graphics.

## Things to avoid

- Compile-time-only configuration (`conf.h`).
- Using dormant code without reviewing edge-case VT/security handling.

## Where to look

`https://github.com/uobikiemukot/yaft`; `mkfont_bdf` and `fb/` backend.
