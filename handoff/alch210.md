# alch210 hand-off

Units `alchemy_1911B0` (and a one-line cast in `alchemy_1027D0`). Read `docs/matching-log.md` "## alch210" and the
hard-functions row of `func_001BEC20`. Scripts (gitignored, in this worktree's `build/alch210/`): `b1.txt`..`b5.txt`
blocks for `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS`, `row.py`/`hb.py` one-off doc edits. Triage and guard:
`build/tools-shared/worker_tools/alch206/small.py`, `.../alch208/guard.py UNIT BLOCKFILE`.

Done (exact, unguarded once the gates report them):
- `func_001B8B80`, `func_001B8B90`, `func_001B8BD0` (igPsx2MultiTextureExt blend; `func_001B8BD0` takes
  `(ext, int unitID)`, vfunc74 passes `unitID`). Switch cases in the target's order (0,2,3,4,1,5..11).
- `func_001B34C0` (scissor clamp): needs unit-local `IG_MIN`/`IG_MAX` macros (the target evaluates the inner min
  twice) and all four values as call arguments (right-to-left evaluation gives h, w, y, x). Ruling wanted on the macros.
- `func_001BCAC0`: `switch (index) { case 14: ...; default: ... }` (an if/else inverts the branch). Its header
  prototype now takes `igPsx2VisualContext*`; 1027D0's caller casts, as for `func_001BC9C0`.
- `func_001BD8A0`: `if (context->_bDepthWrite == true)` (target `bne v0,1`), two calls.
- `func_001BEC20` guarded at 8 diffs (v0/v1 swap, row written).

Open, in order:
1. `vfunc420__15igVisualContextFv`: a draft (custom state by collection/index, in the matching-log section) could not
   be scored, since the real signature changes the mangled name. Needs the orchestrator to rename the symbol to
   `vfunc420__15igVisualContextFiUi` with header signature
   `igCustomState* vfunc420(int collectionIndex, unsigned int stateIndex)` (plus `class igCustomState;`).
2. `small.py` bare functions under 400 bytes; skip the 8-12-byte stubs, the 128-byte igRef-holder destructors
   (`func_001E0260` style, compiler-generated) and the out-of-line igVec copy ctors/assignments. `func_001B0420`
   (PNG transform stub: an empty `if (png == NULL) return;` is optimised away) and `vfunc10C` (the ctor's zero store
   is dead in ours) need a different idea. 1DDC30 `func_00219A10`, `func_00225D90`, `func_00220BB0` need their
   classes identified first (callers `func_00219A80`, `func_002253A0`, `func_002087A0`).
3. `func_001FE350` (ruling on by-value `igIntList::set`), `func_001FC970`, `func_0021D1D0`, `func_00200C80`.

Avoid: editing the source while the gates run. Heredocs, compound git lines and `for` loops are refused by the
worktree guard; write scripts with the Write tool.
