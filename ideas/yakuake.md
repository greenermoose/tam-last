# Yakuake

## What it is

KDE's Quake-style drop-down terminal, in C++; `GPL-2.0-only OR
GPL-3.0-only OR LicenseRef-KDE-Accepted-GPL` plus LGPL components.
Wayland via KWin/Plasma layer-shell integration and X11 (degraded on
other Wayland compositors); active Dec 2026.
Repo: `https://invent.kde.org/utilities/yakuake`.

Thin drop-down shell wrapping `KonsolePart` with `F12` global toggle,
tabs, splits, and skins. Evidence level: researched from upstream docs
and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Layer-shell / compositor-managed drop-down geometry** — reject
  inside `tam-last` core, **consider** as a `tam-pane` scratchpad
  feature. Under Wayland, clients cannot arbitrarily position or raise
  themselves over other windows; a drop-down terminal needs compositor
  ownership (global hotkey + anchored surface/scratchpad toggle).
- **Thin wrapper over a reusable terminal component** — adopt as
  architectural validation for `P6 1.1.1`.

## Tamlinux note

Do not bake Quake-mode hotkey grabbing or skins into `tam-last`.
Instead, `tam-pane` can provide a scratchpad/drop-down window rule that
toggles any `tam-last` window instantaneously (especially with
`tam-last --server`).

## Things to avoid

- X11-style `keep-above` / global-hotkey hacks, which break under
  Wayland security isolation.
- Qt/KDE/`KonsolePart` framework weight.

## Where to look

`https://invent.kde.org/utilities/yakuake`; KDE docs on Wayland
drop-down integration (`LayerShellQt` / KWin).
