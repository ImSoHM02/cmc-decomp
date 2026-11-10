# game64 chain hand-off (after game101; game code, compiler cpatch9)

Scripts (copy from the lane's `build/game101/`): `ed.py IN OUT PAIRS.txt`, `mkblk.py`, `tv.sh`,
`tv3.sh NAME [N]` (pairs `p_NAME.txt` on `b_3180.txt` -> try.sh score and the first N `!!` lines),
`cmpfn.py ASM.s OBJ.o SYMBOL` (compares a function in an object by its own symbol name against the
target's words: use it when the C name differs from the config name, e.g. a real destructor).

Done by game101 (build byte-identical; gates 3/4, see below):
- `func_002F3180` written whole and guarded (75%). equiv_check WARNs on it only for the store
  forms of the game's 8-way unrolled loops (proposed gate_known); behav_check is clean.
- `func_002ABCC0`: the real `UnkStage::~UnkStage()` matches every instruction (cmpfn.py), but
  needs symbol renames (row). Waits on the orchestrator.

What worked
- 2.3 compares a sparse switch's cases in reverse label order: write the labels in the reverse
  of the game's compare order (func_002F3180 step 1: `case 0` ... `case 1: case 10: case 7:`).
- A jump table (`sltiu at, v0, 0xB`) where only three cases have bodies: list every other label
  up to the top explicitly before `default:` (step 3).
- A re-read of a just-stored global (`sd; ld` of D_0048FF38): read and increment it through
  another spelling of the address (`((UnkBattleSave *)&D_0048FDE0)->unk158`); clears behav_check.

Avoid: as game100's list, plus `func_002F3010`'s step-0 block form (same in func_002F3180).

Open, in order
1. `func_002ABCC0`: apply the renames in its row, then make the deleting destructor the source.
2. `func_002F3180`: find what makes 2.3 unroll a store loop 8 ways (compare with a matched
   unrolled loop), then the switch body order; row.
3. `func_002F3DA0` (21): `round`'s `addiu` sinks to the end of the copy block (row).
4. `func_002F3010` (46): the `memcpy` arguments' pre-allocation order (row).
5. `func_002AC3B0` (187): the clip loops (ind1 hand-off).
Rows: `docs/hard-functions.md` (search the names); `docs/matching-log.md` "## game101".
