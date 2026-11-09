# sig31 hand-off (signature lane, from 28b9918)

## Done
- `D_00470AA0`: one `extern "C" igMemoryPool*` in `include/alchemy/igMemoryPool.h`; 317E20
  `UnkSlotSet::fallback` is `igMemoryPool*`; 32E630's `func_0015B640` last parameter is
  `igMemoryPool* pool`.
- `D_00470910`: one `extern "C" igResource*` in `include/alchemy/igResource.h`, with three inline
  pool setters (set{Temporary,Data,Object}MemoryPool) replacing 317E20's `UnkPoolHolder`.
  Ruling wanted on the setters (see matching-log "## sig31").
- `D_00470C80`: one `extern "C" int` in `include/alchemy/igPsx2Media.h`.

## Open, in order
1. `D_00437420`: 2AB7A0 `const UnkVec4`, 32B1C0 `f32`, 373860 `const igVec4f`. Check each use;
   probably `const igVec4f` (16 bytes) in a game header.
2. `D_00470B30`: 1169E0 `igThreadManager*`, 2AB7A0 `UnkGfxManager*`; check 2AB7A0's slot uses
   against igThreadManager's vtable before unifying.
3. 32E630's `func_0015B640` third parameter is an element count in the body (a3 multiplied by
   the field size), declared `igObject* object`; the caller passes `unk58()`/`unk5C()` results.
4. Other split declarations from `decls.py` (worktree path as argv[1]), most users first:
   `D_00486518`, `D_00486550`, `D_004866A8`, `D_00486810`, `D_004869B0`, `D_004869B8`.
5. sig30 items 1-2 (D_0047C420 ruling, igArenaMemoryPool 0x188/0x18C) unchanged.

## Avoid
- Assigning `igRef` members of a global object directly where the original inlines a setter:
  `igRef::operator=` addresses the member and adds instructions. objdiff did not flag it; the
  full-build hash did. `build/sig31/mapshift.py` finds the first shifted symbol in main.map.
- Shell loops and heredocs (the guard).

## Scripts (build/sig31/)
- apply1..5.py, symsize.py, mapshift.py, quickscore.sh (objdiff report + score without the hash).
