# game64 chain hand-off (after game97; volume in game code, compiler cpatch9)

Candidate list: `labels.py` has run dry; pick by hand (grep a unit's asm for a global the done
neighbours use). Scripts: `build/game96/guard.py` (`guard.py UNIT BLOCKS` puts a non-exact block
in guarded) and `row.py ROWFILE` (a row before Fakematches), copied into `build/game97/`. Write
blocks and scripts with the Write tool; `tools/lane/try.sh` scores one block file per run.

Done by game97 (build byte-identical):
- `UnkCardFile` is in `cardman.h` with `UnkSaveSum` and `UnkCardRecord`: records start at 0x8
  (3 x 0x2868 = the 0x7940 buffer) and are saved battle states; the 0xFF byte is `round` (0x14F).
- Exact and unguarded: `func_002F4A00`, `func_002F4B70` (game_2E7D50; the latter was a 46-diff row).
- `func_002F3010`: one more layout try (60, worse); row updated with the asm shape.

Not done: the `UnkActor2::unkCC` retype (cleanup 2). game_32E630's clip is `class UnkTrack :
public UnkRefArray` (buffers at 0x54, `color[4]` at 0x40, so 0x43 is `color[3]`), defined only in
game_32E630.c. game_337FF0 gets `UnkRefArray` from `stage.h`, whose version differs (`void *data`,
`igRef<UnkObjList> owner` against game_32E630's `UnkObjRef *data`, `UnkObjRef owner`). The retype
needs one shared header for `UnkRefArray`/`UnkBuffers`/`UnkTrack` first, and a check that declaring
UnkTrack's virtuals in game_337FF0 emits no vtable there.

What worked
- A record-kind `switch` with its own `return 0x81;` per case (`li v0` in each branch slot).
- Register order: compute the value from `D_0048FD40.code[D_0048FD40.pos]` first and declare
  the `op` pointer after it (`D_004FDFD0` then lands in `a3`, the operand byte in `t0`).
- Earlier: card-error `switch`es (`case 0: case 2: case 11: return 1;`, `case 6:` into `default:`),
  shared case labels where a jump table repeats an entry.

Avoid: `func_003ABB80`, `func_002B8150`, `func_002A9BB0`, `func_003060A0`, `func_003B8C70`,
`func_00306210`, `func_0033FAA0`, `func_002F5560`, `func_002F28F0`, `func_002A9900`,
`func_002A96B0`, `func_002A97E0`, `func_0033A910`, `func_002AA630`.

Open, in order
1. `func_002F3DA0`: guarded at 88 diffs (block in `build/game97/b3da0.txt`); the layout is
   right (step 5's error test is `switch (error) { case 0: ... default: ... }`), only step 5's
   address forms are left: move `UnkSave` into `cardman.h` first (its row). `func_003D4CF0` is
   called with the record's address though game_3D3290 declares it `(void)`. Then
   `func_002F4370`, `func_002F3180` (776 lines).
2. The `unkCC` retype above (needs the shared header).
3. `func_00338D70` (2 diffs: where `i = 0` sits), `func_002F3010` (its row's next step).
4. `func_00338C80` (1 diff), then the `func_00393A40` and `func_003BAAB0` rows.

Rows to read: `docs/hard-functions.md`, the game95-game97 rows (end of the main table).
