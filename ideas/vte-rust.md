# vte (Rust crate)

## What it is

Alacritty's parser-only Rust crate by Joe Wilm and Christian Duerr;
`Apache-2.0 OR MIT`. Platform-independent library; active Dec 2026.
Repo: `https://github.com/alacritty/vte`.

Implements Paul Williams' DEC ANSI state machine dispatching to a
`Perform` callback trait (do not confuse with GNOME's `VTE` GTK widget,
see `vte-gtk.md`). Evidence level: starter note from CSV and known
design (check against source before acting).

## Ideas worth taking

- **Clean `Perform` callback boundary over Paul Williams' state
  diagram** — adopt (same foundation `tam-last`'s `src/vt.c` already
  implements fresh in C17).
- **Name-collision discipline** — note: always qualify GNOME `VTE` vs.
  Rust `vte` in docs and reviews.

## Things to avoid

- Confusing parser-only crates with full terminal widgets or pulling
  Rust crates into `tam-last`.

## Where to look

`https://github.com/alacritty/vte`.
