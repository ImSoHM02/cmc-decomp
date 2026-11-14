# gamemid4 hand-off (2026-11-14)

Chain: the game's untried 100-256-instruction functions, screened for difference 33.
Units game_2C3500, game_373860, game_2CB350, game_38C400, game_32E630, game_3D6B00, game_341B00,
game_38B320, game_35A5E0, game_3654B0: `nopscan.py` flags every band function in them except
`func_002CC570` (game_2CB350) and `func_0036DA40` (game_3654B0, on gamefresh_units' skip list).
These units have nothing left in the band for a nopscan-clean lane.

Open targets, in order:
1. game_2CB350 `func_002CC570` (guarded, row in `docs/hard-functions.md`): 5 diff lines, `end` of case 2
   in v0 where the game has a1, and the `or` operands of `i << 24` and the group swapped. Body is
   `build/gamemid4/c16.txt` in the lane (the committed one). Next: `tools/mwdump.py` + `--sim` on it;
   the game seems to schedule the group's `zext` before the `subu` before allocation.
2. The other band units (gamemid2/3's lists, game_2D9980's `func_002DE910`, see `handoff/gamemid.md`).

Worked here: the script state as `D_0048FD40.regs[k].w` / `.step` / `.pos` (relocations come out as the
split names D_0048FDB4.. anyway); `s32` locals for `lbu` bytes passed to `u16` parameters (andi 0xFFFF
at the call); the shared `return 0x80` after the if/else for the game's block order;
`if (0 < n) do ... while (...)` for a `slt at, zero` loop guard (a `for` gave a `b` to the test; ruling
asked); re-reading `regs[1].w` instead of an `i` local fixed the index's registers.
Avoid: a `u8` group (andi 0xFF at the call), a block-local `u8` copy of it (one instruction more),
`(x << 16) & 0xFF0000` (not folded).
Mistake to avoid: `git checkout` of the unit drops the lane's struct edits; copy the source aside first.
