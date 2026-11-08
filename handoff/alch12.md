# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch153 (weighted adds; no exact functions, four bodies guarded with one row).

## Helpers available
- `igFabs`, `igDet2x2`, `igDet3x3`, `igLengthSquared` in `include/alchemy/igMath.h`.
- `igVec2f::set` (alch153), `igVec3f::set`/`dot`, `igVec4f::set`, `igQuaternionf::length()`.

## Key findings (alch153)
- adda/madd fusion happens at macro expansion in code-selection order; the first `a + m1` /
  `+ m2` pair holds the one ACC until its `madd`, later pairs started meanwhile stay plain.
  Single-use locals feeding one `set` are forwarded (all fuse); `x += ...` locals never fuse.
- 2-float adds: every spelling numbers a.x < b.x < product; target needs a above the product.

## Open targets, in order
1. Weighted adds (row "weighted adds", guarded): `0x1CC640`/`0x1CAB20` need x's first add
   first in code, y/z first adds not forwarded, stores last. `0x1C9EF0`/`0x1CA4D0` FP only.
2. `0x1D41C0` (z < y < x all temporaries), `0x1DBE00` (quaternion to matrix), `0x1D7830`
   (best block `build/alch117/b/c_33.c`, 32), `0x1D6E20` (13).
3. alch70's list: still unwritten `0x1D81A0`, `0x1D4290`, `0x1D7F90`, `0x1DB3E0` (adjoint);
   then by size. Skip `0x1DB710`/`0x1DB7E0` (VU0), the `vfuncDC` sprintf bodies, `0x1DD7C0+`.

## What worked
- `build/alch153/dump.sh FUNC NAME...` dumps `build/alch153/NAME.txt` bodies in place of an
  INCLUDE_ASM (or use `run.sh` with a guarded signature) and prints FPR colouring + `cmp.py`.
  `mwdump_read.py DUMP --class FPR --sim --what renum:vA:vB --target v38=f0,...` tests renumbers.
- `mwdump_read.py DUMP --stage after-macro-expansion-b | grep add` shows which pairs fused.
- `tools/lane/try.sh alchemy/alchemy_1C9820 BLOCKS`; don't run it while gates.sh runs.

## Avoid
- The worktree guard refuses compound commands with `git`, heredocs, variables as commands or
  `bash` inside loops: write scripts with the Write tool, run each command plainly.

## Half-done
Nothing uncommitted. Rows: hard-functions.md alchemy_1C9820 "weighted adds" (alch153 notes at
the end), 0x1D41C0, 0x1DBE00, 0x1D7830, 0x1D6E20; matching-log "## alch153".
