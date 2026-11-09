# cpatch7 hand-off (2026-11-09)

Read `docs/compiler-id.md` "Difference 1 (cpatch7)" and `docs/matching-log.md` "## cpatch7".

Done:
- Three narrower forms of `promote_cmp` in `tools/mwcc_patch/patch.py`, built by
  `tools/download_tools.py` (ids `2.3-991202-ra_sd-k25-ge-hl-pcns`, `-pcnss`, `-pcrel` and their
  `-df-pl-ff-fa-` forms, SHA-256 checked). No compiler bytes committed.
- Scored with full builds. `-pcns` and `-pcnss` bring `func_0038B4C0` back but lose five relational
  gains. `-pcrel` (relational operators always promote; `==` and `!=` keep 2.3's same-type
  shortcut) loses nothing: 18 gained against main, `func_0038B4C0` exact and unguarded, build
  byte-identical.
- The branch builds the game and the runtime with `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel`
  (SHA-256 `9fe4f5362f989b421aec9d702bdb579b367e54aa6617fdffa595a7eca37eba97`); mwdump profile added.

Left, in order:
1. The owner decides on `-pcrel`.
2. Gate review for the chosen compiler: the gates fail on 44 WARN/HIT (behav_check, equiv_check),
   the same count as cpatch6; not reviewed here.
3. cpatch6's list of 31 functions worse than under 2.3, and the 9 worse under `-pcrel` than `-pc`
   (`compiler-id.md`), were not re-fitted.

Scripts (scratch, `F:/dcw/work/cpatch7/`, copied to `build/cpatch7/`): `score.sh ID TAG` (switch
compiler, gates, objdiff report even when the link check fails, `rdiff.py` against main and the
`-pc` baseline), `chk.py REPORT LIST...`, `probe.sh SRC` (compile with 2.3, the variants, `-pc` and
2.3.3; `NS=`/`NSS=` override two of the slots), `dis.py EXE VA_START VA_END` (capstone x86).
