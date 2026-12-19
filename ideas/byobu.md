# Byobu

## What it is

A friendly profile, status-line, and keybinding wrapper layer over
`tmux` or GNU `screen` by Dustin Kirkland, in shell and Python;
`GPL-3.0`. Linux/BSD/macOS console/terminal; active Dec 2026.
Repo: `https://github.com/dustinkirkland/byobu`.

Adds system-status notifications, curated defaults, and launch-on-login
convenience without implementing its own multiplexer. Evidence level:
starter note from CSV and known design (check against source before
acting).

## Ideas worth taking

- **Curated profile/status layer over an existing tool rather than
  forking it** — consider (pattern for Tamlinux `tmux` config or user
  presets, *not* `tam-last`).
- **Python status scripts** — reject for Tamlinux (use Lua 5.5 or shell
  if needed).

## Things to avoid

- Heavy polling status-bar scripts that wake the CPU on idle laptops.

## Where to look

`https://github.com/dustinkirkland/byobu`.
