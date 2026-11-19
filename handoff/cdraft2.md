# cdraft2 hand-off (2026-11-20)

Open targets, in order:
1. game_32E630 `func_00331780` (AnimTrack slot 0x24): draft `build/cdraft2/f.txt` (67 diff, equiv WARN, not kept): the game calls `__muldi3` for the first `* 1000000000` and 2.3 expands it into shifts; see its row.
2. game_32E630 `func_00331340` (108), `func_00330E70` (124), `func_003320F0` (128), `func_00337D00` (128), `clip_load_data` (132): unwritten, row "`func_0032EF00`, ..." (loops, strings).
3. cdraft1's walls, one try each, not retried here: `msg_table_init`, `intnode_delete_tail`, `func_002AD130`, `trackball_add_quats`, `func_003D5830`; `clip_start`/`func_00331C80` (stack-slot `this`; `clip_start` also needs `RefArray::owner` typed as `igRef<igDataPumpInfo>` for `owner.instantiate(NULL)`).
4. Guarded: `func_002A89A0` (53 diff), `func_00331E40` (46 diff, switch layout). Not kept: `func_002F57F0` (behav_check HIT).

What worked: string literals in C resolve to the game's `D_` labels (`"Camera"`, `""`); an early `T *pathB = *b;` local for a load the game does before the first call; `x ? x : ""` and `cond ? 0x7FFFFFFF : atoi(...)` for the game's branch sense; for a constant split between GPRs and FPRs, a ternary `f32 d = c ? 2.0f : 1.0f` (constants of conditional arms stay in GPRs).
Avoid: a `default: return 1` order shuffle in switches (no effect); `cells[k++]` index counters (kept as a dead counter).

Ruling needed: `func_0032E6C0`'s empty `for` body with a comment naming the kept loop compare (codekept1 covers empty arms, not loops).

Rows to read: hard-functions rows for `func_00331780`, `func_002A89A0`, `func_00331E40`, `func_002F57F0`, and game_32E630's "`func_0032EF00`, ..." row.
Scripts: `build/cdraft2/` (t.sh, ins.py inserts a guarded body for a bare INCLUDE_ASM, lsasm.py lists asm-only functions by size, unguard.py, putbody.py).
