# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `remain.py`
(copy the .py/.txt tools from worker_tools/alch369; set R in apply.py and guard.py).
PS2 layer 23DC20..261EF0 is out.

alch369 (log "## alch369"): two linked, one ready behind a rename.
- Exact: func_001DC8D0 (912 bytes, colour pack; clamp to D_004373F0 then D_004373E0, cases in
  jump-table source order 4, 3, 2, 0, 1, 5, 6, one `packed |= colorByte(c) << n;` per channel).
- Exact: igVisualContext::vfunc354 (1632 bytes). Levers: scalars declared first for stack slots;
  loop counter declared before the count (s4/s3); last clamp `units = units <= 0 ? 1 : units;`
  keeps `unit = 0` out of the `bgtz` delay slot (the `if` form left 3 diff).
- vfunc400 (0x1C0590): block `build/alch369/v400.txt` is instruction-exact (custom compare
  `build/alch369/cmpfn.py UNIT OURS ORIG`, since the mangled names differ). Blocked: the
  function is `float (int which)`, the symbol says `Fv` (proposed-names alch369). It needs
  both headers' slot 0x400 changed and `D_00471F30` typed `unsigned int[]`. One relocation
  stays: the target names `D_00471E40` for `D_00471F30 - 0xF0` (ruling needed). Row in
  hard-functions.

Open targets, in order
1. vfunc400 after the rename batch (put the block in, ask for the relocation ruling).
2. The 257..500 list for 1911B0: vfunc20__19igPsx2VisualContextFi (372, igMatrix list
   appends at 0x3CC/0x3D0), vfunc41C (360, igRef + string build), vfunc208, func_001C6610,
   vfunc54 igVertexArray2, func_001A0950, vfunc78 igPointSpriteExt. Then
   `cands_range.py alchemy/alchemy_1C9820 1C9820 1DDC30 257 500` (not started).
3. Rows: vfuncAC (4 diff), func_001A7020, func_001A3C90, func_001D43A0.

Skip (besides the brief's list): arkRegisterFields__15igVisualContextFv (its four tables are
asm data, needs a data move); igVertexArray2Helper vfuncE4/vfuncE8 and igImage vfunc5C (`Fv`
names with arguments: signature renames in proposed-names alch369).

What worked
- Clamp ternary for a join that the target keeps as its own block (nulldef2's mechanism).
- For a slot whose mangled name is wrong: compile through try.sh, then cmpfn.py on the objects.

Avoid: heredocs, `python -`, shell chains, `sed` with a variable in a worktree command.
Rows to read: vfunc400__19igPsx2VisualContextFv, vfuncAC__20igVertexArray2HelperFii.
