# fbterm

## What it is

A Linux framebuffer/VESA terminal emulator by `dragchan`, in C++
(fontconfig + FreeType); `GPL-2.0-or-later`. Dormant upstream (1.8,
2015, distro-maintained).
Repo: `https://github.com/sfzhi/fbterm`.

Offers 10 windows with scrollback, CJK/encoding support, screen
rotation, `gpm` mouse, and a separate-process input method protocol.
Evidence level: starter note from CSV and known design (check against
source before acting).

## Ideas worth taking

- **Separate-process IME bridge on bare console** — minor historical
  reference (on Wayland `tam-last` already uses `text-input-v3`).
- **Screen rotation & `fbdev` rendering** — reject for `tam-last`
  (`kmscon` is the maintained modern console replacement).

## Things to avoid

- Depending on dormant `fbdev`-only C++ terminals when `kmscon` tracks
  DRM/KMS + `libseat`.

## Where to look

`https://github.com/sfzhi/fbterm`.
