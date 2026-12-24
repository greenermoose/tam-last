# P6: Post-1.0 isolation and embedding (1.1.x)

**Status:** the terminal core moved to `libtam-vte` in 0.3.25
(2026-12-24), ahead of the rest of this plan, because `tam-balm` is its
first other user. The snapshot interface in 1.1.1 is not started.

## Goal

Harden `tam-last --server` against cross-window OOM kills and formalize
the headless VT and frame-snapshot boundary so `vt.c` and `term.c` can be
lifted into `libtam` for embedding in `tam-pane` or other Tamlinux tools.

These architectural ideas come from `ideas/ghostty.md` and `ideas/kwi.md`
(all items default to `consider`; decided 2026-11-28 to plan post-1.0).

## Versions

- **1.1.0** Server-mode per-window OOM/cgroup isolation: allow each PTY
  session spawned by `tam-last --server` to run in its own transient user
  scope (e.g., via optional `systemd-run --user --scope` or launcher
  handoff) so an OOM kill in one runaway build cannot take down the server
  and sibling windows.
- **1.1.1** Headless VT and frame-snapshot boundary: define a clean,
  renderer-agnostic snapshot interface (per-row identities/versions,
  cursor, progress, selection) over `vt.c` and `term.c` so the terminal
  core can be extracted into a `libtam` module without Wayland or SHM
  coupling.

## Acceptance

- **1.1.0:** `readelf -d build/tam-last` still lists only `libc.so.6` and
  `libm.so.6` (no `libsystemd` or `libdbus` dependency); fallback when no
  user systemd manager is present is silent and clean; unit and headless
  tests pass under `make test` and `make sanitize`.
- **1.1.1:** Pure VT + frame-snapshot tests run headless without linking
  `src/wl/` or `src/window.c`; no regression in `make test`,
  `make sanitize`, or frame-time measurements.

## Dependencies

- None added.

## Risks

- Subprocess overhead if spawning `systemd-run` per window in server mode:
  measure start latency and keep scope isolation opt-in or bounded with a
  fallback if it noticeably slows instant client startup.
- Over-designing the frame-snapshot ABI before a real consumer (`tam-pane`
  or a recorder) needs it: wait until a concrete consumer exists before
  moving headers into `libtam`.

## Open points

- Whether server-mode isolation belongs inside `tam-last --server` (via
  optional `systemd-run --user --scope`) or in the compositor/launcher.
- Which Tamlinux tool (`tam-pane`, `tam`, or a screen recorder) will be
  the first consumer of a `libtam` VT module.
