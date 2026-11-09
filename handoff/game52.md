# game52 hand-off (narrow-promotion compiler, the 23 functions that scored lower)

Branch head: see `git log`; base a5ddf30. Gates: 4/4, 0 WARN/HIT, 11 better, 0 worse, 7866 -> 7869.

Done (exact, unguarded): func_002F71B0, func_002F8470, func_003A7EF0.

Improved, still guarded (score after): func_002D9980 99.95 (1 diff), func_003C2690 99.83,
func_003C3030 99.83, func_002DAB00 97.34, func_002D64C0 97.09, func_00349300 96.04,
func_002DA1B0 93.33, func_002D24B0 79.24. Rows in docs/hard-functions.md carry "game52".

Open, not touched or no gain, in order (smallest first):
func_0038A8B0 79.4 (loop: game reloads D_004934C8 inside the loop, a nop before the test),
func_0035DFA0 92.3 (load order of D_004869B0/D_005033A0 and float regs, not narrow types),
func_002D9120 67.2 (bit-field compare: game copies to u8 with andi, see row),
func_002BFB00, func_003B43A0 97.3 (game keeps the u8 index in v0 and re-andi's it for
regs[3].w), func_0030F440, func_002E1860 58.8 (86 vs 106 words: structure), func_002F72B0
66.9 (one s register too many; u32 volume, s32 a, u8 b, s32 slot and sound declared first
did not fix it), func_00331140, func_002D4DB0, func_002D2730, func_002D8660 74.6 (stack
buffer: the game addresses the actor fields from sp).

What worked (new compiler): look where the game has NO andi and make that local s32/u32
(`s32 code`, `s32 level`, `u32 code` when the game uses sltiu); where it HAS an andi 0xFFFF
or 0xFF on a copy, use a narrow local declared at the point of use (`u16 id` inside the else
after the bit3 test; `u8 danger = cell->unk04` after the level test); `s32 x = (u16)(...)`
for a 16-bit op word; if/else arm order and `== 0` vs `!= 0` from the branch sense.
Avoid: hoisting a narrow local above a test (the load moves up), copying a u16 into a second
u16 local (func_00349300 got worse).

Scripts in build/game52/: extract.py (guarded body -> blocks file), extract_many.py,
apply.py (blocks file -> guarded bodies), scores.py (target scores from a report).
