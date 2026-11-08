# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch186 (sphere tests 0x1D74A0, 0x1D7010, 0x1D7310 exact and linked: `dy` declared before `dx`).

## Helpers available
- `igFabs`, `igDet2x2`, `igDet3x3`, `igLengthSquared` in `include/alchemy/igMath.h`.
- `igVec2f::set` (alch153), `igVec3f::set`/`dot`, `igVec4f::set`, `igQuaternionf::length()`.
- vecops1: inline member-wise `operator=` and copy constructors on igVec2f/3f/4f.

## Key findings
- alch153: adda/madd fusion happens at macro expansion in code-selection order.
- alch183: in an `int` function `if (c) return 1; return 0;` folds into a bool (`andi 0xFF`);
  an `int result;` if/else chain keeps plain branches.
- alch186: named locals are numbered in declaration order, below all temporaries; FPR colouring
  runs from the highest number down. The forwarder substitutes a single-use local into its use
  when nothing in between kills its loads (the first `set` parameter, the first of rx/ry/rz),
  so that component is evaluated last. `b * t + a` is canonicalised to `a + b * t`.

## Open targets, in order
1. `0x1C9EF0` (8): `--sim` on `build/alch186/d_9ef0` says only "each `a` load after its product"
   is missing (y-first is already right). Needs an unnamed product temporary evaluated before
   `a`'s load (an inline taking the product as its first argument?). Then `0x1CA4D0` the same way.
2. `0x1D7F90` skinning (38): forwarding, not fusion (row). Find a form where rx is not forwarded
   into `out[0] += rx`; check code-selection order in a dump first. Then `w * (...)` operand order.
3. `0x1D4A20`/`0x1D71A0` (bare, row "box and sphere against plane"): retype `igIntersectionFunction`
   and `func_001D9710` to `int` (keep 0x1D9710 and 0x1D3FB0's registrations exact).
4. `0x1CC640`/`0x1CAB20` (weighted adds row), `0x1D41C0` (24), `0x1DBE00` (23), `0x1D7830`, `0x1D6E20`.
5. Bare by size (`sizes.py 100 300`): `0x1D9F90` (matrix copy, 128-bit), `0x1DB9E0`,
   `0x1DC3C0`, `0x1D5FB0`, `0x1D4290`, `0x1D8400`, `0x1D6AF0`, `0x1D71F0`, `0x1DB8C0`,
   `0x1DBCE0`, `0x1DBF80`, then `0x1D4C60`/`0x1D73B0` (row). Skip `0x1D9B10`,
   `0x1DB710`/`0x1DB7E0`, `0x1D8250` (VU0), the `vfuncDC` sprintf bodies, `0x1D90E0`/`0x1D9160`, `0x1DD7C0+`.

## What worked
- `tools/lane/try.sh alchemy/alchemy_1C9820 BLOCKS [-v] [--keep]`, gates, `tools/unguard_loop.sh`.
- Dump a guarded body directly: `python tools/mwdump.py src/alchemy/alchemy_1C9820.c FUNC --out DIR`
  (NON_MATCHING is on); a block: `alch183/ovr.py` then `--src-override`. Read with
  `tools/mwdump_read.py DIR --stage after-code-selection` and `--class FPR --sim --what renum:A:B`.

## Avoid
- `git` in compound commands or pipelines (the worktree guard refuses); run it plainly.

## Half-done
Nothing uncommitted. Rows: hard-functions.md alchemy_1C9820 "sphere functions" (can move to done),
`func_001D7F90`, "weighted adds", "box and sphere against plane"; matching-log "## alch186".
