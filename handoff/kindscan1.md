# kindscan1 hand-off (2026-11-22)

New tools: `tools/kindscan.py` (open known compiler differences 12, 15, 16, 19, 20, 22, 25, 33b, 34
found in a target's assembly), `tools/pick.py` (cdraft25's, repository-relative; leaves out
functions a strict rule hits, `--all` tags them), `tools/hardkind.py --scan` (a row the rules leave
`unknown` takes the scan's difference). Usage: `docs/building.md` "Picking functions that can be exact".
Measured (`--measure`): no strict rule fires on any of the 2128 exact functions; 226 of 1182 asm or
guarded functions show one (16: 52, 19: 76, 20: 24, 22: 47, 25: 18, 15: 25, 34: 3, 33b: 9, 12: 1).
19 is advisory: the build's compiler leaves the same dead copy in `script_resolve_ref` (exact).
Dropped, they fire on exact functions: 14 (four `lbu` o+3..o) and 21 (`mtc1`, `nop`).
Missed by design: full unrolls outside a loop (`script_op_ai_lists_clear`), 20's sign-extending
pairs (`cam_anim_*`), `script_op_move_range_fade_in`'s 25 (compare after the store).
Open targets, in order:
1. Rules 6 and 18: the plain shapes fire on exact functions (`beqz`, `nop`, `b` over one `nop`: 23;
   `slt`/`sltu`, `bnel`/`beql`, `andi 0xFF`: 3), so they need more context to tell the game's.
2. A way to tell 19's game-only dead copies from the compiler's own (`script_resolve_ref`).
3. Rewrite `docs/hard-kinds.tsv` (stale: 1018 lines for 1106 rows) at a merge, `--scan` if wanted.
Scripts: `build/kindscan1/try_extra.py` (rules 12 and 21), `try_more.py` (rules 6 and 18).
