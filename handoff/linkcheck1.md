# linkcheck1 hand-off (2026-11-21)

Found: 2.3 holds back a template-member user's code until a typedef, data extern, braced
`extern "C" { }` or a second empty declaration `;` (prototypes and function definitions don't
count); under `-inline auto` the held caller inlines callees defined before then. Each
`INCLUDE_ASM` line is a `;`, and the objdiff base object drops the guarded ones, so
`camera_node_set_points` sees one `;` before `camera_node_free_points` there and two in the
linked object (docs/toolchain.md 5.6; `tools/inline_hold_test.py`, 12 cases).
No single base compile can copy the linked object's decisions: each draft would need its own.
Added `--object` to equiv_check, behav_check and defuse_check; `tools/lane/trycheck.sh UNIT FUNC
[DRAFT]` (with `tools/lane/bare.py`); `tools/linkcheck.sh` runs it for `config/linkcheck.txt`
(empty now). On the linked object, cdraft22's `c7.txt` gives OK in equiv_check and behav_check,
but WARN and SOFT on the base object.
Affected today: only `camera_node_set_points` (assembly, draft c7). No guarded draft calls a
later function that the base inlines and the link calls, or the reverse (`build/linkcheck1/fwdcall2.py`).
Next: guard camera_node_set_points with c7 and add `game/game_2B2C00 camera_node_set_points` to
config/linkcheck.txt; the merge runs `bash tools/linkcheck.sh` after the gates.
