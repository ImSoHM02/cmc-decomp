# alchemy_1DDC30 hand-off (after alch420)
Scripts: `build/alch420/` (R set in apply.py, guard.py, mkblk.py, fixrow.py). `opdiff.py CHK`
prints only the opcode runs that differ in a try.sh `.chk` (`build/try/alchemy_1DDC30.chk`).
m2c drafts exist under `build/tools-shared/m2c/alchemy/<split>/` (func_00203AC0 is in
`alchemy_200290`, func_0020CCA0/func_0020EF40 in `alchemy_20C350`, func_002218E0 in `alchemy_21CA90`).

alch420
- `func_00203AC0` (2720 bytes, vertex light/bump shading) guarded at 35 diff, equiv NOTE only;
  the in-source body is `build/alch420/b8.txt` (b1..b10 are the steps). Row in hard-functions.
- Worked (156 -> 35): C89 declarations at the top in the target's order for both FP colouring
  (first declared = highest FPR) and spill slots (first declared = highest frame slot); a
  chained `a._count = b._count = ... = count;` where the target stores the last lock first;
  moving a read (`node`, `viewMatInv`) to where the target loads it.
- Avoid: `c.x = c.x + r * amount` vs `+=` (same code); a second local for the light's
  position read (same); `uv1._component` before `_access` (worse).
- Left in func_00203AC0: one 0x310/0x314 store swap; the light-count clamp's `nop` delay slot;
  a0/a1 swap in the light branch; `n.x` re-read after the `d < 0` branch; the colour adds'
  load-before-product order. Next: mwdump vreg numbering (see the row).

Open targets, in order
1. `func_0020CCA0` (732 instr., bounding box over attrs of metas D_0046F000/D_0046EFE8 via
   func_00202AD0/func_00202C60, igVec3f `operator[]` calls func_0020D810/0020D820),
   `func_002218E0`, `func_0020EF40`; then cands_range 500-1200 (igVertexArrayHelper
   `vfunc94`/`vfuncAC`).
2. `func_00203AC0`: the five items above (35 diff).
3. igSorter `vfunc54`: mwdump of the opaque setCount (row alch417).
4. `func_001FCE90`: behav_check HIT first (row alch414).
5. `func_00208140` and `func_002082C0`: mwdump of the vreg numbering.

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_00203AC0 (alch420); igSorter `vfunc54` (alch417); func_001FCE90 (alch414);
func_00208140 (alch412); func_002082C0 (alch342, alch412).
