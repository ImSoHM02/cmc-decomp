# Declarations chain hand-off (sig33, 2026-11-10)

## Done
- sig32: `ScriptMarks D_004934C8` in shop.h; `const igVec4f D_00437420` in orient.h.
- sig33: `include/game/track.h` holds `UnkObjRef`, `UnkObjList`, `UnkRefArray`, `UnkBuffers`,
  `UnkTrack` (stage.h includes it); `UnkActor2::unkCC` is `UnkTrack *` in game_337FF0.

## Open, in order
1. func_00338D70 (game_337FF0, guarded, 2): read its row first (dump read-out: the tie goes
   to the load that is the actor's last use). Try a form where the request part works on its
   own pointer variable; else leave.
2. game_2D2310 still names `D_004934D0` (extern kept in shop.h): moving its users shifts the
   registers of guarded func_002D57F0 (98.16 -> 97.97). Retry when that function changes.
3. game_2AB7A0's `const UnkVec4 D_00437420`: needs func_002AEF30's `dir` and
   func_002B0BF0's second parameter as `igVec4f` (a body edit), then drop the local extern
   and include `game/orient.h`.
4. sig31 items: `D_00470B30` (`igThreadManager*` vs `UnkGfxManager*`; check 2AB7A0's slots
   against igThreadManager's vtable), game_32E630 `func_0015B640` third parameter (element
   count, not `igObject*`).
5. Split declarations from `decls.py <worktree> game`, most users first: `D_00486518`,
   `D_00486550` (UnkTimedObj in 2A7270, UnkFlagsObj in 2DF9B0/385700, u8 in 2CB350/2D2310:
   reconcile the struct first), `D_004866A8`, `D_00486810`, `D_004869B0`, `D_004869B8`.
6. `UnkTimedTrack`/`UnkAnimTrack`/`UnkTimeTarget` stay in game_32E630 (one user). stage.h's
   `class UnkEntryTrack` (entry 0xCC, game_35A5E0) is probably `UnkTrack`: check and merge.
7. game_2AB7A0 and game_35A5E0 still `typedef igRef<igObject> UnkObjRef;` (same as track.h):
   drop when they include it.
8. sig30 items 1-2 unchanged.

## What worked / avoid
- Check header moves with `nm -S` on build/objdiff objects (no duplicate-copy drop) and the
  build objects, before/after (build/sig33/symdump.py). A changed return type of an extern
  that returns an `igRef` renames the inline destructor copy (func_002AD910 in 32E630).
- Changing a global's spelling elsewhere in a unit can move registers of an unrelated guarded
  function in the same unit: run the gates after each unit.
- objdiff matches `SYM+off` relocations by address, so member spellings of split labels score
  the same.
- `ninja -j1`; one build or gates run at a time. No shell loops or heredocs (the guard).
- mwdump works on this compiler build (`python tools/mwdump.py src/... func --out F:/dcw/work/..`).
