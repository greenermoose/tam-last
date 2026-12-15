# Fix: selection highlight persists after clear

**Status:** Done in 0.3.10 and 0.3.11 (W25).

## Root cause

`struct tl_sel` has an `active` flag that controls whether `tl_sel_contains` reports cells as selected (render.c:145-146 swaps fg/bg when selected). `tl_sel_end` only clears `dragging`, leaving `active == true`, so the selection range keeps highlighting forever. `tl_sel_clear` exists but is never called anywhere in the codebase, so nothing ever deactivates a selection. Even terminal clears (CSI 2J/3J, `clear`) leave the stale range active.

## Fix options

### Option A — Deactivate on end, extract before clear

Change `tl_sel_end` to also set `active = false` (or call `tl_sel_clear`), and reorder the mouse-release path in main.c to extract/copy text first, then end/clear. Add `tl_sel_clear` calls on terminal clear and on new input/keystrokes.

Pros: minimal semantic change; highlight disappears immediately when drag ends is not desired? Actually selection highlight should remain after drag to show what was copied (typical terminal behavior). So this may be wrong UX. Cons: removes highlight right after drag, unlike most terminals. Would need separate "keep highlight until next action" logic.

### Option B — Keep selection active after drag; clear on next action/terminal clear

Leave `tl_sel_end` as-is (active stays true) for post-drag highlight. Add explicit deactivation triggers: call `tl_sel_clear` when the terminal is cleared (tl_term_notify_clear / ED handler), on any keystroke sent to PTY, on focus loss, and on new selection start (tl_sel_start already resets via overwrite? It sets active=true but doesn't clear old range fields first; memset at start would be safer). Also guard render: if selection range is out of current scrollback, treat as inactive.

Pros: matches typical terminal UX (highlight persists until next action); targeted. Cons: need to identify all trigger points; risk of missing one (e.g. scroll) leaving stale highlight.

### Option C — Add a separate "visible" flag distinct from active

Introduce `tl_sel.visible` set true on drag, false on clear triggers; render uses `visible` instead of `active` for highlighting, while `active` governs extraction. `tl_sel_clear` resets both.

Pros: clean separation of "has selection data" vs "show highlight"; extraction still works after hide. Cons: more invasive; touches struct and all call sites.

## Recommended

Option B with elements of C's clarity: keep `active` for extraction, add deactivation on terminal clear + keystroke + new selection start (with memset). Minimal diff; addresses "stays after clear" directly.

## Validation

- Build tam-last; run tests/test_render, test_vt.
- Manual: select text, release, run `clear`, confirm no reverse highlight remains.
- Verify copy still works immediately after drag.