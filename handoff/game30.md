# Hand-off: game30

All game units (`src/game/`) on the cpatch4 compiler (`2.3-991202-ra_sd-k25-ge-hl-df-pl`).
Near-miss map: `build/tools-shared/venv/Scripts/python.exe tools/struct_diag.py --out build/LANE/diag
--report build/LANE/report.json`, then sort `index.tsv` by score (110 game functions at 97%+).
Quick per-function diff: `build/game30/fdiff.py UNIT FUNC -v` (game25's; it rebuilds the base object,
edit the `#ifdef NON_MATCHING` body in place and re-run). `tools/lane/try.sh` only replaces
`INCLUDE_ASM` lines, so it cannot score a body that is already under `NON_MATCHING` ("missing").

## Moved by cpatch4 (were kd21 or loop padding, now register only)
`func_002C1690` (done, linked), `func_003255E0` 99.34, `func_0038FBE0` 99.46, `func_00367350` 99.64,
`func_00341CB0` 99.35. Rows in `docs/hard-functions.md` say what game30 tried.

## Open targets, in order
1. The other `game_2BFB00` float rows (`func_002C0920`, `C1340`, `C1410`, `C1840`, `C2B50`): try
   game30's lever, the conversion into an `f32` local then `value /= K;` (kept `cvt.s.w` out of `$f12`).
   `func_002C21E0` was exact with `f32 angle = preset->angle; angle = 3.141592f * angle / 180.0f;`:
   a float local holding the load and then the result, when the game keeps both in one `$fN`.
2. `func_002DCDD0` (99.67), `func_0031C5A0` (99.75): not looked at yet.
3. `func_00367350`: `f1`/`f2` in the `value >= 9` branch only (constant shared across an inner `if`).
4. `func_003255E0`: only the first colour's registers; three spellings tried (row).
5. `func_0038FBE0`: parameter copy order; try the `UnkActor *` signature the callers use.
6. game29's list (`handoff/game29.md`) still stands for the rest.

## Avoid
- The `addu` operand-order family (`func_0030F5A0`/`F600`, `func_002DE5B0`, `func_00326C60`,
  `func_0037EDB0`): many spellings tried across lanes; only a dump can say more.
- `func_002E09D0`: `lui` register, dump already done (regs1).
