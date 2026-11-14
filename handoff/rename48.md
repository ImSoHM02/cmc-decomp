# rename48 hand-off

Base 5e02b04c. Batch split and full build byte-identical. Log: docs/matching-log.md `## rename48`.

Applied:
- `func_00320A10` -> `__ct__8UnkSceneFv` (game_31DE60; `UnkScene();` in the unit's struct).
- `func_00379030` -> `__ct__9UnkFogSetFv`, `func_003791A0` -> `__dt__9UnkFogSetFv` (game_378090).
- New `include/game/fogset.h`: class `UnkFogSet` (D_005040E8, 0x28 bytes): igRef set/fog/state,
  then the fade colour, position and flags.

Exact and bare: UnkFogSet constructor (356 B) and destructor (448 B).
Lever: `func_00161B00(set->_attributes, fog._ptr)`; passing the igRef (`fog`) loads a1 first
(8 diff). A braced `extern "C" { }` prototype follows each body (emission order).

Open targets, in order:
1. Rename batch: `func_00321470` -> `__dt__8UnkSceneFv`; the out-of-line igRef copies
   `func_00321450`/`func_00321460`/`func_003213D0`/`func_00227E90` (docs/proposed-names.md rows
   rename48; ruling ivt1 for weak copies; mind the splitter's `<` file-name limit, rename42).
2. Then UnkScene's constructor body (hard-functions row `__ct__8UnkSceneFv`).
3. Merge game_378090's `UnkFade` and game_2CB350's `UnkView` into `UnkFogSet` (users must stay
   exact: `fade->node->setPos` becomes the fog's `_nearVal`/`_farVal`).

Scripts: build/rename48/b1.py (batch), b5.py (prototype), docs48.py; blocks b3.txt (tried),
b4.txt (put).
