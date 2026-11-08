# dslot hand-off (delay-slot `lui $at` puzzle), after dslot2

Base `411a032`; tools and docs only, no source change. Read `docs/matching-log.md` "## dslot2"
(and "## dslot1" for the history) and the igTextureInfo 0x54 row in `docs/hard-functions.md`.

## The rule (3.0b52-030722)
The filler (`0x4C7690`) pulls a fall-through head only if that block has exactly one predecessor
edge, and moves a target head only if the target has one (or its predecessors are the branch block and the fall-through). A
`lui %hi` is never copied. The post-allocation branch optimiser (`0x4C6D60`/`0x4C6B80`, before the
`after-prologue-epilogue` hook) clears every predecessor list after any change and doesn't
rebuild them. So one branch-to-`b` block, `b` to the next block, or mergeable block pair anywhere
in a function turns off every such pull in it.

## Open targets, in order
1. igTextureInfo 0x54 (`0x1148A0`): trial `build/dslot2/t6.txt` (alch179 `t2.txt` plus
   `D_0046F328 = igDynamicCast<igObjectRefMetaField>(field);`) scores 37, all slots right. Left:
   the pool in s2 (target s0) and its knock-on s0/s1/s2 swaps. The if/return
   `igDynamicCast` template still needs the orchestrator's ruling before it goes in src.
2. igAnimationDatabase 0x54 (`0x1FFA50`), `func_0014AD20` (1169E0), `func_00219A80` (1DDC30): no
   C body yet. When drafted, run `python tools/fillprobe.py src/alchemy/UNIT.c NAME LOG` and look
   for `CHANGE` lines or `pred-edges=0` at `after-prologue-epilogue`. The block it names is the
   one to respell (usually a `c ? p : NULL` value).
3. Game `func_002BACC0` (game_2B7750) is on 2.3-991202-ra_sd: its filler was not read. The same
   approach applies (the stage hooks in `tools/mwdump_profiles/mwcps2-2.3-991202-ra_sd.json`), but
   `fillprobe_gdb.py`'s addresses are for 3.0b52 only.

## Tools
- `tools/fillprobe.py SRC FUNC LOG [--src-override FILE]`: filler decisions per block, optimiser
  changes, predecessor-edge counts per stage. FUNC is a substring of the CodeGen name ("vfunc54";
  "a|b" for several).
- `build/dslot2/x86dis.py EXE START END`: capstone listing of a PE range (run with `-I`).

GATES dslot2: build OK, gates 4/4 passed, 0 WARN/HIT, 0 better, 0 worse, 0 new (7496 -> 7496).
