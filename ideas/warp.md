# Warp

## What it is

A Rust terminal and agentic development environment by Zach Lloyd /
Warp; client open-sourced 2026-04-28 under `AGPL-3.0-only` (`warpui`
and `warpui_core` crates `MIT`); cloud/Oz backend proprietary. Wayland
+ X11, cross-platform (X11 forced by default on Linux per docs); active
Dec 2026.
Repo: `https://github.com/warpdotdev/warp`.

Features command blocks, an IDE-like input editor, workflows/notebooks,
session restoration, and integrated AI agents. Evidence level:
researched from upstream docs and web sources (2026-12-19); not read
from source.

## Ideas worth taking

- **Command-block output grouping & exit status** — consider via
  standard OSC 133 only (see `contour.md`, `lume.md`, `termina.md`).
- **Crash recovery falling back gracefully** (Warp documents falling
  back to X11 on Wayland display failures) — reject X11 fallback for
  `tam-last`, keep clear error messages and VT fallback.
- **IDE-like input editor, workflows, cloud accounts, and embedded AI**
  — reject for `tam-last`.

## Tamlinux note

Warp's AGPL-3.0-only client + proprietary cloud coupling make it a
UX-observation source only, never a code dependency for Tamlinux.

## Things to avoid

- Cloud-coupled terminals, telemetry, proprietary server backends, and
  replacing shell line editing (`readline`/`tam-clam`).

## Where to look

`https://github.com/warpdotdev/warp`; client vs. `warpui` licensing
boundary and Linux Wayland notes.
