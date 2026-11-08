# dslot hand-off (delay-slot `lui $at` puzzle), after dcast2

Read `docs/matching-log.md` "## dslot2" (the rule), "## dcast1" and "## dcast2".

## The rule (3.0b52-030722)
The filler (`0x4C7690`) pulls a fall-through head only if that block has exactly one predecessor
edge, and moves a target head only if the target has one (or its predecessors are the branch block and the
fall-through). A `lui %hi` is never copied. The post-allocation branch optimiser clears every
predecessor list after any change and doesn't rebuild them, so one branch-to-`b` block, `b` to the
next block, or mergeable block pair anywhere in a function turns off every such pull in it.

## Done
- dcast1: igTextureInfo 0x54 exact with `igDynamicCast<T>` (`include/alchemy/igObject.h`).
- dcast2: igAnimationDatabase 0x54 drafted with `igDynamicCast<T>`: every fill right at once
  (4 register diffs left, see alch14). fillprobe over 1DDC30's guarded bodies: no CHANGE anywhere.
- `func_0014AD20` (1169E0, drafted): no optimiser change (86 edges kept), but a second filler case:
  at `if (!name) name = D_003F0408;` before `strcmp(name, names)`, the join block's head
  `dmove a1,s2` is a movable target head (B39 preds=2, every predecessor is the branch block or the
  fall-through), so it takes the `bnez` slot and the fall-through `lui` is never tried. The target
  has the `lui` in the slot and `daddu a1,s2` in strcmp's slot, so its join head was not movable
  (live out, another predecessor, or a different head). Log `build/dcast2/p_c2.log` (gitignored).

## Open targets, in order
1. `func_0014AD20`'s strcmp fallback: a spelling whose join head is not `a1 = names` (names read
   into a local first, or the call's second argument evaluated before the fallback).
2. `func_00219A80` (1DDC30, 6 KB, no body).
3. Game `func_002BACC0` (game_2B7750) is on 2.3-991202-ra_sd: its filler was not read.

## Tools
- `tools/fillprobe.py SRC FUNC LOG [--src-override FILE]` (FUNC "a|b" for several; a name such as
  vfunc54 matches every class's slot). `build/dcast1/dump.sh` (copy it into the worktree's build/dcast1).
