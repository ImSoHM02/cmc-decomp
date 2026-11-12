# Hand-off: colour (after colour10)

colour10 linked nothing. igPointSpriteExt `vfunc78` (alchemy_1911B0) went 20 -> 6, still guarded
(block `build/colour10/v78h.txt` in the colour10 worktree, not committed).

Open targets, in order:
1. igPointSpriteExt `vfunc78`: only arm 3's six `add.s` are left (target `pos + width`, ours
   `width + pos`). The dump shows code selection orders commutative operands with the lower
   virtual register first, whatever the C order (matching-notes, colour10 bullet). Arm 3's
   `width`/`height` (f36/f37) are numbered below the pos loads; the target needs them above.
   Tried: `size->x`/`size->y` read directly (366), a local `igVec2f size` copy (6).
2. igPsx2File `vfunc54` (alchemy_1169E0, 7, bare; draft `worker_tools/clear3/p54h.txt`): the
   tail is `bgez` at code selection. The target's `slt at, v0, zero` / `beqz at` comes from a
   compare against a register holding zero at code selection (as the inlined `setCount(0, ...)`
   in func_0016C540). Look for the original's compare (an inline helper with a zero argument).
3. igAttrPool `vfunc30` (alchemy_1027D0, 15, guarded): the stored meta reload is a code-selection
   temp numbered above the next test's CSE/inline variable, so it takes v0. A function-level
   `meta` changes nothing (15). Needs a test value with no variable between load and isRegistered.
4. igTransformSequence1_5 `vfunc54`/`60`/`68` (alchemy_1DDC30, 12 each): the colouring order is
   not by number (list degree 39 before last degree 54). Next: `--sim --what renum` on a dump.
5. igVertexArrayHelper `vfunc90` and `vfunc7C` (alchemy_1DDC30): not reached.

What worked
- `float* corner = corners[j];` and `int first = index * 6;` put an operand first in a sum.
- `int i; int j;` declared in that order fixed vfunc78's arm 1 counters.
- build/colour10/blk2src.py UNIT BLOCKS OUT (variant source for mwdump from a blocks file),
  putg.py UNIT BLOCKS (put a block in guarded), rowpre.py KEY N TEXTFILE (prefix a row's cell N),
  edit78*.py (the vfunc78 variants). Pick the dump function with `--function N`: the largest
  `capture/*after-code-selection.txt` that is really the target.

Avoid: words like `fc` as script arguments (the harness reads them as commands).

Rows: docs/hard-functions.md vfunc78__16igPointSpriteExtFUiUi, vfunc54__10igPsx2File,
vfunc30__10igAttrPoolFb, vfunc54__22igTransformSequence1_5.
