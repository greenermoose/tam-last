# kmscon

## What it is

A userspace Linux virtual console (`fbcon`) replacement originally by
David Herrmann and maintained by the `kmscon` project, in C and Rust;
`MIT`-like. DRM/KMS console with `fbdev` fallback; active (10.1.0,
2026-10-26).
Repo: `https://github.com/kmscon/kmscon`.

Uses `libtsm`, `libxkbcommon`, `libseat` (unprivileged device access),
TOML config (`/etc/kmscon/kmscon.toml`), per-monitor config, font
backends, and `kmscon-launch-gui` to release DRM cleanly for graphical
sessions. Evidence level: researched from upstream docs and web sources
(2026-12-19); not read from source.

## Ideas worth taking

- **`kmscon-launch-gui` clean DRM handoff protocol** — consider (for
  Tamlinux boot/login/rescue docs, *not* `tam-last`). Cleanly releasing
  and reclaiming DRM when launching/exiting `tam-pane` prevents black
  screens on VT switch.
- **Per-monitor configuration & structured TOML/INI sections** —
  consider (keep `tam-last` on `tam_ini`, not TOML).
- **Direct DRM/KMS backend inside `tam-last`** — reject for now
  (`tam-last` is a Wayland client; keep console rescue separate).

## Tamlinux note

Strongest maintained candidate for a modern fallback/rescue VT on old
hardware if Tamlinux ever evaluates replacing `fbcon` for text VTs
(note: Fred currently uses kernel console + `fred-console-glyphs`, and
changing login/boot/VT requires Fred's explicit privileged approval).

## Things to avoid

- Pulling `libxkbcommon`, `libseat`, FreeType, or OpenGL ES (`drm3d`)
  into `tam-last`.
- Confusing `setfont`/`loadkeys` (kernel VT only) with userspace VT
  configuration.

## Where to look

`https://github.com/kmscon/kmscon`; `kmscon.toml` schema, `libseat`
integration, and `kmscon-launch-gui`.
