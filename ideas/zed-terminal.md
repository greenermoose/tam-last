# Zed terminal

## What it is

Zed Industries' editor-embedded terminal, in Rust (`crates/terminal` on
`alacritty_terminal` + `terminal_view` GPUI renderer);
`GPL-3.0-or-later` primarily. Cross-platform GPUI; active Dec 2026.
Repo: `https://github.com/zed-industries/zed`.

Cleanly splits terminal model (`crates/terminal`) from view
(`terminal_view`), adds display-only task terminals, and detects
clickable file paths. Evidence level: starter note from CSV and known
design (check against source before acting).

## Ideas worth taking

- **Strict model/view crate split** — adopt (reinforces `P6 1.1.1`).
- **Clickable file path detection (`path:line:col`)** — consider
  (post-1.0, small extension to `src/url.c`'s keyboard URL/hint mode
  for opening compiler errors cleanly).
- **Display-only task terminals** — neat concept for build logs (no
  input echo confusion), more relevant to `tam` / `tam-last` flags than
  core VT emulation.
- **GPUI/Rust editor coupling** — reject.

## Things to avoid

- Bundling editor-specific UI frameworks into a standalone terminal.

## Where to look

`https://github.com/zed-industries/zed`; `crates/terminal/` and
`crates/terminal_view/`.
