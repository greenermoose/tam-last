# xterm.js

## What it is

The standard web/Electron terminal component, in TypeScript; `MIT`.
Browser/Electron cross-platform; active (6.0.0, Dec 2025).
Repo: `https://github.com/xtermjs/xterm.js`.

Embedder supplies PTY; addons cover fit, search, links, **serialize**,
and **headless** operation alongside DOM and WebGL2 renderers.
Evidence level: starter note from CSV and known design (check against
source before acting).

## Ideas worth taking

- **Headless mode + serialize addon (round-trip screen state to escape
  bytes)** — consider (concept only, similar to `vt100-rust.md`). Useful
  for saving/replaying screen snapshots or writing automated TUI tests
  without a GUI.
- **Small core + opt-in addon boundary** — adopt as architectural
  discipline.
- **JS/Electron runtime inside native `tam-last`** — reject.

## Things to avoid

- Running a full browser engine just to render a local monospace grid.

## Where to look

`https://github.com/xtermjs/xterm.js`; `addons/serialize` and headless
package docs.
