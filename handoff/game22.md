# Hand-off: game22

Both `game_353BD0` and `game_34A070` are C in `config/main.yaml`. Every function not exact is `INCLUDE_ASM` or a
`#ifdef NON_MATCHING` body; rows marked `open (game22)` in `docs/hard-functions.md`. Exact: 37 and 35.

## Open targets, in order
1. `game_34A070` no loop, not written: `func_0034D630`, `func_0034DD40`, `func_003500B0`, `func_00350380`,
   `func_003506F0`, `func_00352C20`, `func_00353810`, `func_00351630`, then `func_0034B050`, `func_0034B490`.
2. `game_353BD0` no loop, not written: `func_00358790` (card preview with a local actor, draft is close),
   `func_00353ED0`, `func_00359380`, `func_00355E80`, `func_003563C0`, `func_00355070`, `func_00354A60`.
3. Loops, one pass and a row: `func_00358010`, `func_00358AF0`, `func_00357A50`, `func_003555E0`, `func_00355970`.
4. Near misses: `func_0034A070`, `func_0034A210` (99.5%, colouring), `func_0035A050` (98%).

## What worked
- Whole batches, then only differing lines: `build/game22/it.sh UNIT FRAG FUNC...`, `q.py`, `fdiff.py`.
- `pkt->data[pkt->writePos++] = x;` writes every byte, inline; the tail merges come by themselves.
- **`s32 x = D_byte;`** gives `slti` where a `u8`/`u16` gives `sltiu`: known difference 1 is often reachable
  (`func_0034C400`, `func_0034FF70`, `func_003575E0`, `func_0034DC10`, `func_0034C2E0`). Pass `(u16)x` when the game masks.
- `s32 x = (u16)f();` drops a re-mask (`func_0034A3B0`, `func_0034C2E0`).
- `s32 code = (s8)v; ... = code - K;` gives `lb` before a byte store (`func_00353BD0`, `func_0034F110`); waits for a ruling.
- An actor pointer local stops the `+0x130` folding into `%lo`: `UnkActor *actor = &D_004FEA30[i];`.
- `li v0, 1` in both arms: two `return 1;` (`func_0034F850`). `beq 3; li 2; beq; b` is a `switch` (`func_0034FFD0`).
- A base taken first: `u8 *name = D_00490680;` as the first local (`func_0034C2E0`).
- Odd `&D_0048FDE0 + i * 0x54 + 0x8A0`: spell it that way (`func_00353DC0`).

## What to avoid
- `python` without the venv can't run the gates' checkers (`rabbitizer`): use `build/tools-shared/venv/Scripts/python.exe`.
- `$VAR` as a command, or `for` loops around `bash`, are refused by the harness. Plain, separate commands.
- Drafts drop `a0` when it passes through (`func_0030A2E0(0x1E)` means `pkt`), and show leftover `a2`, `a3` as extra arguments.

## Half-done work
- `UnkCardStats` and `UnkShopStats`/`D_004934B4` are local copies in both units, `UnkCardStats` also in `game_2E1850`:
  for a types lane. `D_004934xx` (shop or menu state) wants a one-object view.
- `handoff/game22-gate-proposals.txt`: 6 lines; the gates fail on exactly these until they are in `config/gate_known.txt`.
