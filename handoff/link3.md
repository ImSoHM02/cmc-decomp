# link3 hand-off

Lane: link the bare Alchemy template and inline copies (objdiff 100%, `INCLUDE_ASM`) from C.
Bare count 42 -> 42; nothing linked, no source changed.

What was done:
- Per unit (1169E0, 1911B0, 1DDC30, 1027D0), every bare copy's line deleted in one batch, the
  object compiled alone, predecessors compared with `build/link3/pred.py OLD NEW LIST` on two
  `textorder.py` listings. Every copy's predecessor differs from the original's, so none can land.
- One log line per copy with its cause: docs/matching-log.md "## link3".

Causes, by group:
1. Dead-stripped users (1169E0 5, 1DDC30 13 of 16, 1027D0 5): the original emits the copy right
   before a class block whose `instantiateFromPool` is missing (or after a class with one surviving
   function). Some have no caller in their unit at all. The user was a function the linker
   stripped; `tools/cc.py dead_strip()` would strip it too, but writing it is invented code:
   needs an orchestrator ruling before any lane tries it.
2. Users still assembly: 1911B0 0x1928D0 (`instantiateVtable__14igVertexArray2Fv`), 0x1ADB10
   (guarded vfuncEC); 1DDC30 TextureState/AlphaState/PixelPipelineMode (`func_002211F0`,
   `func_002218E0`).
3. 1027D0 `vfunc44<igObject*>` 0x10FC20: our out-of-line `igObjectList::vfunc34` (the original
   has it in the inline-virtual tail) emits the mid-unit copy after itself (order3).
4. 1027D0 tail: asm after the tail in the original (0x1165F0-0x116960) comes before ours;
   `func_00116490` (extern "C" binary search) is a template member inside the original tail;
   `igTObjectList` instance order follows our alphabetical includes.

Avoid: a user-declared inline destructor before `instantiateVtable` (tried on igGeometryAttr1_5:
copies don't move).

Next: a ruling on group 1; group 2 waits for those functions in C; 3 and 4 need header work
(igObjectList.h vfunc34 in class, func_00116490 as a template member: a rename).
Scripts (gitignored): build/link3/ (unlink.py, where.py, textorder.py, pred.py, rep.sh, lost.py).
