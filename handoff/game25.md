# Hand-off: game25 (after game25b)

`game_2D9980` and `game_385700` are C in `config/main.yaml`. Every function not exact is `INCLUDE_ASM` or a
`#ifdef NON_MATCHING` body; rows marked `open (game25)` and `open (game25b)` in `docs/hard-functions.md`.
Exact: 26 in `game_2D9980`, 31 in `game_385700`.

## Open targets, in order
1. `game_385700`, not written, by size: `func_00387B50` (needs `UnkBattleItem` 0x2 as `u16 level : 4, unk2_4 : 8`; check
   the users in `game_38C400` first), `func_00385730`, `func_00389E30`, `func_00388E20`, `func_003886C0`, `func_0038AC50`,
   `func_00389A30`, `func_00386D40`, `func_00386950`, `func_003875F0`, `func_003889F0`, `func_00386460`, `func_00389100`, `func_00385C50`.
2. `game_2D9980`, not written: `func_002DD020`, `func_002DC0A0`, `func_002DF6A0`, `func_002DB680`, `func_002DC660`,
   `func_002DBD90`, `func_002DE910` (member copy of the thread to and from `D_0048FD40`, calls `func_002DE070` between),
   `func_002DEE10`, `func_002DD660`, `func_002DA450`, `func_002DE070`, `func_002DB0F0`, `func_002D9B10`.
3. Near misses: `func_002DCDD0` 99.67, `func_00389CB0` 99.53, `func_002DE5B0` 99.44, `func_002DADA0` 99.20, `func_002DAB00` 97.

## What worked
- **Pointers typed from the load order.** `D_004934B8` as `u16 *`: the index loads before the base, by itself.
- **One object for neighbouring labels.** `D_00504090` as a struct repeats a load after a store (`func_002DAB00`).
- **`D_0048FDE0.items[expr].a && D_0048FDE0.items[expr].b`** with the expression written twice and no local:
  the address sum is shared and folded (`func_0038A0B0`). A pointer or index local adds lines.
- `switch` case order is the reverse of the compare chain, and bodies come in source order (`func_0038A4E0`, `func_0038A160`).
- `s32 id` with no re-mask when the game compares and stores straight from `lhu` (`func_00389040`).
- `s32 cur = byte; if (cur > 0)` for `blezl`; `s32 old = byte; ... (u8)old != byte` for `andi` before `beq` (`func_00387940`). **The second waits for a ruling.**
- Operands of a byte loaded before a `switch` go in a local (`u8 slot = op[1]`, `func_002DCDD0`).
- `3.141592f` for the game's pi, also promoted in double sums (`func_002D9980`).

## What to avoid
- Commands with a heredoc or a compound around `bash` or `python` are refused. Write files with Write, run them apart.
- Don't retry the order of locals for an s-register swap: `func_00389CB0`, `func_002DAB00` got nowhere.
- `it.sh UNIT /dev/null FUNC...` rebuilds and diffs without applying anything.

## Half-done work
- `handoff/game25-gate-proposals.txt`: game25b's proposed `gate_known` lines, one removal.
- The rows of `func_002DDAD0`, `func_002DDCF0` from game25 still stand; those two weren't touched.
