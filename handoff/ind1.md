# ind1 hand-off: difference 3 with the unsigned index

Branch head after ind1: see `git log`; base `6bfc8240`.

## What works
- The lever fixes only one assembly form: the game re-does `sll i, 2` (or `i * size`) from
  the counter each pass in a loop with a call. An unsigned index at the use stops 2.3's
  strength reduction there.
- Spelling 2 is in place: `UnkStage::entryAt(u32 i)` in `include/game/stage.h`. Use it for
  any `stage->entries[i]` / `D_004869B0->entries[i]` loop of that form.
- Spelling 3 (`&stage->clips[(u32)i]`) in `func_002ABCC0`. If a second function indexes
  `clips` the same way, turn it into a `clipAt(u32)` member and use it in both.
- Declaration order can then fix the register pair (`func_002C4510`: `s32 i` first).

## What does not work (skip these)
- The byte-offset form (game `addu base, off` with `off += 4`, ours a pointer walk): most
  "difference 3" rows (game_3654B0, game_373860, game_37E970, game_39B9F0, game_2CB350,
  `func_00340270`/`func_00377570`). The cast gives `sll` each pass, which is wrong there.
- The actor-code handlers (`i = func_0032E090(...)` each pass; game_2CF6A0, game_2D9980):
  `&D_004FEA30[(u32)i]` changed nothing on `func_002DC550` (55 lines both ways).
- `func_002ADF00`, `func_002CE3F0`, `func_00322340`, `func_00393370`: no call loop with a
  re-done `sll`; their loops reduce in the game as well.

## Open, in order
1. rename5 put the names in (`__dt__8UnkStageFv`, `__ct__7UnkClipFv`, `__dt__7UnkClipFv`,
   `vfunc90__12igMemoryFileFii`; one `UnkClip` class in track.h). `UnkStage::~UnkStage()`
   (game_2AB7A0) and `igMemoryFile::vfunc90` (alchemy_1169E0) are behind NON_MATCHING:
   check them in the gates' report and unguard each alone (`unguard_loop.sh ... --only`).
   Then try the destructor's clip loop without the `(u32)`, and the stage constructor as
   `UnkStage::UnkStage()` with `new UnkStage` in `func_002AB7A0` (rename 0x2AB8F0).
2. `func_002ADD50`, `func_002ADE70`, `func_002C4510`: only the difference-33 `nop`. They
   wait on that difference.
3. `func_002AC3B0`: the entry loops are right; the clip loops start with 2.3's
   `sll v0, zero, 2` chain (a different difference 3 form).
4. kdsurvey1's sr2 list (`asmscan.py guarded.tsv asm/nonmatchings sr2`), not yet looked at:
   `func_002D42D0`, `func_002D64C0`, `func_002DC920`, `func_0035E1D0`, `func_0035F770`,
   `func_002AEBA0`, `func_002AF500` (all have other blockers in their rows), plus the
   avoided units game_32E630, game_317E20 and game_337FF0 once lane sig33 has merged.

## Rows
`docs/hard-functions.md`: the game_2AB7A0 "loops" row (ind1 note) and `func_002C4510`'s row.
`docs/matching-log.md` "## ind1"; `docs/matching-notes.md` difference 3.
