# game60 hand-off (game59's targets)

Base 09ba400. Final gates line in docs/matching-log.md "## game60".

Done: nothing made exact. Raised, guarded: func_0038A8B0 21 -> 1 diff with the struct trial
(`typedef struct ScriptMarks { s64 mask; UnkMenuState menu; }`, `extern ScriptMarks D_004934C8;`
in game_385700 only; other uses there are `.mask`; relocations still show `D_004934D0`).

Open, in order (rows carry "game60" or "game59"):
1. func_0038A8B0 (1): one `nop` after the counter `sb` before the loop test. Looks like padloop
   counting (increment + test = 6 instructions -> 1 nop); a compiler question, not C.
2. func_00331140 (6): dump shows list48 (v36, the null-check temp) coloured after unk52 (v42)
   and 0xFFFF (v44). Need list48 numbered above the unk52 load. Wrapping the body in
   `if (list44 && list48)` gives 115; reused/assigned list locals 14-115.
3. func_002D64C0: game's then arm shares the outer `& 1`, only the else arm reloads; swapping
   arms shares both. Suspect a bitfield read for the else arm's test (check UnkActor users).
4. func_0035DFA0 (10), func_003C2690/func_003C3030 (2 each), func_002D4DB0 (cell test at 0xC0):
   not touched this lane; rows as game59 left them.
5. Untouched: func_002D2730, func_0030F440, func_002D24B0, func_002D8660, func_002F72B0,
   func_002D9120, func_002E1860, func_002DA1B0.
Hoist-only functions (func_003AB020 etc.) wait for the compiler decision.

Questions for the orchestrator: keep ScriptMarks local to game_385700 or move the struct to a
header and rename D_004934D0's users (other units still use D_004934D0 as UnkMenuState)?

Scripts in build/game60/: runall.sh UNIT PREFIX (scores PREFIX_*.blk via try.sh), dump.sh UNIT
FUNC BLOCK + sub.py (colouring dump), put.py, structify.py (the struct edit), gen*.py, rows.py.
