# alch434 hand-off

Lane: alchemy_1027D0's open functions. Nothing linked; one guarded body improved.

Open targets, in order:
1. `igAttrPool::vfunc30` (15 diffs, guarded): v0/v1 swap between each stored meta and the next
   class's `_Meta` test. A function-level `meta` for the store is copy-propagated away (15).
   Needs a dump of the colouring (tools/mwdump.py) or an in-header inline getClassMeta.
2. `func_00111640` (8 diffs, guarded, row updated): the target is one unfused tree over const
   reads. `sqrtf(n.x*n.x + n.y*n.y + n.z*n.z)` with `const igVec3f& n = *v;` gives every
   instruction and register except that MWCC fuses the last add (adda.s/madd.s). No function in
   1027D0's target has a fused float op; other Alchemy units do. Find what disables the
   float-accumulator fusion (option/pragma of the original object) or a non-fusing tree.
3. igTextureAttr `vfunc8C` (5 diffs, bare INCLUDE_ASM): `_bColor` loaded first; int type and an
   inline getter don't move it.
4. igVec3fList's first vtable use: in a function the linker stripped. The weak igRef destructors
   0x107DB0 (igVec3fListList), 0x107E30 (igPointerList), 0x107EB0 (igFloatList) and
   func_00107F30 sit between igMultiPassStateAttr and igModelViewMatrixAttrList: the remains of
   an original file (alphabetically igMo..., a morph attribute by its lists) whose own code was
   dead-stripped. Needs ruling stripped1's dead-stripped-user treatment, not new image code.

Stale rows: hard-functions.md rows for igVisualContextAttrDefaultManager `vfunc58` and
igGeometryAttr1_5 `vfunc80` (both already bare and exact in src; no asm left) should move to
hard-functions-done.md.

Scripts/blocks: build/alch434/a1-a2 (vfunc30), f1-f9 (111640), t1-t2 (vfunc8C).
