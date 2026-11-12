# alchemy_1DDC30, functions under 500 instructions (after alch415)
Scripts: `build/alch415/` (R set in apply.py, guard.py, mkblk.py, fam.py; mkv2-4.py made the
225DF0 variants; docs1.py wrote this lane's docs). Run try.sh, cp, py and git as separate
plain commands.

alch415
- `func_0021C2F0` (1952 bytes) exact, bare: written from its sibling `func_0021B890` (the
  registry loader through the file cache). First parameter typed `igIniShaderFactory*`, and
  `func_0021C130` retyped the same way (callers pass the factory).
- `func_00225DF0` guarded at 107 diff (row): registers only (`saved` takes s0, target s4).
  `UnkProjectorNode` gained the fields it reads (0x1C, 0x20, 0x54, 0x8C, 0x94, 0x9C, 0xB0, 0xE4).
- Lever: look for a sibling in the same class first (cache, file and meta-check code repeats
  across igIniShaderFactory's loaders).

Open targets, in order (cands_range 100-499, largest first)
1. `func_00218DD0` (456 instr; calls `func_00215EA0`, untyped), `func_00224CF0` (428; needs
   the class of each D_00473EB0..FB0 attribute global for its slot calls), `func_00208A10`
   (412; attribute pool pushes, same opening as `func_0020C600`, also open), `func_002281E0`, igVertexArrayHelper
   `vfunc8C`, `func_00205030`, `vfunc58` igAnimationCombiner, `func_00203400`, `vfunc70`,
   `func_002234B0`, `func_002253A0`, `func_0020C600`, `func_00201FF0` (VU0 float), `vfunc98`,
   `func_00223E80`, `func_0020EA50`.
2. `func_00225DF0`: mwdump of the vreg numbering (row). `func_0020B1A0` (guarded, 33 diff,
   row): the inline push/pop's locals number in reverse of the target.

Skip: the brief's Skip list; igTransformSequence1_5 `vfuncE0` (slot signature: takes an
unsigned char, queued in proposed-names); `func_002239D0` (float table and a struct copy from
D_003F68C0: data placement); every function with a hard-functions row.
Rows to read: func_00225DF0, func_0020B1A0 (alch415).
