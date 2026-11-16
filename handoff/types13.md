# types13 hand-off (2026-11-17)

Branch worktree-agent-types13. Details: docs/matching-log.md "## types13 (2026-11-17)".

Done: renames `__ct__12UnkPlacementFRC12UnkPlacement` (0x2F0080) and
`__ct__14UnkPlacementExFRC14UnkPlacementEx` (0x2EFEC0) applied, bodies still extern "C" on the
mangled names. `func_002C25C0(UnkBoard *, UnkWorldPos)` by value is exact (member-wise copy into a
local); callers pass a named `UnkWorldPos`: exact `func_003AAF40`, guarded `func_002D4DB0`,
`func_002CEAA0`, new guarded `func_002C24B0` (99.9%). `func_0036AA20` has one prototype in
include/game/board.h (`s32 tile`; `func_0038DE80` passes `(u8)id`).

Open, in order:
1. Rename (proposed-names.md, types13 rows) `func_002F00E0` -> `__ct__11UnkPlaceVecFRC11UnkPlaceVec`
   and `func_002F0010` -> `__ct__10UnkFloat12FRC10UnkFloat12`; then write UnkPlacement and
   UnkPlacementEx as classes with explicit member-initialiser copy constructors (scratch
   build/types13/pl3.c gives func_002F0080's bytes; needs a ruling, the game's are implicit), and
   drop game_2E7D50's `extern "C"` copy-constructor declaration.
2. `func_002C24B0`: stack slots of the target vector and the argument copy (hard-functions row).
3. `func_002CEAA0` stack slots (row in hard-functions.md).
4. gate_known.txt:136 (`func_002D4DB0` equiv fingerprint) needs 8526c3be96ef (same finding).

Avoid: implicit copy constructors (MWCC inlines them into the user, pl2.c); a `u8 tile` definition
of `func_0036AA20` (re-masks, 91.75%); passing a by-value parameter straight on in 25C0 (65%).

Scripts: build/types13/chk.sh UNIT..., fz.py REPORT FUNC..., docs13.py (done), x24.txt (try block).
