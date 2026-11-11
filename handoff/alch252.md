# alch252 chain hand-off (after rename25)
Scripts: `build/rename25/` (rn25.py the batch; apply.py, guard.py, sh.py with R set; mv3.py;
blocks t1-t3). Other copied scripts still carry alch298's or rename23's worktree path in `R`:
set it with the Edit tool, one file at a time (a sed with a computed path was refused).

Done in rename25 (batch, one re-split, byte-identical): igCallStackTracer 0x60
`igResult (unsigned int key, char* name, char* buffer, int size)` and 0x64
`igResult (unsigned int key, char* symbol, int symbolSize, int* line, char* file, int fileSize, int* x)`
(no overrides but igPsx2CallStackTracer inheriting), igEventTracker 0xA8 `igResult (const char*)`,
igIGBFile 0x80 returns int.
Dropped: `igGroup();` in igGroup.h. With an out-of-line declared ctor every derived C ctor in
1DDC30 calls `__ct__7igGroupFv` instead of inlining it, and the weak
`__ct__22igRef<13igVertexArray>Fv` is no longer emitted (link fails). igGroup's ctor must stay
implicit or inline; the out-of-line copy at 0x1E6E60 is a compiler-emitted one: find the caller
that makes MWCC emit it (as with the other template/inline stubs) instead of declaring it.
Exact and bare: igCallStackTracer::vfunc60, ::vfunc64 (slot 0x64 call compared straight with
`== D_0042B270`). Not exact: func_0020CB10 (8 diff), func_0020BA80 (9 diff), blocks t6.txt.
func_00136720 written (t3.txt), not scored: it needs igNamedPoolTable (D_00470AC8, slot 0xD4)
complete above it; mv3.py moves the class (declarations only, precedent alch298), then try t3.

Next rename batch (evidence read in rename25, not applied):
- igFile 0x84 `int putc(int c)` and 0x8C `int puts(const char* s)`: overrides igMediaFile,
  igPsx2File, igMemoryFile (matched C, both return -1 and ignore the argument).
- igDirEntry 0x94 `void (igIGBFile* file)`: igDirEntry's matched body is empty; igMemoryDirEntry's
  override uses a1 (the file). Unblocks igIGBFile::vfunc80 (loop over func_0013B450(this, i)).
- igThread 0x94 takes ONE argument: a0 is the hidden igResult, a1 this (slot 0x78 = running test
  on this), a2 `unsigned int stackSize` (D_0042B278 when running or not 16-aligned, then
  `_stackSize`, `_userStack`, `_stack`); `igResult vfunc94(unsigned int stackSize)`, igPsx2Thread
  inherits.
- igRef<T> dtors: no caller names T. All but func_00227E90 are referenced only from `.pdr`;
  func_00227E90 is passed to `__destroy_arr` in game_31DE60.c (`scene->attrSets`, so
  probably `__dt__17igRef<9igAttrSet>Fv`), whose C declaration can't name a `<>` symbol: needs
  a ruling on how game C code refers to it.
- vtable ctors func_00185920/func_00185940 (vtable D_0045E850) and func_0018AC00/func_0018AC40
  (D_0045E430, the same slots 0x0C..) and func_0013F440 (D_00461C28 stored at 0x0, 0x4, 0x8):
  the vtables are unnamed and not igObject-derived; find the classes first.

Open targets, in order
1. The renames above, then their bodies (putc/puts, igThread vfunc94, igIGBFile vfunc80).
2. func_00208650 (1DDC30): a group-like node with a bit mask at 0x20 (`_data` at 0x10) over
   `_childList`; returns 2 when func_0022EA60 does, 0 on 1: find its class (not an igGroup
   subclass header with that field).
3. func_00204AB0/func_00204CE0, func_00209660, func_0020BA80, func_00219930 (hand-off alch298 list).
Skip: as alch298's hand-off (git show 1d25e610:handoff/alch252.md).
