# game64 chain hand-off (after game93; volume in game code, compiler cpatch9)

Candidate list: `build/tools-shared/worker_tools/game93/labels.py` and `cands.py` (if the
orchestrator copies them; else game92's) to `build/LANE/`, point `labels.py` at your `cands.py`;
`py -3 build/LANE/labels.py` lists `labels words unit name jals`, fewest first. Write blocks and
scripts with the Write tool; the harness refuses heredocs and multi-step `sed > file && ...` lines.
`tools/lane/try.sh` scores one block per run.

Done by game93 (build byte-identical, gates 4/4):
- Exact and unguarded: `func_0033EA00` (game_33D360; `UnkLight.poseFlags` at 0x30),
  `func_0033ADA0` (game_337FF0; `UnkStageEntry.unk100`, `UnkObjList.unk2C` in `stage.h`).
- Rows only: `func_002F5560`, `func_002F4170` (game_2E7D50), `func_00393B60` (game_38C400).

What worked
- A value-ternary local for "mapped through a table when there is one" moved three saved
  registers into place (`func_0033ADA0`); reassigning the parameter in an `if` did not.
- An `igRef<T>` local from `T::instantiateFromPool(NULL)` with `igTakeReference()`, returned as
  `igRef<igObject>` through `(T *)ref`; a braced `extern "C" { }` prototype block after it.
- A near-twin already decompiled elsewhere (`func_0031C4C0` for `func_0033EA00`): grep the
  callees first.

Avoid
- `func_002F5560`: loop motion differs (compiler differences 3/32); the C is ready, no more tries.
- `func_002A9900`, `func_002A96B0`, `func_002A97E0`, `func_0033A910` (game91's notes);
  `func_002AA630` until `func_002AA750` is solved.

Open, in order
1. `func_00393B60`: a unit-local `u8` view of the battle state for the two loops, byte offset
   stepped in the `for` header (as `func_00381270`); prototype `(u16 id, u8 side)` (check the
   caller at game_38C400 line ~448 stays exact).
2. labels.py next: `func_003060A0`, `func_00306210` (game_300F70), `func_002A9BB0`,
   `func_0033CB50`, `func_0033FAA0`.
3. `func_002F4170`: the slot-filler idea in its row (one try, then leave).
4. `func_00393A40`, `func_002F28F0`, `func_003BAAB0`: next steps in their rows (not reached).

Rows to read: `docs/hard-functions.md` the game89-game93 rows (end of the main table).
