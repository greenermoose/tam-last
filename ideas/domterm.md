# DomTerm

## What it is

A semantic DOM terminal and REPL console by Per Bothner, in JavaScript
and C; `BSD-3-Clause` core (some GPL files). Browser/embedded-browser,
Linux-oriented; maintained (3.2.0).
Repo: `https://github.com/PerBothner/DomTerm`.

Maps prompts, inputs, and outputs into a structured DOM tree supporting
HTML/SVG/images, interactive command folding, dynamic resize reflow,
and "Save as HTML" preserving folding/reflow via `hlib`. Evidence
level: researched from upstream docs and web sources (2026-12-19); not
read from source.

## Ideas worth taking

- **Rich semantic structured session export** — reject HTML/DOM inside
  `tam-last` (keep `0.3.1`'s clean UTF-8 `Ctrl+Shift+S` dump),
  **consider** only as inspiration if a separate log/runbook viewer
  ever formats OSC 133-tagged logs.
- **Browser/DOM rendering engine** — reject for `tam-last`.

## Things to avoid

- Replacing a predictable monospace cell grid with a browser DOM engine
  and external JS/CSS viewer bundles (`hlib`).

## Where to look

`https://github.com/PerBothner/DomTerm`; docs on semantic folding and
Save as HTML (`hlib`).
