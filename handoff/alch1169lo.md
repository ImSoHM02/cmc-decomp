# alch1169lo chain hand-off (alchemy_1169E0; after alch442)
Scripts: `build/alch442/` (alch440's ap1.py, cands_range.py, row440.py; apg.py puts a block in
guarded around its INCLUDE_ASM; docs442.py appends doc text). ap1.py copies everything after its
`//== NAME` marker to the end of the file: apply one-block files only. One try ~60-90 s under
`nice -n 19`; two functions per try file is fine. The full build takes several minutes on two cores.
Scope (orchestrator): this chain keeps 0x150000-0x190000; the lower half (0x116000-0x150000) is
alch444's.

Done in alch442 (matching-log "## alch442")
- Exact, bare, first try each: igNamedPoolTable slot 0x84 `func_00154920` (332 bytes; slot 0x70
  is now `int vfunc70(const char* name)`), `func_0015B730` (igMemoryRefMetaField alignment-type
  setter, 336), `func_00163AB0` (igObjectStringMap clear, 344).
- Guarded: `func_00170FC0` (784 bytes, 174 diff lines; row). Its bad-chunk exits jump into the
  print after the loop past the `chunk == end || done` test: `goto bad` gets 145 (refused by the
  rules), `break` 174. Registers off too (params in s3-s0 in the target).
- What worked: copy a matched twin elsewhere in the tree (igResource alignment-name writer at
  the IGB writer; igInterfaceManager::removeAllDevices for list clears), C89 declarations in
  register order, `x.instantiate(func_00160E30(owner))` for a NULL igRef member.

Open targets, in order
1. The 80-96 group of `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 80 300`:
   func_00161DD0 (igObjectList remove-all of one object: the first inline search's index register
   a2 is never set, read the asm first), func_00167D90, func_00186460, igPsx2Thread
   vfuncA8/vfuncAC, func_00169BB0, func_0016C8F0, igPsx2File vfunc90, igArenaMemoryPool
   vfunc15C, func_00183430, igMallocMemoryPool vfunc144, func_001893F0, then the 96s.
2. `func_00158190` (row, 3 lines) and igMediaFile `vfunc54`'s row.
3. `func_00170FC0` (row): a goto-free shape for the shared bad-chunk print.
Skip: `__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130,
igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810, func_00156F10; every function with a
hard-functions row unless named above.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files.
