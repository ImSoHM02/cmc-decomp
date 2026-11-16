# types7 hand-off
Branch worktree-agent-types7. Make each function's declarations agree across units, from the asm.
Done (docs/matching-log.md "## types7"): func_002DF2F0 (include/game/scriptthreads.h),
func_00324FF0 (include/game/actorlists.h), func_0033D0B0/func_0033DBE0 (u16 count, by-value igRef).

Open, in order:
1. func_002C26B0 / func_002C25C0: game_2CB350 wanted `igVec4f func_002C26B0(igVec4f)` and
   `func_002C25C0(board, const igVec4f &)` (gamefree4: guarded func_002CEAA0 11 -> 7). Read
   game_2BFB00's definitions' asm (sret pointer in a0?) before changing anything; the matched
   units game_2D2310, game_3A63C0, game_2E7D50, game_35A5E0 call the pointer form.
2. UnkTrack::unk20 in include/game/track.h as (s32, f32, f32); game_2D9980 has its own local class
   with the same virtual. Then gamefree7's func_0033AC60 (game_337FF0) once.
3. game_2F5850's func_002DExxx prototypes (u8 parameters) against game_2D9980's definitions (s32).
4. func_0033D0B0's first parameter: slot->unk68 is UnkTexSlot33D in game_33D360 but the body is a
   CLUT set (UnkClutSet33D / UnkClutSet337); reconcile the struct, then one header prototype.

Tool: build/types7/chk.sh UNIT... builds the units' objdiff and full objects and scores the report
against build/types7/report_start.json (a bare matched function can't go through try.sh blocks).
