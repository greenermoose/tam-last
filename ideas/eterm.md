# Eterm

## What it is

Enlightenment's historical `rxvt`-family X11 terminal by Michael
Jennings, in C; BSD variant (unverified). X11 only; legacy/dormant.
Repo: `https://git.enlightenment.org/apps/eterm.git`.

Added themes, background images, pseudo-transparency, scriptable
menus/buttonbars, and an Escreen layer over GNU `screen`/`twin`.
Evidence level: starter note from CSV and known design.

## Ideas worth taking

- **Escreen concept** (thin GUI shell over a multiplexer) — historical
  ancestor of `tmux -CC`, rejected for `tam-last` core.
- **Themes, buttonbars, and pseudo-transparency** — reject.

## Things to avoid

- Heavy chrome, background image bloat, and dormant X11 code.

## Where to look

`https://git.enlightenment.org/apps/eterm.git`.
