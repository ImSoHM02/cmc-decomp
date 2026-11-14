# rename49 hand-off

Base ebdccd6c. Batch split and full build byte-identical. Log: docs/matching-log.md `## rename49`.

Applied:
- `func_00321470` -> `__dt__8UnkSceneFv` (game_31DE60, guarded body unchanged, now that name).
- `func_00227E90` -> `__dt__17igRef<9igAttrSet>Fv` (alchemy_1DDC30; INCLUDE_ASM keeps the
  `func_00227E90` file name, split.py names `<` symbols by address).
- `func_00341B00` -> `__dt__10UnkIntNodeFv` (game_341B00 `struct UnkIntNode` has `~UnkIntNode()`
  and an inline `operator delete`; other units call the extern "C" mangled name).
- game_378090 `UnkFade` and game_2CB350 `UnkView` are `UnkFogSet`; igFogAttr has a hand inline
  `setRange(near, far)` (needs a ruling: direct stores are 31 bytes off in func_00379400).

Open targets, in order:
1. UnkScene's constructor `__ct__8UnkSceneFv` (624 instructions, m2c draft
   m2c/game/game_31DE60/func_00320A10.c). In the same batch rename the three game copies
   `func_003213D0` -> `__dt__15igRef<7UnkAttr>Fv`, `func_00321450` -> `__ct__15igRef<7UnkAttr>Fv`,
   `func_00321460` -> `__ct__17igRef<9igAttrSet>Fv` and delete their extern "C" bodies: our C emits
   them only after a C constructor (reverse first-use order: dtor<UnkAttr>, ctor<UnkAttr>,
   ctor<igAttrSet>; the igAttrSet dtor copy is dropped for alchemy's). Doing the rename without
   the body loses three exact functions, so put the body first in try.sh, then the batch.
2. UnkScene's destructor as `UnkScene::~UnkScene()` once the class has its members' types.
3. `UnkIntNode::~UnkIntNode()` guarded at 2 (dsll32 scheduler tie; reversed stores 3). Row
   `__dt__10UnkIntNodeFv` in hard-functions.md: next a scheduler dump.

Scripts: build/rename49/b1.py (batch), b2.py (UnkFogSet fold), b4.py (UnkIntNode class), b5.py
(setRange), b7.py (guarded body), docs49.py; blocks b3.txt, b6.txt (tried).
