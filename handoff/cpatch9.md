# cpatch9 hand-off (2026-11-10)

Read `docs/compiler-id.md` "Load hoist (cpatch9)" and `docs/matching-log.md` "## cpatch9".

Done:
- Found difference 32: 2.3's back-end invariance test (`0x4a3a10`) refuses every load through a
  pointer; 3.0-011126's (`0x4ac6f0`) checks each load against the loop's stores with a new alias
  analysis (`0x4ac690`, `0x4a5af0`, set up by `0x4a59e0`).
- `load_hoist` (`tools/mwcc_patch/patch.py`): a pointer load is invariant when the loop has no
  store. In place, no cave. New id `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh`
  (`24aea228...`), in `download_tools.py`; every game and runtime line of `config/cflags.txt` and
  `RECONSTRUCTED` use it.
- Score: byte-identical, nothing lost, 6 closer, 4 worse (register allocation in `game_3BC880`),
  none exact. Gates 4/4. Re-fit: `func_003B8D80` (`found` before `req`), left with the difference-4 `nop`.
- `loop_limit200` (3.0's 200-instruction limit) scored and dropped: `func_003C3C10` worse, an equiv WARN.

Open:
- Adopting `-lc-bh` is the owner's call.
- Loads in loops that store: 3.0 needs its alias analysis to hoist them; no probe or game function
  needing it was found. `func_00340450`'s 0xE000 constant is not this pattern (an `ori` immediate on
  every build probed).
- The 4 worse functions (`func_003C2050`, `func_003C24C0`, `func_003C28A0`, `func_003C4080`) were not
  re-fitted.

Scripts (`build/cpatch9/`, gitignored): `pr.sh CC|EXE SRC` (one compile, one line per function),
`cmp.sh SRC...` (`-pcrel-lc` against `-pcrel-lc-bh`), `xd.py EXE START END` (x86 listing),
`fd.sh UNIT FUNC` (expected against ours), `objs.sh` (objdiff objects at `-j1` before the gates).
