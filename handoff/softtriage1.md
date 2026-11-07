# softtriage1 hand-off

Verdicts are in `docs/soft-triage.md`: skip what it lists while the finding and the code stay.

## Done
- Group 1, loads and stores across a call: all four. `func_002D1800` fixed (read order).
- Group 2, provisional entries and one-sided indirect reads: all fine. Proposed reasons are in
  `handoff/softtriage1-gate-proposals.txt`.
- Group 3, stack counts: every function the group listed, `func_002AEA30` included.
- Group 4, narrow-parameter compares and `?loop` float compares: all read; no bug there.
- Today's units: everything but the `lost track` items listed below.

## What found bugs
Read these shapes first, in this order: `v0 at return`, then `store ... only in the original`
beside a non-loop store. Five of the six real differences came from them. `?alt` and `?loop`
"lost track" lines, stack addresses and leftover registers were never a bug here.

## Left, in order
1. `v0 at return` or stores only in one side: `func_0030F440`, `func_0030F7B0` (31 items),
   `func_00319980`, `func_0032D2F0`, `func_0032D1A0`, `func_0032E440` (struct copy in a loop,
   C read only), `func_0031D7E0` (does the constructor return `this`?), `func_003D4B80`,
   `func_003D4E10`.
2. Compares only in one side: `func_002E0310` (C read only), `func_002F8E10`, `func_00320430`,
   `func_00322AF0`, `func_002FAE70`, `func_002F6FB0`, `func_002F8190`, `func_003C2050`,
   `func_003C31E0`, `func_00373130`, `func_003731F0`, `func_00391510`, `func_00349300`.
3. Number formatters: `func_0030A380`, `func_0030A570`, `func_0030A800`, `func_0030A9E0`,
   `func_0030AC60` (`ret(__udivdi3) eq 0` only in the original; digit loop rotated?).
4. `?alt` arguments: `func_002D42D0`, `func_002D4DB0`, `func_002D5220`, `func_002F6E00`,
   `func_002F71B0`, `func_002F72B0`, `func_002F82B0`, `func_002F9B30`, `func_002B8350`,
   `func_002AF930`-style masks in `func_002ADF00`, `func_0036F750`, `func_0036FD50`,
   `func_003701D0`, `func_0031C6E0`, `func_00316EE0`, `func_00317000`.
5. Argument order at an indirect call: `func_00316710`, `func_003168A0`, `func_00316CA0`,
   `func_003646D0`, `func_00364ED0`.
6. Others: `func_002AC000`, `func_002AE340`, `func_002AE5A0`, `func_002B76A0`, `func_002B8BC0`,
   `func_002B8CA0`, `func_002B8DE0`, `func_002C1410`, `func_002C2840`, `func_002DFBE0`,
   `func_002E0C80`, `func_00309F50`, `func_00331F40`, `func_00361920`, `func_0037F1B0`,
   `func_003C17F0`, `func_003C2690`, `func_003C3030`, `func_003C3130`, `func_0032F440`,
   `init__23igPsx2ControllerManagerFP8igWindow`, `func_00367350` (lane fix3).

## Real differences not fixed
None known. Struct copies with an explicit `padNN` member write the padding, as
`func_002F8C10` did: worth a grep when a `*dst = *src` shows extra stores.

## Tools
`build/softtriage1/`: `view.py UNIT FUNC [c|a]`, `raw.py FUNC`, `ours.py UNIT FUNC`,
`items.py FILE REGEX`, `byunit.py FILE W UNITS` (skips the names in `done.txt`),
`chk.sh UNIT FUNC`. They are gitignored: copy them from this worktree or rewrite them.
