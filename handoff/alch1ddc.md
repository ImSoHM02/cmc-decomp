# alchemy_1DDC30 hand-off (after alch425)
Scripts: `build/alch425/` (R set in apply.py, guard.py, dumpvar.sh; `dumpvar.sh BLOCK FUNC OUTDIR`
puts a block into a scratch copy of the unit and runs mwdump plus mwdump_read). `opdiff.py CHK`
prints only differing opcode runs. m2c drafts: `build/tools-shared/m2c/alchemy/<split>/`
(func_0020CCA0/C600/EA50/EF40 in `alchemy_20C350`, func_002218E0, func_002253A0, func_002234B0 in
`alchemy_21CA90`, func_00201FF0 and func_00203400 in `alchemy_200290`). Run try.sh, cp, py and git
as separate plain commands.
Careful: `tools/lane/try.py put` with a block that has no `#nm` line puts the body in bare, even
over a guarded region. Put guarded drafts in with `guard.py` (on an INCLUDE_ASM line) or a `#nm`
block, and run `ninja -j4 build/SLUS_209.40.ok` before each commit.

alch425
- `func_0020C600`: name now set through the new inline `igCompiledTransform::setName(const char*)`
  (tests its argument; ruling alch424). Still 10 (second append's list/count registers). In the
  alch424 dump both have degree >= k and sit in the high-degree colouring group.
- `func_0020CCA0` (igCompileTraversal's igGeometry function, 2916 bytes) written whole, guarded at
  124 (block `build/alch425/cca0e.txt`). Left: found/attr s2/s3 swap; the flag-0x20 return's delay
  slot and the shared `move v0,zero`; one extra re-read of the skinned `xform` igRef. Row has the
  levers and what made it worse.
- igVec3f's `operator[]` pair is out of line here: `func_0020D810`/`func_0020D820` (proposed-names).

Open targets, in order
1. `func_002218E0`, `func_0020EF40` (nothing written yet).
2. `func_0020CCA0`: dump the found/attr numbering; a return spelling that shares the end.
3. `func_0020C600`: a spelling that numbers the second append's count below its list.
4. `func_0020EA50` after the rename batch (vfunc70 return, slot 0x5C).
5. alch418's list: `func_002281E0`, `func_00205030`, igAnimationCombiner `vfunc58`,
   `func_00203400`, `func_002234B0`, `func_002253A0` (UnkProjectorNode fields 0x80..0xB8 untyped),
   `func_00218DD0`, `func_00224CF0`; `func_00201FF0` (vector maths with `sqrt`, 324 instr.).
6. The push numbering (row func_00201A90), then `func_0020B1A0`, `func_00208A10`, `func_00225DF0`.
7. `func_00203AC0` (35 diff, row alch420); igSorter `vfunc54` (row alch417); `func_0020DF70` (row).

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_0020CCA0 (alch425), func_0020C600 (alch424/425), func_00201A90 (alch422).
