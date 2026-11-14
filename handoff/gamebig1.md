# gamebig1 hand-off (2026-11-14)

Chain: untried 256-600-instruction game functions that `nopscan.py` finds clean of difference 33.
Scripts in `build/gamebig1/` (gamemid1's set, `R` set to this worktree): `t.sh game/UNIT TAG`,
`guard.py`, `row.py`, `delrow.py`, `nopscan.py`, and `ins.py SRC BLOCKS FUNC OUT [UNIT]` (writes
an mwdump `--src-override` file from a blocks file, replacing a guarded region too).

Done here (both guarded, rows in docs/hard-functions.md):
- game_2D9980 `func_002DD660` (49 lines; known difference 15, skip unless it closes).
- game_2D9980 `func_002DA450` (38 lines; prologue load order and one mov.s group).

What worked in game_2D9980:
- `D_004869B0->entryAt(i)` (stage.h) for the shared "link entry after lead" block: it gives the
  game's stage/base/index registers and the s0/s4 order; `->entries[i]` or an `entries` local don't.
- A local read in the block where it is defined coalesces with a low copy temp and colours late
  (mwdump); `entries[(actor = &D_004FEA30[i])->entry]` avoided it for actor.
- The func_002C4210 + `track->unk24` pair (three times in the unit) as a block-local inline with
  an `f32` parameter (needs a ruling; inside func_002DA450's guarded block only).
- `UnkEntryTrack` in the unit now has the virtual slots (vptr at 0xA4), as in game_2C3500.

Open targets, in order (all nopscan-clean, no rows yet):
1. game_2D9980 `func_002D9B10` (424).
2. game_2E7D50: `func_002E9A90` (300), `func_002E85E0` (320), `func_002F0110` (368).
3. game_2E2C60 `func_002E4680` (304).
4. game_2D2310 `func_002D7D00` (444).

Avoid: difference 15 (`ori 0xFFFF; and` masks) and 33 (nopscan); don't spend tries on the
f13/f15 `mov.s` order of func_002C4210 calls (it moved with unrelated colouring).
