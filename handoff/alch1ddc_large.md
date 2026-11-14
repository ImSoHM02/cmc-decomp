# alchemy_1DDC30 large functions (after alch468)

Band: `cands_range.py alchemy/alchemy_1DDC30 0 FFFFFFFF 80 700 --root WT`, smallest first.
Scripts: `build/alch468/` (cands_range.py, fam.py, put_bare.py NAME BODYFILE, docs_add.py).
Run try.sh, py and git as separate plain commands; `try.sh ... -v` prints the side-by-side diff.

Done: alch466 three exact (1892 bytes). alch468: `func_00201FF0` guarded at 25 diff (row in
hard-functions.md), no new exact function.

What alch468 learned (func_00201FF0, orientation matrix)
- The target's inline fabs clears bit 7 of the float's high byte on the stack (`lbu/and -0x81/or/sb`):
  `((UnkFloatBits*)&x)->bits.sign = 0` with `rest : 31; sign : 1`. A union local keeps other values
  in f20-f22 across the fptodp/_dpflt calls. Needs a ruling (in the report).
- `x < 1e-6` (float vs double) gives fptodp + _dpflt and links to the $gp double D_0046E690.
- `igVec3f::normalize` added to igTypes.h (`1.0f / sqrtf(dot(*this))`, then `*=`).
- Open puzzle: the target's normalize loads reuse an address register made by an earlier set/copy/dot,
  but load sp-direct when none exists (newUp after a call). Ours does one or the other.

Open targets, in order
1. `func_00201FF0` (25 diff): mwdump of the block `build/alch468/f5.txt`; see its row.
2. `func_0022D270`, `func_00202500` (alch466 rows/notes, drafts in worker_tools/alch466 e1.txt, b1.txt).
3. `func_002234B0`, `func_00203400` (344: seven arguments, many untyped meta globals),
   igAnimationCombiner `vfunc58`, then `func_00205030`, `func_002281E0`, `func_00224CF0`, `func_00218DD0`.
4. `func_00223E80`, `func_002253A0`: render-target setup through about twenty untyped fields of
   UnkTransformNode/UnkProjectorNode (0x48-0xE8) and their vtable slots; type those fields first.
Skip: the brief's skip list; every function with a hard-functions row.
