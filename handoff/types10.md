# types10 hand-off (2026-11-17)

Branch worktree-agent-types10. Details: docs/matching-log.md "## types10 (2026-11-17)".

Done: `func_00341CB0` returns `s32` in game_2CB350, game_2D2310, game_2D9980; `UnkTrack::unk20`
returns `s32` and `unk24` is `s32 (s32, u32, f32, f32, f32, f32)` in include/game/track.h (from
the slot targets in game_32E630); `func_00325B90` renamed `__dt__11UnkLightSetFv` and written as
`UnkLightSet::~UnkLightSet()` (exact, game_3239B0; class `operator delete` calls `func_0014F780`).

Open, in order:
1. `func_00341CB0` prototypes still `void` in game_309F50 (nearmiss3's unit) and game_35A5E0.
2. The local track views `UnkEntryTrack` in game_2C3500, game_39B9F0 and game_2D9980 could become
   `UnkTrack` from track.h now that the slots agree (check each unit's other slots first).
3. `func_002C26B0`: read docs/game-structs.md row "16-byte vector copied by" (types10 note): try
   a game vector class with a non-inline copy constructor defined in game_2BFB00, then
   `func_002C25C0`/`func_002D4DB0` with a by-value argument (rows in docs/hard-functions.md
   mentioning `func_002C26B0`).
4. Name references left: docs/function-index.md and docs/game-engine.md line ~639 still say
   `func_00325B90` (generated index / older handbook line).

Avoid: nothing new; ctor1's note on `extern "C"` mangled names in the defining unit holds.

Scripts: build/types10/chk.sh UNIT... (objdiff + full objects, score against report_start.json;
rebuild `build/expected/game/UNIT.o` after a rename), fz.py REPORT FUNC..., t10docs.py (docs edits).
