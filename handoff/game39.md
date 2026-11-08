# Hand-off: game39

New C for small `INCLUDE_ASM` game functions. 2 new exact, both unguarded: `func_003AD670`
(`game_3AC190`), `func_002C7A50` (`game_2C3500`). Seven loop functions put in as NON_MATCHING with
rows. Gates clean. Read `docs/matching-log.md` "## game39". Scripts in `build/game39/` (from
game38's `worker_tools/game38/`, paths set to game39): `small.sh`, `counts.sh`, `rows.sh`,
`putnm.py`, `dropnm.py`; `docs.py`/`eng.py` were one-off doc edits.

## What worked
- `rows.sh` on units no lane had worked, then `rows=0` only.
- Array walk with an entry pointer beside the index: `e = D_005053B0; for (i = 0; i < 32; i++, e++)`
  gave the game's registers (`func_003AD670`).
- A global struct written through `obj = &D_xxx` when the game keeps a base register: the absolute
  form can name a nearby symbol (`D_00486654+0x12`) and equiv_check WARNs.

## Avoid
- game38's Avoid list. Small loop functions: nearly all carry the game's `nop`s (kd4) or a table
  base + byte offset (kd3): `func_003D7310`/`7370`, `func_003324D0`/`32570`, `func_002AA8E0`/`950`,
  `func_002B6360` (double null test, keeps scanning after the hit; not written).
- `func_003B0DD0` (`game_3AC190`): struct or va-style frame around `func_003B0460`; not written.
- `func_003D7420`: dot product (kd2).
- Never type `python -`: game39 did once by mistake and had to kill the process.

## Open targets, in order
1. `func_002B5E80` (10 diffs, registers only; row has the next step).
2. game38's list: `func_002B1F30`, `func_002AA810`, `game_2FC0B0` 28-word functions,
   `func_002C36D0`/`func_002C7360`, `game_2A7270` `func_002AABC0`, `func_002AAC30`,
   `game_2B2C00` `func_002B4A40`, `func_002B6520`, `func_002B7580`.
3. `game_300F70` rows=0: `func_00305AD0`, `func_003061A0`, `func_00306350`, `func_003063C0`,
   `func_00306430` (list walk calling `func_0031D990`).

## Rows to read
`docs/hard-functions.md`: `func_002B5E80`, `func_003D7310`, `func_003324D0`, `func_002AA8E0`.
