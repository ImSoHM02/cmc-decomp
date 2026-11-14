# gamefree7 hand-off

Exact (bare): func_002B7580, func_002B5F50 (game_2B2C00), func_002B7E00 (game_2B7750),
func_0033A910 (game_337FF0). Final build OK at the last commit.

Guarded with rows: func_002B7CB0 (game_2B7750, colour), func_003404D0 (game_33D360, colour,
15 diff). Row only: func_002B63C0 (2.3 inlines func_002B4DA0; the game calls it).

Open targets, in order:
1. func_0033AC60 (game_337FF0, 308): stage entry `D_004869B0->entries[n]`, igRef copy into
   func_0033AB80(actor, 0, ref), then `track->getTime()` and `track->unk20(0, t, 0.0f)` on
   `actor->unkCC`, then game_2C3500's `func_002C4410(...)/func_002C4400 & 2/func_002C5BD0`
   block, then `track->pause()`-slot 0x28. Needs `UnkTrack::unk20` in include/game/track.h to be
   `(s32 arg, f32 a, f32 b)`: func_003323E0's asm passes its `arg` in a1 (orchestrator call).
2. func_002A97E0, func_002A9CD0, func_002A9560 (game_2A7270), func_0033F3A0 (game_33D360):
   not started.
3. func_002B7CB0: declare `dst` before `src`, then declsweep --split-init.
4. func_003404D0: colouring dump for drawn/off/i*4.

What worked: block-local narrowing written as `s32 mask = (u16)~(...)` for an `andi` kept
before an `and` (a u16 local gets folded away); `if (i >= 0) do {...} while (i >= 0);` loops;
writing out the game's own inlined helper in its matched spelling (func_0033FBD0's `off` loop).
Avoid: func_00305AD0 (difference 11). Scripts: build/gamefree7/ (t.sh, place.py, guard.py,
row.py, mv_heap.py, eng7.py; R set to this worktree).
