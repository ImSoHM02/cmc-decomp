# cpatch6 hand-off (2026-11-09)

Read `docs/compiler-id.md` "Difference 1 (cpatch6)" and `docs/matching-log.md` "## cpatch6".

Done:
- `promote_cmp` in `tools/mwcc_patch/patch.py` (2.3-991202, `0x46C3EA`, `8b4e0a8b470a` to `jmp 0x46C5B0; nop`).
  `tools/download_tools.py` builds `2.3-991202-ra_sd-k25-ge-hl-pc` (patch.py) and from it
  `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pc` (port_passes.py, the four passes), SHA-256
  `2d7b7dfbc355ffea4cbf91a2e7a509b56dd29306eb9f77944dd266c94da599e2`; the older ids are unchanged
  (`-ff-fa` still `8c1401ba...`). mwdump profile added. Run once alone: exit 0, no window.
- Game and runtime switched (`config/cflags.txt`, `configure.py`).
- 18 functions gained and unguarded; 8 linked functions lost, 7 re-fitted (log section).
- Docs: `compiler-id.md`, `matching-notes.md` item 1, `tools/mwcc_patch/README.md`, the docstrings
  of `patch.py`, `port_passes.py` and `download_tools.py`; `hard-functions.md` rows closed or noted.

Left, in order:
1. `func_0038B4C0` (game_38B320) is lost: guarded `NON_MATCHING` in this lane with a hard row, so
   the build is byte-identical but one linked function fewer. The lane can't merge like this. The
   game has a second `andi 0xFFFF` that 2.3.3 itself folds for every spelling tried. Next: build a
   variant of the patch that jumps from `0x46C404` (keeps 2.3's same-type shortcut, step 1 of
   kd1study's rule, and promotes only against constants and mixed types), score it with a full
   build, and see whether the 18 gains hold and `func_0038B4C0` comes back. If not, look for
   another spelling.
2. Gate review: the gates fail on the 44 WARN/HIT whose fingerprints moved (equiv 39, behav 5),
   most of them "constants differ: ours 0xff/0xffff" (a narrow compare re-extended). Review each as
   cpatch5b did: same finding or a subset → new fingerprint, reason ending `(cpatch6)`; a new
   finding → report. Then remove the entries that pass now (42 listed at the first gates run).
3. The 31 functions that got worse (list in the log section) were fitted to 2.3's rule; re-fit
   them with the same levers (`int` local or parameter for a narrow one that is only compared,
   `if (x)` for `x != 0`).
4. The switch-bias half of difference 1 (bias as two `addi`) was not looked at.

Scripts (gitignored, `build/cpatch6/`): `rdiff.py A.json B.json` (gained, lost, better, worse
between two objdiff reports), `report.sh OUT` (objdiff objects and report even when the link check
fails), `fd.sh UNIT FUNC` (rebuild one unit's objdiff object and diff one function, addends
masked), `probe.sh SRC` (compile with 2.3.3, the new and the old game compiler), `unguard_only.sh`.
