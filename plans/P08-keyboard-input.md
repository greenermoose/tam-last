# P08 — Deliver composed text to the terminal once

**Status** — Planned, 2026-12-21. No version assigned.

## Goal

Preserve terminal key encoding while following the session layout and
accepting complete input-method strings. Tamlinux P37 covers the shared
Compose rules, P39 the layout and P40 the keyboard actions.

## Work and acceptance

1. Test each built-in map with the engine off. Follow the active group
   unless the user supplied an explicit layout. Reset local Compose on
   map and focus changes. Keep the old maps until symbol parity.
2. With native input, trace bytes into a test PTY. Preedit sends nothing.
   A committed accent or multi-code-point character reaches the child
   once and bypasses local Compose. Check AltGr, repeat, Ctrl keys,
   terminal escape sequences and switching windows mid-composition.
3. Exercise explicit macro paste in a disposable editor. Preserve
   bracketed paste and reject stale targets. Never convert arbitrary
   multi-line macros to raw terminal input. Do not infer editable
   surrounding text from scrollback. Prompt insertion belongs to tam-clam.

## Dependencies, risks and open points

Reuse libtam-keymap and the terminal's existing input-method callbacks.
No desktop service is required for local Compose. Document unsupported
replacement operations. Decide how to advertise safe text delivery when
the terminal cannot identify the child's input context.
