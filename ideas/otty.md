# OTTY (otty-shell)

## What it is

A native GPU-accelerated terminal and workspace by `otty-shell`, in
Rust; `Apache-2.0`. Native Linux/macOS (backend details unverified);
early alpha (`v0.2.0-alpha.1`, 2026-11-12).
Repo: `https://github.com/otty-shell/otty`.

Combines custom PTY/parser/surface crates with OSC 133 command blocks
(green/red gutter dots, jump-to-prompt, execution duration), a cwd file
explorer, saved-command/SSH Quick Launch, and an agent/plugin catalog.
Evidence level: researched from upstream docs and web sources
(2026-12-19); not read from source.

## Ideas worth taking

- **OSC 133 exit-status gutter dot + elapsed duration + jump-to-prompt**
  — consider (post-1.0, reinforces `contour.md` and `lume.md`). Tiny
  per-mark struct (`row`, `state`, `exit_code`, `timestamp`) in
  `tl_term` covers all three cleanly.
- **Built-in cwd file explorer, SSH Quick Launch, and plugin catalog**
  — reject for `tam-last`; Tamlinux already separates file managers,
  `tam-dock` Quick Launch, and SSH.

## Tamlinux note

Useful UX reference for how clean OSC 133 gutter dots look without
building heavy Warp-style card chrome. Too early/alpha and heavy to
adopt as a component.

## Things to avoid

- Turning a terminal emulator into an all-in-one IDE/file-manager/
  plugin-store workbench.

## Where to look

`https://github.com/otty-shell/otty`; shell integration (OSC 133) docs.
