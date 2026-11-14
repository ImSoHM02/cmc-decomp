# gametwin7 hand-off

No new exact bodies. Four guarded drafts improved, rows updated (docs/hard-functions.md):
- func_00344260 (game_341B00): 13 of 154, colouring only. `s32 card` plus a block-local
  `u8 id = card;` in the else arm (ruling gamefresh27's narrowing copy) gives the game's two
  `andi 0xFF` masks. Left: `text`/`data` in s0 and `font` in s1 in the game, ours reversed (the
  twin func_00343F60 has ours). Next: colouring dump.
- func_0037D5E0 (game_378090): 4 diffs, colouring only (`op[i + 1]`, `op[i]`, no pointer step).
- func_0032EF00 (game_32E630): 1 diff. Written out as func_00335A00: base vtable stored through a
  unit-local view `UnkTrackVptr` (needs a ruling), `track->reset()`, eight `.~igRef()`,
  `func_0032E6F0(track, 0)`, `(s16)flags > 0`. Left: the vtable load uses `s1`, the game `a0`.
- func_002F8760 (game_2F8650): gametwin6's y, c, x, d order gives 25 (loads 4,6,2,3,5,1 against
  the game's 4,6,3,5,2,1); not kept. func_002D64C0: twin shape 63, not kept.
- func_0037AEF0: `pos` local 12, `code[pos++]` local 15; the 6-diff draft stays.

Skipped (row cites an open known difference): func_002CD7F0 (20), func_00379990 (24),
func_002BA3A0 (4), func_002B3650 (19), func_0031C4C0 (20, and a no-op store needing a ruling).
func_003D5830 needs Alchemy constructor/destructor names (renames).

Open, in order
1. func_0032EF00: a ruling on the vptr view; then the `a0` base (a real `~UnkTrack()` member?).
2. func_00344260 / func_0037D5E0: colouring dumps.
3. func_002F8760: `--sched` dump of the operand block.
