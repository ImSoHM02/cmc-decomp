# cpatch7b hand-off (2026-11-09)

Read `docs/matching-log.md` "## cpatch7b" (and "## cpatch7" for the `-pcrel` compiler).

Done:
- Gate review under `-pcrel`: the 33 listed entries whose fingerprints moved re-fingerprinted in
  `config/gate_known.txt` (reasons end `(cpatch7b)`; five got a note on our re-extension
  `andi 0xFF` of an lbu byte, no effect); two new entries proposed (`func_002DAB00`,
  `func_002E1B00`: the game's own `andi` on an lhu/lbu value).
- Re-fits (one lever each, `s32` for a narrow local only compared, or `u8` where the game masks
  once): `func_00389CB0` `s32 kind`, `func_0037EDB0`/`func_0037E970` `s32 side`, `func_00379990`
  `s32 op`, `func_0038D180` `s32 id` parameter (local prototype too), `func_00326E30`
  `s32 mode = (u8)arg0`, `func_002FA4E0` `s32 c`, `func_002D0D00` `s32 pick`, `func_002FA000`
  `u8 n` (the game's hoisted `andi` for `i < n`).
- Dropped: `func_003B43A0` `s32 index = (u8)...` (same code as `u8 index`); `func_002FAE70`
  `s32 which` (objdiff 92.1 to 92.0).
- Final: build OK, gates 4/4 passed, 0 WARN/HIT, 0 worse against the lane start.

Open, in order:
1. Functions still worse than main (rdiff against `F:/Projects/DC/decomp/build/report.json`;
   23, list in the log section), none tried here but `func_003B43A0`: `func_002BFB00`,
   `func_002D24B0`, `func_002D2730`, ... Lever as above; check with `build/cpatch7b/cmp.sh UNIT FUNC`
   (DIFF count HEAD against working copy, and the `andi 0xff` counts).
2. `func_002DAB00` (97.34 in main, 93.41 now): the game re-masks the lhu `info->id` (three
   `andi 0xFFFF`); maybe a `u16 id = info->id;` local. Not tried.
3. The switch-bias half of difference 1 (cpatch6) is still not looked at.

Scripts (gitignored, `build/cpatch7b/`): `fd.sh UNIT FUNC` (one-function diff, from cpatch6),
`cmp.sh UNIT FUNC`, `rdiff.py A.json B.json`, `upd.py GATES_OUT EDITS` (re-fingerprint listed
entries, append NEW ones).
