# alch14 chain hand-off (alchemy_1DDC30, 1027D0, 238790), after dcast2

Read the log's "## dcast2" (and "## dcast1" for the dump method), and the hard-functions rows for
`vfunc54__19igAnimationDatabaseFP9igIGBFileP8igObject` (1DDC30) and `func_0014AD20` (1169E0).

## Done (dcast2)
- igAnimationDatabase 0x54 (`0x1FFA50`) under NON_MATCHING at 4 diffs (only the inner loop counter:
  ours a3, target t0). defuse_check WARN on it, fp `925c3d92f346` (sprintf "a4": t0 is the target's
  counter; same a0-a3): needs a `config/gate_known.txt` entry (orchestrator) or the body comes out.
- `func_0014AD20` (1169E0) guarded draft, 107 diffs (two spots, see its row).
- fillprobe over all of 1DDC30's guarded bodies (and every vfunc54 in it): no `CHANGE` line and no
  0 predecessor edges anywhere. None of them has the branch-optimiser cause; respell by register/order.

## Open targets, in order
1. igAnimationDatabase 0x54: what holds a3 across the target's inner loop. Dump `build/dcast1/dump.sh
   alchemy_1DDC30 vfunc54__19igAnimationDatabaseFP9igIGBFileP8igObject build/dcast1/b4.txt` (the
   function is number 807 in the dump list, not the first vfunc54) and try the name ternary as a
   local declared at the inner loop's top. Block: `build/dcast2/b4.txt` (gitignored; same as src).
2. `func_0014AD20`: the take-over store into `_alignmentListInFile` (counted temporary, release old,
   store the one read, release temporary) and the strcmp fallback fill (row has both next steps).
3. `func_00219A80` (6 KB, no body): only with a full lane.
4. findBinding, igHashedUserInfo 0x94 (dump first), igVertexArrayHelper placeholders, igShaderData 0x54.

## What worked
- Declaration order: `int i;` before the hoisted `int count = ...;`, and an explicit inner
  `int j; int trackCount = tracks->_count;`, each fixed one register pair.
- `python build/dcast2/chkdiff.py build/try/UNIT.chk` prints only the differing lines of a try.

Avoid: `awk` and compound git commands (the guard refuses them); scripts by file name only.
Half-done: nothing uncommitted. Scripts and blocks in `build/dcast2/` (gitignored).
