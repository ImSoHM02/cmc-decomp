# alch12 chain hand-off (alchemy_1C9820)

Last lane: sig18 (the ruled retype: intersection `int`, contains `igVolumeContainment`; 0x1D71A0 exact).

## Helpers available
- `igFabs`, `igDet2x2`, `igDet3x3`, `igLengthSquared` in `include/alchemy/igMath.h`.
- `igVec2f::set` (alch153), `igVec3f::set`/`dot`, `igVec4f::set`, `igQuaternionf::length()`.
- vecops1: inline member-wise `operator=` and copy constructors on igVec2f/3f/4f.
- sig18: `enum igVolumeContainment { IG_VOLUME_OUTSIDE, IG_VOLUME_OVERLAP, IG_VOLUME_INSIDE }`
  (hand block in `include/alchemy/igContainsFunctionList.h`); contains bodies return it.

## Key findings
- alch186: named locals numbered in declaration order, below all temporaries; FPR colouring runs
  from the highest number down; the forwarder substitutes a single-use local into its use.
- alch188: after inlining, forwarded parameters are rebuilt in the inline body's operand order and
  code selection evaluates the left operand first (dumps `build/alch188/d_w5`, `d_w6`).
- sig18: 0x1D4A20/0x1D71A0 are contains functions (registered via `0x1D9400`). A bool cast to the
  enum emits `andi 0xFF`; a ternary on a bool call tests raw `v0`.

## Open targets, in order
1. `0x1D4A20` (3, row "box and sphere against plane"): needs the target's `andi` before `movz`.
   Body in the row; a guarded ternary draws an equiv_check WARN, so keep it out until exact.
2. Retype the exact intersection bodies (`0x1D4770`, `0x1D4830`, `0x1D6EF0`, `0x1D6FA0`,
   `0x1D7010`, ...) from `bool` to `int` only if each stays exact (not `0x1D6190`, ruled bool).
   ContainsVec/ContainsRay (`_i` instances, 0x4685C0, 0x468440) may also return the enum: not ruled.
3. `0x1C9EF0` (8): `a + prod` with prod selected first (alch188 w5). Then `0x1CA4D0`.
4. `0x1D7F90` skinning (38, row). `0x1CC640`/`0x1CAB20`, `0x1D41C0` (24), `0x1DBE00` (23).
5. Bare by size: `0x1D9F90`, `0x1DB9E0`, `0x1DC3C0`, `0x1D5FB0`, `0x1D4290`, `0x1D8400`, ...
   Skip `0x1D9B10`, `0x1DB710`/`0x1DB7E0`, `0x1D8250` (VU0), the `vfuncDC` sprintf bodies.

## What worked
- `tools/lane/try.sh alchemy/alchemy_1C9820 BLOCKS [-v] [--keep]`, gates, `tools/unguard_loop.sh`.
- `python tools/lane/try.py put UNIT BLOCKS --only NAME` puts a `#nm` block (try.sh --keep
  only keeps exact ones).
- Renames: sig17's `rn.py` with a pairs file (`build/sig18/p1.txt`), then `configure.py --split`,
  then `build/sig18/vtfix.py diag` (456 same).
- `build/alch188/dump.sh NAME BLOCK OUT` for allocator dumps of a guarded block.

## Avoid
- `git` in compound commands or pipelines; heredocs in compound lines (the guard refuses them:
  write files with the editor, run scripts by path).
- Chained `sed` substitutions whose patterns are substrings of each other's results.
