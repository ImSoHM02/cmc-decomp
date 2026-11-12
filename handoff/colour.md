# Hand-off: colour (after colour12)

colour12 linked nothing. It dumped three targets; each row in docs/hard-functions.md now opens
its Tried and Next cells with a "colour12" note. Blocks and scripts: worker_tools/colour12/ once
the orchestrator copies build/colour12/ (mk78.py, mk54c.py, mkf9.py make the variants).

Open targets, in order:
1. igTransformSequence1_5 `vfunc54`/`60`/`68` (alchemy_1DDC30, 12 each; block s54b): no
   renumbering gives the target (`--sim --target v36=s1,v37=s5` on dump function 1297: none).
   The difference is the `_animationDuration` global CSE in the uniform branch: the target loads
   into `last` and copies to a1 for the zero test, ours loads into a1 and copies to `last`.
   Find a form whose uniform-branch load is `last`'s own def. Don't move the assignment before
   the `end` multiply (266: the load then crosses `__muldi3`).
2. `func_00209FF0` (alchemy_1DDC30, 183; block f9ff0f): dump function 1015 shows the first
   lookup's table and stacks reads are global CSE temps shared with the else branch, defined
   before the id load. An inline `getStack(igMetaObject*)` on igAttrStackManager (head block,
   first two lookups) gave 184. Next: break the CSE with the else branch (getStack in the else branch too,
   mkf9.py variant c, gave 184; next a re-read of the manager there). Header member not committed.
3. igPointSpriteExt `vfunc78` (alchemy_1911B0, 6; block colour10 v78h): named locals are
   numbered below every load temp, so arm 3's `width`/`height` can't be the second operand as
   named locals. Shared function-level `width`/`height` (later webs) gave 14: webs split too late.
   Try a form where the sizes are not named locals (a reference or accessor the IR CSEs).
4. igPsx2File `vfunc54` (alchemy_1169E0): `if (handle > -1) break;` (block p54i) gives 2 diff,
   `slti at,v0,0` vs `slt at,v0,zero`: compare with a zero held in a register (row). igAttrPool `vfunc30` (15):
   not reached (its row has the colour10 analysis).

What worked
- Dump first: `python tools/mwdump.py src/UNIT.c FUNC --src-override FILE --out DIR`, with
  FILE made by build/colour12/blk2src.py UNIT BLOCK OUT. Pick the function by grepping the
  `capture/*after-code-selection.txt` files for a constant only the target has.
- An inline member defined inside a try block makes try.sh report "not found (base)"; put it in
  a `//== @head` block.

Avoid: `$VAR` arguments to python and git in compound commands (the harness refuses them).

Rows: vfunc54__22igTransformSequence1_5, `func_00209FF0`, vfunc78__16igPointSpriteExtFUiUi,
vfunc30__10igAttrPoolFb, vfunc54__10igPsx2File.
