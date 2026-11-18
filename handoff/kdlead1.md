# kdlead1 hand-off (2026-11-18)

Open targets, in order:
1. `func_002CEAA0` (game_2CB350): 2 lines. Slots match with `const UnkWorldPos &copy = target;` (reference-bound conversion temporary). Left: `a1` (&copy) set before `a0` (&out) at the copy constructor. Try a form where &copy is not a value made at the declaration, or mwdump the scheduler tie. Needs a ruling on the reference.
2. `func_002C24B0` (game_2BFB00): inline local `target` gives the slots (block `build/kdlead1/a2.txt`, 43 lines) but stores `target.x` after the height call. Needs an inline whose local is written before the height call made by its caller.
3. `func_00202F60`, `func_00135790` (alchemy take-over tag inside an inline): not tried.
4. `func_001C8800` (`matrixCount` needs a 16-byte widened spill slot: a copy into a later vreg). Asm tail has no select; not tried.

Avoid: passing `UnkWorldPos(target)` or `target` directly (2.3 elides the temporary); float x/y/z inline parameters (evaluated right to left, z held in f20).
Rows: hard-functions.md `func_002CEAA0`, `func_002C24B0` (kdlead1 notes at the end).
Blocks: `build/kdlead1/a1-a3.txt` (24B0), `b1-b7.txt` (EAA0); `edrow.py` edits a row's status and appends a note.
