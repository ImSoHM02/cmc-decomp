# gamebig8 hand-off (2026-11-14)

Chain: the game's untried 256-600-instruction functions that `nopscan.py` finds clean of
difference 33. Read `docs/matching-log.md` "## gamebig8". Scripts in `build/gamebig8/` (gamemid1's
set, `R` set): `t.sh game/UNIT TAG`, `guard.py UNIT TAG FUNC ANCHOR [bare]`, `nopscan.py`, `row.py`,
`genreg.py` (writes a call-list body from a function's `jal`s), `docs_gb8.py`.

Done: game_2B2C00 `func_002B6590` (bare, exact; 177 `registerClass` calls).
game_3B1960 `func_003B1B10` guarded, 77 lines, known difference 24 (row in docs/hard-functions.md);
the rest of the body is exact, so leave it unless a 2.3 lever for difference 24 turns up.

What worked: a braced `extern "C" { void registerClass__NNClassFv(void); ... }` prototype block
for runs of class registrations; `u16` unit fields where the game reads `lhu` and tests `blez`.

Open targets, in order (nopscan-clean, no rows):
1. game_2BB7A0 `func_002BE740` (268): `D_005033B8` rows of 0x118 bytes (35 8-byte entries) indexed
   by `D_004877F0->current` and op[0]; stores are whole `((u64)(u32)r << 32) | 0xFFFFFFFF` after a
   zero-extend mask; reads are `ld` then the high or low 32 bits. Try a two-field `u64 : 32`
   bit-field struct assigned whole from a local, and a plain `u64` with shifts.
   Fall-through step switch on `D_0048FD90` (cases 0..3; step++ then `limit >= step` test).
2. game_337FF0 `func_00339940` (308): igRef smart pointers and dynamic casts.
3. game_341B00 `func_003471F0` (460): no m2c draft. Four `Actor_cardRecordId` reads, then per arm
   a run of `id == N` compares in descending id order (looks like `||` chains, not a switch).
4. game_2C3500 `func_002C3740` (336): two fall-through step switches; many unknown prototypes
   (`func_002AD190`, `func_002ADF00`, `func_002B17D0`, `func_002B1EF0`); read game_2AB7A0's.
Avoid: everything gamemid1/3/4 list; difference 33 (run nopscan first); difference 24 bodies.
