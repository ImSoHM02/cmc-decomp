# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch188 (no new exact functions; findings on 0x1C9EF0 and the intersection table type).

## Helpers available
- `igFabs`, `igDet2x2`, `igDet3x3`, `igLengthSquared` in `include/alchemy/igMath.h`.
- `igVec2f::set` (alch153), `igVec3f::set`/`dot`, `igVec4f::set`, `igQuaternionf::length()`.
- vecops1: inline member-wise `operator=` and copy constructors on igVec2f/3f/4f.

## Key findings
- alch186: named locals numbered in declaration order, below all temporaries; FPR colouring runs
  from the highest number down; the forwarder substitutes a single-use local into its use.
- alch188: after inlining, forwarded parameters are rebuilt in the inline body's operand order and
  code selection evaluates the left operand first (dumps `build/alch188/d_w5`, `d_w6`).

## Open targets, in order
1. `0x1C9EF0` (8): w5 (helper, product first) gives every register but add operands (prod, a);
   the target is `a + prod` with prod selected first. Find a natural shape where a commutative
   add's right operand is selected first. Then `0x1CA4D0`.
2. `0x1D4A20`/`0x1D71A0`: retype to `int` collides with the contains list's `int` instance
   (vtables 0x468080 b / 0x468140 v / 0x468200 i). Waits on an orchestrator decision (row).
3. `0x1D7F90` skinning (38): all three trees before the first store, x first; rx must not be
   forwarded (row). No new idea tried.
4. `0x1CC640`/`0x1CAB20` (weighted adds row), `0x1D41C0` (24), `0x1DBE00` (23), `0x1D7830`, `0x1D6E20`.
5. Bare by size (`sizes.py 100 300`): `0x1D9F90` (matrix copy, 128-bit), `0x1DB9E0`,
   `0x1DC3C0`, `0x1D5FB0`, `0x1D4290`, `0x1D8400`, `0x1D6AF0`, `0x1D71F0`, `0x1DB8C0`,
   `0x1DBCE0`, `0x1DBF80`, then `0x1D4C60`/`0x1D73B0` (row). Skip `0x1D9B10`,
   `0x1DB710`/`0x1DB7E0`, `0x1D8250` (VU0), the `vfuncDC` sprintf bodies, `0x1D90E0`/`0x1D9160`, `0x1DD7C0+`.

## What worked
- `tools/lane/try.sh alchemy/alchemy_1C9820 BLOCKS [-v] [--keep]`, gates, `tools/unguard_loop.sh`.
- `build/alch188/dump.sh NAME BLOCK OUT` (worktree copy; uses the absolute alch180 `ovr.py`)
  prints the after-code-selection PCode of a guarded-body block in ~20 s.
- Read with `tools/mwdump_read.py DIR/capture --stage ...` and `--class FPR --sim --what renum:A:B`.

## Avoid
- `git` in compound commands or pipelines; multi-command `cd ... && heredoc` lines (the guard
  refuses them: write files with the editor, run scripts by path).
- Worktree `build/tools-shared` has no `worker_tools`; use the main checkout's absolute path.

## Half-done
Nothing uncommitted. Rows: hard-functions.md alchemy_1C9820 "weighted adds", "box and sphere
against plane", `func_001D7F90`; matching-log "## alch188".
