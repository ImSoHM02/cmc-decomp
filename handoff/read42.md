# read42 hand-off: naming game_3239B0
Rows: `config/renames.tsv` block `# read42, 2026-11-20` (52 functions, `g_effect_list`, types `EffectList`,
`BoardMarker`, `CellPos`). Stage lights use `stage_light_*`/`stage_lights_*`: `light_*` (game_31DE60) and
`lightset_*` (game_32E630) are taken.
Left unnamed, in order:
- `func_00326210` is rowed from the m2c draft only: check the comment against the asm when it is decompiled.
- Board-marker movers `func_003270B0`, `func_00327370`, `func_00328FD0`, `func_00329340` (per frame from game_frame);
  `func_0032A8F0`, `func_0032ACF0` are rowed from their callers only (load steps); read the asm to confirm.
  `func_00328AE0` is fold5's.
- `func_00325090`, `func_003250A0`, `func_003250B0` are empty: name them by their callers' roles later.
Proposals (not rowed):
- `UnkLightSet` (this unit) -> `StageLightSet`: in the mangled `__ct__11UnkLightSetFv`/`__dt__11UnkLightSetFv`, and
  game_31DE60/game_32E630 have other `UnkLightSet`s, so unit-scoped rows plus symbol renames. `UnkEffect` -> `Effect`
  likewise (`__ct__9UnkEffectFi`).
- `UnkEffect` is 0x403C bytes: func_00324990 allocates 0x403C and writes bytes 0x4034-0x4037 (the struct stops at 0x4034).
- Fields renamed in this unit's `UnkLightSet`: 0x204 `root`, 0x208 `lighting`, 0x20C `stateSet`.
- `D_00437308` is the default light direction (negated in func_003250C0); `D_004FE940/944/948` are
  `g_board_markers` + 0x30..0x38 (game1 ruling: fold into BoardMarker when the data is split).
