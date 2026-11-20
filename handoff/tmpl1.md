# tmpl1 hand-off (2026-11-20, local initialiser templates)

The 2026-11-12 tmpl1 lane's hand-off (list templates' tail order) is in git at fcd2de5c.

Done: `tools/cc.py` places an all-zero local initialiser template the original has in `.bss` there (our 2.3 build emits every template in `.data`; `docs/toolchain.md` 5.12, `docs/building.md` "Data placement"). No split change: game units without data pieces already place into the shared pieces.

Open targets, in order:
1. `func_00362940` (game_35A5E0, row): only colouring and the frame are left (the game saves s4 unused, actor x in fp, z in a1). Start from `build/tmpl1/e.txt` (156 diff, equiv WARN); `sign = owner == 0 ? 1 : -1;` gives the `movn`.
2. game_30A050's number writers (`msg_buf_put_number` and four more, row): their `.bss` digit templates (`D_004FDFD8`..) now link; the 64-bit sign extension and loops are left.
3. `func_003651C0`, `func_00364420`: not template-bound (their templates are `.data`, placed since place2); both wait on a ruling for the behav_check false positive at indirect calls.

Avoid: `u8` parameters changed in place for `func_00362940` (165, loses the entry `andi`).
Scripts: `build/tmpl1/` (probe.c: the template probe; zscan.py: lists all-zero `@` data objects; rows.py: this lane's row edits; R is this worktree).
