# dslot1 hand-off (delay-slot `lui $at` puzzle)

Base `afa6b77`; docs only, no source change. Read `docs/matching-log.md` "## dslot1" and the
igTextureInfo 0x54 row in `docs/hard-functions.md` (alchemy_1027D0).

## Open targets, in order
1. The rule for the nop-fill stage's pull (3.0b52). igTextureInfo 0x54 (`0x1148A0`) is the test
   case: alch179 `t2.txt` (copied to `build/dslot1/t2.txt`, 231 diffs) has the right arms, and only
   the four slot `lui`s and the pool register are left.
2. Then igAnimationDatabase 0x54 (`0x1FFA50`), `func_0014AD20` (1169E0), `func_00219A80` (1DDC30)
   and game `func_002BACC0` (game_2B7750, 2.3), all with the same fill.

## What is known
- In PCode the instruction before a branch is its delay slot. The `lui` is pulled from the
  fall-through block in the nop-fill stage (`after-postallocation-scheduling` ->
  `after-nop-fill`). The scheduler doesn't do it.
- Matched `func_001C7C60` (d_7c60) pulls the `_Meta` lui with the same call-block order as t2.
  Its test block is `dmove r16,r2; beq` and t2's is `lw r16,0x9C(sp); beq`. So the decision
  depends on the test block, not on the successor's order.
- But loads are pulled past too: `func_001466F0` (`lbu`), and igMemoryFile vfunc54
  (`lw v1,0x3C(sp)`). Dump that one next and compare its blocks and flags with t2's B2/B3.
- Then read the nop-fill routine's condition in the compiler (find it via the stage hooks in
  `tools/mwdump_profiles/mwcps2-3.0b52-030722.json` and `tools/mwdump.py`).

## Avoid
- `t3.txt` (meta local read before the test): 213 diffs, but it moves the whole `_Meta` load into
  the test block, the wrong shape. `t5.txt` (reversed-parameter wrapper): no change.
- Pulling the cast's argument order around doesn't help (shown by d_7c60).

## Tools (build/dslot1/)
- `sub.py SRC BLOCKS OUT`: builds a source copy for `tools/mwdump.py --src-override`.
- `scan2.py` to `scan5.py`: asm scans (see the log). Dumps: `d_t2`, `d_t3`, `d_t5`, `d_66f0`,
  `d_7c60`. Read them with `tools/mwdump_read.py DIR --function 601 --stage STAGE` (1027D0
  has five `vfunc54`s; 601 is igTextureInfo's).

GATES dslot1: build OK, gates 4/4 passed, 0 WARN/HIT, 0 better, 0 worse, 0 new (7492 -> 7492).
