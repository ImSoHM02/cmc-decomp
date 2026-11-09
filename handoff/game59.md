# game59 hand-off (game56's targets)

Base 59e54cc. Final gates line in docs/matching-log.md "## game59".

Done: func_003B43A0 exact and unguarded (game56 body under the newest ruling).
Raised, guarded: func_00331140 50 -> 6 diffs (`u16 count`/`u16 last` locals for unk4C/unk4E,
declared at the top and read just before each tail test: the game's `andi 0xFFFF` re-mask).

Open, in order (rows carry "game59"):
1. func_00331140 (6): only the head's registers (list48 of the null check a0 vs the game's v1;
   unk52/0xFFFF in v1/v0 vs v0/a0), moved by the two new locals. Run the game56 dump.sh on it.
2. func_002D64C0: `actor->flags & 1L` in the else arm gives the game's reload (24 diffs) but
   widens to 64 bits; find a 32-bit spelling the compiler will not CSE with the outer test.
   Then the op/code/i colouring (s0/s1/s2).
3. func_0035DFA0 (10): game loads D_005033A0 first, entry before parent, shared entries base.
4. func_003C2690/func_003C3030 (2): z/w register pair in the mult.
5. func_0038A8B0: likely a symbol question (D_004934C8 + 8 == D_004934D0; one struct in the
   original would make the counter store alias the mask). Ask the orchestrator before C work.
6. func_002D4DB0 (152): the diff starts at 0xC0 (the cell test `lbu 14; andi 1`), fix that first.
7. Untouched: func_002D2730, func_0030F440, func_002D24B0, func_002D8660, func_002F72B0,
   func_002D9120, func_002E1860, func_002DA1B0 (known difference 20).

What worked: a narrow local (u16) read just before its test when the game re-masks a field.
Avoid: a single reused `u16 len` for both tests (14 diffs); separate null-check ifs (115).

Scripts in build/game59/: runall.sh UNIT PREFIX (scores every PREFIX_*.blk), put.py UNIT FUNC
BLOCK (puts a block's body into the guarded region), gen_*.py (variant writers), rows.py, log.py.
