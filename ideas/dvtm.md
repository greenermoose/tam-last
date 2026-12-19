# dvtm

## What it is

Dynamic Virtual Terminal Manager by Marc André Tanner, in C (ncurses);
`MIT`. Unix-like console/terminal; dormant/slow (0.15, 2016).
Repo: `https://github.com/martanne/dvtm`.

Brings `dwm`-style tiling layouts, tags, a named-pipe status bar
(`-s`), command FIFO (`-c`), and external-editor copy mode (`$EDITOR`)
to text consoles, with zero session persistence by design (pairs with
`abduco`). Evidence level: researched from upstream docs and web
sources (2026-12-19); not read from source.

## Ideas worth taking

- **Copy/search mode via piping scrollback to `$EDITOR`** — consider
  (complement to `tam-last` `0.3.1`'s `Ctrl+Shift+S` save-to-file).
  Handing scrollback to the user's editor or `tam-view` gives regex,
  folding, and familiar editing keys without bloating `tam-last`.
- **Simple FIFO/pipe control & status protocol (`-s`, `-c`)** —
  consider for console/rescue workflows or `tam-pane` IPC inspiration
  (simple, zero D-Bus).
- **Console tiling and tags** — reject for `tam-last` (belongs in
  `tam-pane` on Wayland, or `dvtm` itself on a bare text VT).

## Tamlinux note

On a text VT rescue session (where `tam-pane` isn't running), `dvtm` +
`abduco` is a tiny, `dwm`-like analogue to Tamlinux's Wayland tiling
and tag model.

## Things to avoid

- Rebuilding a full modal text editor inside `tam-last`'s copy mode
  when opening scrollback in an external viewer/editor already exists.

## Where to look

`https://github.com/martanne/dvtm`; `dvtm.c`, `dvtm-status`, and
`dvtm-editor`.
