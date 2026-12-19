# Emacs vterm

## What it is

A compiled C module wrapping `libvterm` inside an Emacs buffer by
Lukas Fürmetz and contributors, in Emacs Lisp and C;
`GPL-3.0-or-later`. Emacs Linux/macOS; maintained Dec 2026.
Repo: `https://github.com/akermu/emacs-libvterm`.

Uses tiny shell helper functions for cwd/title tracking. Evidence
level: starter note from CSV and known design.

## Ideas worth taking

- **Thin compiled-module boundary over a C VT core + minimal shell
  integration** — consider (conceptual precedent for `P6 1.1.1`
  `libtam` VT module); reject Emacs Lisp / `libvterm` dependency for
  `tam-last`.

## Things to avoid

- Tight editor-specific module glue inside the VT core itself.

## Where to look

`https://github.com/akermu/emacs-libvterm`.
