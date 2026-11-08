# alch14 chain hand-off (alchemy_1DDC30, 1027D0, 238790), after dcast1

Read the log's "## dcast1" and "## dslot2", and the row for `vfunc54__13igTextureInfo...` (1027D0).

## Done (dcast1)
- `igDynamicCast<T>` (ruled if/return template) is in `include/alchemy/igObject.h`; `func_00160B00` stays
  declared per unit (the call depends on T).
- igTextureInfo 0x54 exact and linked. `include/stdio.h` is `extern "C"` for C++ now (sprintf was mangled).
- Orchestrator: `config/gate_known.txt:203` (igIntMetaField vfuncDC, 1169E0) needs fingerprint `04529e68a197`
  (same finding; the sprintf relocation changed). Until then equiv_check reports 1 WARN there.

## Open targets, in order
1. igAnimationDatabase 0x54 (`0x1FFA50`, 1DDC30): same cast arms; five `func_001FF840` calls on fields
   0x18/0x14/0x1C/0x20/0x24 (`== 1` returns), then the cast and a 0x1000-byte sprintf buffer. Draft with
   `igDynamicCast`, then `python tools/fillprobe.py src/alchemy/alchemy_1DDC30.c vfunc54 LOG`.
2. `func_00219A80` (1DDC30), `func_0014AD20` (1169E0, only that body): same addRef/lui shape; draft, probe.
3. fillprobe on 1DDC30's 11 guarded NON_MATCHING bodies (1027D0's three show no CHANGE).
4. igVertexArrayHelper placeholders, findBinding (24), igHashedUserInfo 0x94 (35), igShaderData 0x54,
   bare `vfunc68__10igGeometryFib`, `vfunc64__10igGeometryFPC11igMatrix44f`, `vfunc58__17igCommonTraversalFP6igNode`.

## What worked
- Register puzzles: `bash build/dcast1/dump.sh UNIT MANGLED BLOCKS`, then
  `mwdump_read.py DUMP --function N --sim --k 25 --what renum:vA:vB --target vX=sY` names the renumbering that
  gives the target. Block-local names are numbered after outer ones; a variable shared by two branches is
  split into webs and the later web gets a new high number.
- If/return inline bodies give a store in each arm; a ternary gives one store after the join.

Avoid: compound shell commands with `$(...)`, loops or heredocs (the guard refuses them); write scripts with
the Write tool and run them by file name. Half-done: nothing uncommitted.
Scripts: `build/dcast1/` (dump.sh, sub.py, putnm.py, docs.py; blocks a1-a3, a3 exact).
