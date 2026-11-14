# gamebig12 hand-off (2026-11-14)

Chain: the game's untried functions that `nopscan.py` finds clean of difference 33. Read
`docs/matching-log.md` "## gamebig12". Scripts in `build/gamebig12/` (gamemid1's set, `R` set):
`guard.py`, `row.py`, `nopscan.py`, `place.py`, `t.sh`; new: `selscan.py` (finds the kept
`slt at; beql; move zero; addiu 1` shape across the game), `protos.py`, `rowfix.py`, `docs_gb12.py`.

Done: game_3B8680 `func_003B9450` bare, exact (the key-message dispatcher; the handler prototypes
in the unit now take `(s32 msg, u32 value, s32 time, f32 t)`).
Guarded with rows: game_378090 `func_0037BC20`, `func_0037B5F0` (one word each).

Finding: the reconstructed 2.3 build if-converts a wrap-to-zero branch into `movz r, zero, at` in a
post-allocation pass (mwdump stage 05 to 06). The game never has `movz` on `$at`; the kept branch
shape exists only in func_0037B5F0, func_0037B9E0 and func_0037BC20. Proposed as a known compiler
difference: don't spend more C attempts on those three.

Open targets, in order:
1. game_378090 `func_00379AD0` (472, nopscan-clean): sub-opcode switch on `op[0]` (14+ cases) over
   `D_00505221` bits, `D_00505220`, actors `D_004FEA30[...]`; read m2c, check for a jump table `size:`.
2. game_378090 `func_00379030`/`func_003791A0`: a class with three `igRef` members (igAttrSet at 0,
   igFogAttr at 4, igFogStateAttr at 8); `this` at 0x1C(sp) is the constructor form (gamebig9's
   `func_00320A10`). Needs renames to `__ct__`/`__dt__` first (orchestrator).
Skipped: `func_003BA2D0` (difference 15, `li 0xFFFF; and`), `func_003B21F0` (difference 16),
`func_003B63A0` (`ori 0xFFFF`, difference 15).
Avoid: everything with a row; difference 33 (nopscan first), 15 and 16.
