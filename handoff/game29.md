# Hand-off: game29

Game units `game_32*`..`game_3D*` on the cpatch2 compiler (`2.3-991202-ra_sd-k25-ge-hl`).
Near-miss map: `build/tools-shared/venv/Scripts/python.exe tools/struct_diag.py --out build/LANE/diag
--report build/LANE/report.json`, then sort `index.tsv` by score. Every exact function of these units
is out of its guard except `func_003722A0`/`func_00372D30` (blocked, below).

## Candidates left, highest score first (rows in `docs/hard-functions.md`)
1. `func_00372060` (99.86, 3 FPR registers): row, `game_36EB00`.
2. `func_0037EDB0` (99.73) and `func_00326C60` (99.47): only `addu` operand order of `cells[x + z * w]`
   (game base first). `func_0036A610` is exact base-first with `s32` parameters; ours has `u16` loads.
   Next: an IR dump of both; a known-difference candidate if no source form gives it.
3. `func_003252B0` (99.67): loads 4, 8, C, 0. Struct copy, `igVec4f` temporary and member stores tried.
4. `func_00373660` (99.65), `func_00371E20`/`EB0` (`slt`, difference 1), `func_00371B20`/`CA0`: rows.
5. `func_0035F250`, `func_00384200`/`func_003842E0`, `func_00389CB0`, `func_0034A070`/`A210`,
   `func_00349090`, `func_0037D650`, `func_00359940`, `func_00349C20`, `func_003B9350`: register only.
6. `func_00378090` (99.05): float argument order at `func_00377E30` calls; same in 4 other callers,
   probably a compiler order (candidate). Default arguments tried (worse).
7. `func_0037AEF0` (98): colouring of the bit-field store; `code[pos++]` and `s32 op` tried.
8. `func_00343AF0` (`daddiu`), `func_003572C0`, `func_0036F370`, `func_0035A050`: structural, rows.

## Blocked
- `func_003722A0`, `func_00372D30`: exact, but they inline `func_00370A90`, whose own copy has known
  difference 10. Out of the guard the call is undefined ("small-data section exceeds 64KB").

## What worked
- `s32 value = (s8)global;` before a byte store gives the game's `lb` (accepted, game22 ruling):
  `func_00354F90`. Look for the same `(s8)` operand in other text-packet writers of `game_353BD0`.

## Avoid
- Rows marked parked for differences 8/9 are closed; don't re-probe them.
- `build/game29/fdiff.py UNIT FUNC -v` (game25's) is the quick per-function diff.
