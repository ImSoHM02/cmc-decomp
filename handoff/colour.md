# Hand-off: colour (after colour5)

Done in colour5 (bare, full build OK): `func_0010F4F0` (alchemy_1027D0, 1448 bytes) with typed
`findSorted(T*)`/`insertSorted(T*)` on `igTObjectList<T>` (include/alchemy/igObjectList.h).
Row moved to docs/hard-functions-done.md. New note in docs/matching-notes.md 3.0b52: stack slots of
inline parameter copies are fixed at code selection in inline-depth order (depth 1 first).

Open targets, in order:
1. igSkeleton `vfunc54` (alchemy_1DDC30, 13 diff): not reached. Dump first.
2. `func_00189B90`, `func_00188020` (alchemy_1169E0, 4 each), igPsx2VisualContext `vfunc20`
   (alchemy_1911B0, 10): not reached; only a real C-level cause counts (ruling colour2).
3. igVertexArray2Helper `vfuncAC` (alchemy_1911B0, 4): the size and list loads tie in the
   pre-allocation scheduler (height 19); the tie goes to the load code selection emitted first
   (size, because the offset is the deeper operand and `floats` is copy-propagated). Needs the list
   pointer emitted before the offset. An earlier offset statement makes it worse (6).
4. `func_0020AD20` (alchemy_1DDC30, 26): pop block fixable by numbering the manager among the named
   locals (`--sim --what renum:v61:v54`); push block needs stack/count swapped (no single
   renumbering). Helpers with a named manager local are copy-propagated (30). See its row.

What worked
- `tools/mwdump.py SRC FUNC --out F:/dcw/work/<lane>/dN`, then `tools/mwdump_read.py DIR --class GPR`,
  `--sim --target vA=sX,...` (lists single renumberings), `--sim --what swap:vA:vB`, `--sched`.
- Stack slot order puzzles: read the after-code-selection stage (`-0xN(0x...)` offsets per var);
  a wrapper level moves a copy later in the frame. Module-local helpers prove it cheaply; then put
  the wrapper where it is natural (an inline member of the template).

Scripts (build/colour5/): mkb.py UNIT NAME OUT [OLD NEW].. (guarded region to #nm block with text
edits), mk1.py (the same for func_0010F4F0), putbare.py, mvrow.py (R set to this worktree).
Rows: docs/hard-functions.md func_0020AD20, vfuncAC__20igVertexArray2HelperFii, vfunc54 (igSkeleton),
func_00188020, func_00189B90, vfunc20__19igPsx2VisualContextFi.
