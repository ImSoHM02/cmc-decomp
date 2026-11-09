# game56 hand-off (game54's targets)

Base 3a126d8. Gates: 4/4, 0 WARN/HIT, 4 better (1 now 100%), 0 worse, 7910 -> 7911.

Done (exact, unguarded): func_002BFB00 (`u16 time`, `u16 mode` declared before `u32 parts`;
`!time`; `UnkCamState *saved = &D_004877F8->saved;` in the `& 2` arm gives the 0x234 + 0x74
address; the unit's func_002B0870 prototype takes `u16 mode`, whose callee reads it as int).
Raised, still guarded: func_0035DFA0 18 -> 10 diffs (parent through the accepted `Stage_entry`
helper, declared first; the floats now match), func_00331140 115 -> 50 (joined null checks,
`time <= unk80` arm first).

Waiting for a ruling: func_003B43A0 is EXACT with `s32 index = (u8)func_0032E310(...)` and
`regs[3].w = (u8)index;` (a value no-op cast on the masked s32). Not committed; if ruled
acceptable, put it in and unguard.

Open, in order (rows carry "game56"):
1. func_003C2690 / func_003C3030 (2 diffs): code selection evaluates the `w` load before z's
   conversion in any spelling; the dump (build/game56/dump.sh) shows colouring by descending vreg.
2. func_002D64C0: i gets a fresh loop copy (v39) coloured first; the game has none.
3. func_0035DFA0 prologue order; func_00331140 the `unk4C` re-mask.
4. func_002D2730, func_002DA1B0 (difference 20), func_002D4DB0, func_0030F440 (not touched),
   func_0038A8B0 (diff read: the game reloads D_004934C8 in the loop; ours hoists it).
5. func_002D24B0, func_002D8660, func_002F72B0, func_002D9120, func_002E1860.

What worked: game52's narrow types (u32 for a byte only compared and tested), declaring the
narrow locals in the order the game loads the bytes, `!x` for a u16 test the game does not
re-mask, a pointer local where the game does not fold two member offsets.
Avoid: locals for float-to-int coordinates (propagated away; no register change).

Scripts in build/game56/: run.sh, extract.py, apply.py, sub.py (block -> override source),
dump.sh (UNIT FUNC BLOCK: allocator dump, colouring lines), gen*.py (variant writers).
