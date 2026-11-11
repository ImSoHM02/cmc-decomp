# Hand-off: null-default delay slot (chain nulldef, after nulldef1)

Read first: `docs/matching-notes.md` 3.0b52, "Null-default delay slot" (paragraph and the 30-row
survey table), the `func_00166360` and `func_00166EC0` rows in `docs/hard-functions.md`, and
`docs/matching-log.md` "## dslot2" for the filler's three steps.

State: no source changed; every survey function is still `INCLUDE_ASM` (bare or guarded).

What is known
- The fall-through `lui at` is only pulled when step 1 refuses the join head (flags `0x48000106`,
  or the head's register live out of the branch block at `0x4C7320`). A head that just can't be
  copied (`lui %hi`) gives a `nop`, and with a single-predecessor fall-through that leaves the
  head's registers alone, step 1 moves the head into the slot (func_00166EC0 now).
- So in the original, at fill time, the join head was refused. In 18 of 30 targets the join head
  is a `jal`/`lw`/`b`/`bnez`/`jr`, and ours schedules an argument move or `lui` before it (for
  example func_00165E70). In the other 12 the target head is a plain `lui`/`daddu`, so the refusal
  can only come from the live-out bit sets.
- Ruled out on func_00166EC0 (fillprobe, same decision or worse): the if-form, `getString()`,
  a four-parameter inline wrapper around the call, the format in a local declared first, the
  ternary at the call, an if/else with a field re-read, an inline returning a ternary.

Open targets, in order
1. Read `0x4C7320`: which pass fills `[0x5B67A4 + class*12]` +8/+0xC, and when an argument register
   (a0..a3) counts as live out of a block. Use `build/dslot2/x86dis.py` (dslot2's listing tool).
   That gives the source shape. Read so far (dslot2's `fill.txt` lines 303-344): it picks operand 0,
   or operand 1 when bit 31 of `[insn+0xC]` is set (22-byte operand records from `insn+0x3C`), takes
   the register number from the operand's word at +4 and its class from the byte at +1, and returns 1
   when that bit is set in either `[[0x5B67A4 + class*12] + block_index*16 + 0xC]` or `... + 8`
   (block index at `[block+0x1C]`; 16-byte per-block records, likely use/def/in/out). Left: which two
   sets these are, and whether operand+4 is still a virtual register number at fill time (then the
   test would hit by number collision, which would explain a source-shape effect). Test it on func_00166EC0 with fillprobe `--src-override`.
2. Apply it to func_00166EC0/func_00166FA0 (4 diffs each), func_00166360 (1), func_00167F50,
   func_00165E70, igMemoryPoolInfo vfunc5C, igMemoryPoolContextInfo vfunc60, then the table.
3. If the bit sets are only liveness, ask whether the original was built with another 3.0 build
   (a filler that tries the fall-through first). That is an orchestrator question, not a lane change.

Scripts (lane worktree `build/nulldef1/`, gitignored): `slotfind.py`, `joins.py` (survey with join
heads), `variant.py` + `probe.sh V` (fillprobe on a variant of func_00166EC0, about 40 s each).
