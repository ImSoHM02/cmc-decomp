# PS2 layer hand-off (ps2l16; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716-bn (hazard2: no block-end load `nop`), `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l16" and "## hazard2". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l16 (read first)
- Builds at `nice -n 19`, `-j2`. Linked `func_002405C0` (620 bytes): the mwdump (`build/ps2l16/d5c0.txt`) showed the
  else branch's `x0 << 4` temporary taking a3 from h; `(x0 << 4) + D_0047C420->_088` (shifted value first, as the
  game's `addu` operands read) fixed both registers. Worth checking `addu` operand order in other register swaps.
- `func_00261710` (viewport) 150 diffs, not in src (equiv_check WARN): block `build/ps2l16/b1710.txt`, row. Levers that
  worked: int literals per switch case (`scale = 0xFFFF;`) for the game's two convert tails, `x > -1` for `slti`/`bnez`,
  the callee `func_0025BF60` returning `int` (no `andi` at the call). Open: MWCC narrows `(1LL << n) - 1` to 32 bits.
- `func_00261A50`: `b` in an inner block takes the higher slot (3 diffs, as before). `func_00261BB0` not started (long).
- try.sh blocks: extra declarations go in the function block, not `@head` (the head lands above the unit's structs).
- Scripts `build/ps2l16/`: ps2l15's, plus `mk61.py`/`mk7.py` (261710 variants), `docs16.py`, `ge16.py`, `ho16.py`.

## colour14
- Rows: `func_00249860`/`func_00249C60`, `func_0024DB90` (colour14 text in each) and the new `func_00248680` row.
- 3.0.3 numbering (dumps): args, inline params/locals, front-end shared temps, `?:` results (reverse source),
  named locals (reverse declaration). Different trees for one value are not merged across blocks by the backend.
- `func_00248680` guarded at 75 diffs (first 200 instructions exact). Left: count/lengths take s0/s1 where the game has
  s3/s2, used/first s2/s3 where the game has s0/s1 (dumped: no single renumbering gives it); one hoisted `sll`.
- DB90: `n * 4u` in the shift fixes count/regs/flush but splits the shared `n << 2` (96); the base stays at 49.
- Scripts `build/colour14/`: `mkd.py MODE OUT` (DB90 variants), `s1-s3.txt` (248680 blocks), `gput.py UNIT BLOCK`
  (block in guarded), `ins13.py UNIT BLOCK OUT` (guarded block into a scratch unit for mwdump --src-override).
- Open, in order: 248680 (registers), 25B000 (not started), then 249860/249C60 and DB90 (no C cause found).

## Open targets, in order
1. 261710 (64-bit shift narrowing, then the float block order; row), 23FE30 (branch layout), 248680 (registers,
   colour14 above), 258310/258E80 (long GS upload packets, untried), 261BB0 (template packet, untried).
2. 251FD0 / 260FB0 (dump lines in their rows), 261A50 with 245BB0 (stack slots), the `sltu/xori/bnez` boolean
   (2466E0, 25F2C0).
3. Rows: 2526D0, 254CC0, 2543B0, 25CFA0, 260900, 260590; the `break`-to-shared-return lever (257CF0) may fit.
4. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
