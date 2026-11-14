# rename45 hand-off

Base d801c4d4. One split and full build, byte-identical. Log: docs/matching-log.md `## rename45`.

Applied (symbol_addrs, headers marked `hand: rename45`):
- igObject 0x18/0x1C `bool (igObject* other)` (`...FP8igObject`); no override besides the base.
- igNode 0x78 `void (igGroup* group)` (`vfunc78__6igNodeFP7igGroup`, 28 vtables share it).
- igTransformSequence(1_5) 0xEC `void (int index, int channel, const igVec3f* in, const igVec3f* out)`.
- `__ct__9igArkCoreFv` (0x134F50); func_00134CD0 says `new igArkCore`.

Exact and bare: func_00160650, func_00160750 (alchemy_1169E0), igNode vfunc78 (alchemy_1DDC30).
Guarded: igTransformSequence1_5 vfuncEC (42 diff, hard-functions row "rename45").

Dropped:
- igMetaObject `_abstractProxy` as `igMetaObject* (*)()`: game_2AB7A0 (with stage.h's `void* proxy`),
  game_33D360 and game_340C20 use it as `void*`; needs a lane that may edit those game units.

Open targets, in order:
1. `_abstractProxy` typing with the game units and include/game/stage.h in scope.
2. igTransformSequence1_5 vfuncEC (row: the first inline `set`'s registers).
3. Carried from rename44: 0x109260 rename (alchemy_1027D0 weak-copy order), then igVertexArray2
   `instantiateVtable`.

Scripts: build/rename45/rename45.py (the batch), put.py, guard.py (R set), docs45.py;
blocks b1.txt (igNode vfunc78), b2.txt (func_00160650/750), b3.txt (vfuncEC).
