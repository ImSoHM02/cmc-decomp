# types8 hand-off
Branch worktree-agent-types8. Cross-unit declarations from the asm; details in docs/matching-log.md "## types8".
Done: UnkTrack::unk20(s32, f32, f32) (track.h, game_2D9980, game_2C3500) -> func_0033AC60 exact
(game_337FF0, 308 B, bare); func_002DE5B0/600/720 in game/script.h and func_002DEC90/DEDC0 in
game/scriptthreads.h (s32 from game_2D9980's definitions; 11 units lost local copies).

Open, in order:
1. func_002C26B0 (docs/game-structs.md row "16-byte vector copied by func_002C26B0"): an out-of-line
   copy constructor. A header prototype (tried in game/actor.h) breaks game_2E7D50, whose POD UnkVec4
   can't become igVec4f (func_002EFEC0 drops to 92%). Units keep
   `igVec4f *func_002C26B0(igVec4f *dst, const igVec4f *src)`; 2E7D50 and 35A5E0 their own forms.
   Needs one vector class that compiles all three callers' copies.
2. game_35A5E0 func_003651C0: igVec4f pos/out with member-wise copy = 75.7 -> 81.5%, but it changes the
   fingerprint of its known behav_check HIT (config/gate_known.txt:37); left out pending an orchestrator call.
3. func_0033D0B0's first parameter: the five views (UnkTexSlot, UnkTexBinding, UnkClutSet337,
   UnkTexSlot33D, UnkClutSet33D) are one 0x28-byte object (docs/game-structs.md row). One type needs
   game_33D360's bodies renamed: after gamefree9 merges.
4. game_39B9F0's local class still declares unk20(f32, f32) (gamefree9's unit; no caller).
5. gamefree4's func_002CEAA0 (game_2CB350) unchanged, 11 lines; row has the copy-constructor idea.

Tools: build/types8/chk.sh UNIT... (objdiff + full objects, score vs report_start.json);
build/types8/dedecl.py "func_A,func_B" FILES (drops one-line unit declarations; check its output).
