# read7 hand-off (naming game_31DE60, 2026-11-20)
Done: a comment on every function of game_31DE60; 56 function, 2 data and 2 type rows
(UnkDrawState -> DrawCommand, UnkFogSet -> FogSet) under `# read7, 2026-11-20` in renames.tsv.
Fields renamed: UnkLight rect/list/pass, UnkDrawState firstVertex/primCount, fogset.h
fogNear/fogFar (uses in game_378090 updated).
Left, in order:
1. `func_0031F1A0` (asm): sets up and shows units for script op 415E10_9 from D_00416AE0;
   read its m2c draft and its caller func_002E34A0 (game_2E2C60).
2. `func_003213D0`, `func_00321450`, `func_00321460`: igRef destructor/constructors, see
   proposed-names rows 551-553 for the mangled forms.
3. `func_00321C30`/`C90`/`D60` are named by mode number; what traversal modes 0-2 do is open.
Proposals for other headers:
- layer2d.h UnkUnitBlock -> `UnitWave`, x -> span, y -> amplitude, value -> phase.
- `UnkScene` (g_scene) -> `Scene`, but game_32E630 has an unrelated `UnkScene` (prev/next at
  0x124), so rename per unit; `UnkLight` here -> `ScreenLight` (game_33D360's differs).
- UnkSprite 0x08 is set to 318.0 (the light quads' z), not confirmed in func_003230F0.
Scripts: `build/read7/addcomments.py`, `build/read7/checkfree.py`.
