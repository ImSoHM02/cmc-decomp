# cpatch8 hand-off (2026-11-09)

Read `docs/compiler-id.md` "Loop invariants (cpatch8)" and `docs/matching-log.md` "## cpatch8".

Done:
- Found why 3.0-011126 (and the game) leave invariants in loops that contain a call. It is not a
  call test: both compilers' back-end pass (2.3 `0x4a3de0`, 3.0 `0x4aca70`) already skips loops with
  a call; 2.x also hoists in the IR optimiser (IroLoop.c), and 3.0-011126's
  `MoveInvarianceInAddressExpr` (`0x4deba0`) ends with a whole-function flag recompute (`0x4c3d20`)
  that clears the invariant bit 0x100 before the IR motion runs, so the IR motion moves nothing.
- Patch `loopinv_reset` in `tools/mwcc_patch/patch.py` (call from 2.3's twin `0x4cab10`'s epilogue
  to a 38-byte routine at `0x4e99d8` that clears bit 0x100 on every IR node). New id
  `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc` (SHA-256
  `fc42f5feba38e7de675a6f080706040c042c36f0d8efe24b397356f114aebc85`), built by
  `tools/download_tools.py --only mwcps2`; mwdump profile added. No compiler bytes committed.
- Probes: `a1` and `b1` now give the game's code; constants still hoist out of call-free loops.
- The branch builds the game and the runtime with `-pcrel-lc`. One linked function was lost and
  re-fitted (`func_002FAD90`, `s32 mask`); build byte-identical. 17 functions became exact, 170
  better, 33 worse, matched 7939 -> 7956.

Open:
- Adopting `-pcrel-lc` is the owner's call.
- 44 gate WARN/HIT not reviewed (42 moved fingerprints, 2 new: `func_003D4AC0` defuse,
  `func_002D5520` equiv); list in `docs/matching-log.md` "## cpatch8". Gates are 1/4 until a lane
  reviews them (same finding: refingerprint with `(cpatch8)`; passing: remove).
- The 17 new exact functions are still guarded: `tools/unguard_loop.sh UNIT build/cpatch8/report.json`
  for game_2AB7A0, 2B2C00, 309F50, 317E20, 31DE60, 3239B0, 341B00, 373860, 385700.
- The 33 worse functions (`build/cpatch8/score.txt`) were not looked at; most are likely C written
  against 2.3's hoisting (as `func_002FAD90` was: a narrow local the game never re-extends).
- `func_003874A0`-style call-free loops: with `-lc` the base is hoisted and indexed in the loop
  (hoist1's `d1`), closer to the game's code than 2.3's pointer walk; not scored separately.

Scripts (in `build/cpatch8/`): `pr.sh EXE SRC` (one line per function), `exp.py IN OUT VA:OLD:NEW`
(scratch byte edits), `gb2.sh`/`gb3.sh` (GDB breakpoint logs on a probe compile; `bp1.gdb`-`bp3.gdb`
are the traces used), `xd.py` (x86 disassembly; renamed from cpatch5's `dis.py`, which shadows the
standard library), `a1.c`, `a2.c`.
