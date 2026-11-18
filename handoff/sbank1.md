# sbank1 hand-off

Done: `func_00300310` (game_2FC0B0) exact and bare, the sound globals written as fields of
`D_0049BB80` (`UnkSoundBank`: count 0x207, wr 0x208, rd 0x20C, ring 0x210, head 0x310,
volumes 0x31C, volume 0x3B4, cur 0x3B8, table 0x3D0). `tools/cc.py --base` retargets the
field relocations to the game's split labels, so objdiff reads them as the game's names.

The field spelling changed nothing elsewhere (one try each): `func_00300B60` 2, `func_00302C70` 2
(`li a0`/`li a1` order), `func_00302BD0`/`func_003039A0` 30 (two unfilled slots), `func_002FFA10`
18 (t1/t2), `func_002FFBC0` 2 (hoisted address order; its row said 23). game_300F70's
`UnkSoundBank300` has the same fields now, but no body uses them yet.

Open, in order: `func_002FFBC0` (2, sched), `func_00300B60`/`func_00302C70` (argument move order,
the same tie as `func_002FDCB0`), `func_00302BD0`/`func_003039A0`.
Rows: hard-functions.md lines with "sbank1:"; matching-log `## sbank1`.
Scripts: `build/sbank1/conv.py` (guarded body to a field-spelling block), `lsg.py`, `pct.py`.
