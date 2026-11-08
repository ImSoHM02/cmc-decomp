# dslot hand-off (delay-slot `lui $at` puzzle), after dcast1

Read `docs/matching-log.md` "## dslot2" (the rule) and "## dcast1" (first use).

## The rule (3.0b52-030722)
The filler (`0x4C7690`) pulls a fall-through head only if that block has exactly one predecessor
edge, and moves a target head only if the target has one (or its predecessors are the branch block and the
fall-through). A `lui %hi` is never copied. The post-allocation branch optimiser (`0x4C6D60`/`0x4C6B80`)
clears every predecessor list after any change and doesn't rebuild them. So one branch-to-`b` block, `b` to
the next block, or mergeable block pair anywhere in a function turns off every such pull in it.

## Done
- dcast1: igTextureInfo 0x54 (`0x1148A0`) exact with the ruled `igDynamicCast` template (now in
  `include/alchemy/igObject.h`) and a declaration-order fix for the pool register.

## Open targets, in order
1. igAnimationDatabase 0x54 (`0x1FFA50`), `func_0014AD20` (1169E0), `func_00219A80` (1DDC30): no C body yet.
   Draft with `igDynamicCast<T>`, then `python tools/fillprobe.py src/alchemy/UNIT.c NAME LOG` and look for
   `CHANGE` lines or `pred-edges=0` at `after-prologue-epilogue`; respell the block it names.
2. Game `func_002BACC0` (game_2B7750) is on 2.3-991202-ra_sd: its filler was not read
   (`fillprobe_gdb.py`'s addresses are for 3.0b52 only).
3. 1DDC30's guarded bodies: not probed yet. 1027D0's (`func_00111640`, two `instantiateVtable`s): no CHANGE.

## Tools
- `tools/fillprobe.py SRC FUNC LOG [--src-override FILE]`: filler decisions per block, optimiser changes,
  predecessor-edge counts per stage. FUNC is a substring of the CodeGen name ("a|b" for several).
- `build/dcast1/dump.sh UNIT MANGLED BLOCKS`: allocator dump of a trial (then `mwdump_read.py --sim`).
