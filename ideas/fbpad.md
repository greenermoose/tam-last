# fbpad

## What it is

A minimal Linux framebuffer virtual terminal by Ali Gholami Rudi
(`aligrudi`), in C; `ISC` per AUR (no detected license file on GitHub
— check before any code reuse). Linux framebuffer (`/dev/fb0`);
low-activity.
Repo: `https://github.com/aligrudi/fbpad`.

Manages terminals under single-letter tags (up to two terminals per
tag), supports horizontal/vertical split, tag summary, text
screenshot, lock, and passes `FBDEV=/dev/fb0:WxH+X+Y` so cooperating
framebuffer apps draw strictly inside their assigned sub-region.
Evidence level: researched from upstream docs and web sources
(2026-12-19); not read from source.

## Ideas worth taking

- **Single-letter tags & two-pane toggle per tag** — reject for
  `tam-last`; **consider** as a minimalist concept for `tam-pane`
  workspace/window-set switching.
- **Explicit region env-var convention (`FBDEV=...:WxH+X+Y`)** —
  consider (concept only) for cooperating tiny rescue/framebuffer tools.
- **Text screenshot of the visible screen** — adopt (already
  implemented in `tam-last` `0.3.1` as `Ctrl+Shift+S` save-to-file).
- **Direct `/dev/fb0` rendering inside `tam-last`** — reject.

## Tamlinux note

`fbpad`'s tiny tag/split/lock model maps remarkably closely onto
Tamlinux's Wayland tiling workflow if a bare-framebuffer rescue setup
is ever desired without DRM/Wayland.

## Things to avoid

- Assuming license status from packaging metadata without verifying
  headers in the source tree.

## Where to look

`https://github.com/aligrudi/fbpad`; README notes on tags, splitting,
and `FBDEV` region geometry.
