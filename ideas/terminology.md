# Terminology

## What it is

An Enlightenment (EFL) terminal emulator by Carsten Haitzler and Boris
Faure, in C; `BSD-2-Clause`. Wayland + X11 (+ fb/KMS via EFL);
maintained (1.14.0 in 2026).
Repo: `https://github.com/borisfaure/terminology`.

Features compressed in-RAM scrollback, inline images/video/audio,
custom `ESC } ... \0` escapes, and companion helpers (`tycat`,
`tysend`, `tyls`, `typop`). Evidence level: researched from upstream
docs and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **In-RAM compressed scrollback** — consider (post-1.0, similar to
  `ghostty.md`'s idle compression) if users ever want very deep
  scrollback on low-RAM machines (`slowhp`/`toughbook`).
- **Custom `ESC } ... \0` escapes & inline media (`tycat`/`tysend`)** —
  reject for `tam-last`. Non-standard escape protocols fragment the
  ecosystem and add huge media/decoder attack surface.

## Things to avoid

- EFL framework weight, inline video/audio decoders inside a terminal,
  and proprietary one-off escape sequences.

## Where to look

`https://github.com/borisfaure/terminology`; README section on custom
escapes and `ty*` utilities.
