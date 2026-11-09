# kd1study hand-off (2026-11-09)

Read `docs/compiler-id.md` "Differences 1, 4, 5 and 21" (the rule, its table, where and the trial
patch) and `docs/matching-log.md` "## kd1study" (addresses, scores, scripts). Nothing in `src/`,
`config/` or `tools/` changed.

Finding: known difference 1 is one block of 2.3-991202's front end. The compare-operand conversion
`0x46C330`, called by the six relational and equality builders, keeps a narrow type when both
operands share it, when they have one size and signedness, or when an integer constant fits the
other side's type. 2.3.3-000906's twin `0x46E270` lacks that block (2.3 `0x46C3EA`-`0x46C5AF`) and
always calls the arithmetic conversion, which promotes to `int`.

Proposed patch for `tools/mwcc_patch/patch.py`, base `2.3-991202`, applied with the others:

    "promote_cmp": ("compare operands always get the usual arithmetic conversions, as 2.3.3", [
        (0x46C3EA, h("8b4e0a8b470a"), jmp(0x46C3EA, 0x46C5B0) + h("90")),
    ]),

It was not added: `download_tools.py`'s `PORTED` table and `config/cflags.txt` are cpatch5's this
round, and adoption is the owner's call. A scratch copy built by `build/kd1study/kd1patch.py`
(SHA-256 `5a98c294...e2f901`) gave 2.3.3's compares on every probe and, on the unmodified
`src/`, made 7 of 21 known-difference-1 functions identical and 3 more identical up to the
padding `nop` of the listing; 8 got closer and 3 got worse (`func_003B43A0`, `func_002D9120`,
`func_0038A8B0`, whose C was fitted to 2.3). Over the ten units compiled whole (`unitcmp.py`), 16
functions become equal to the original and 4 linked ones are lost (`func_00309C40`, `func_00387D60`,
`func_0038AE90`, `func_00384490`): those were written against 2.3's rule and need re-fitting, for
example an `s32` parameter where 2.3 needed `s8`. The patch is a net gain on those units but not free.

Next steps:
1. Add `promote_cmp` to `patch.py`, build the game compiler with it in a scoring lane and run the full
   build (`try.sh` as cpatch4): count exact functions gained and lost over the game and the runtime.
   The runtime builds with the same compiler, and the patch also changes `==`/`!=` on narrow values.
2. Re-fit the three worse functions and the eight closer ones once the compiler is adopted; their
   gate fingerprints (`config/gate_known.txt`, known difference 1) move with the code.
3. Not looked at: the switch-bias half of difference 1 (`addi` twice) and whether `func_003B4720`'s
   `lb` against `lbu` is the same rule.

Scripts are gitignored in `build/kd1study/` of this lane's worktree (list in the log section);
`kd1patch.py`, `bp.sh` and `rw.sh` are the ones worth copying.
