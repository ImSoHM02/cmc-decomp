# PS2 layer hand-off (ps2l10; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l10". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l10 (read first)
- **`sizeof` is 64-bit in this compiler.** The game's `dsll32`/`dsra32 16` around short products came from
  `a->_24 * (a->_08 * sizeof(float[3]))`: `func_002526D0` 157 -> 21, guarded (`build/ps2l10/v1.txt`). Left: its
  `% 2`/`% 3` remainders (the game tests the int and narrows after the branch; row lists 6 tried forms).
- `func_00258890` (GS image upload) written whole, guarded at 203 (`build/ps2l10/g890a.txt`). The game keeps every
  packet-pointer increment as its own `addiu`; ours folds them into store offsets whatever the C shape (`++` chain,
  quadword union, inline helper). `func_00252B70` shows the same (the ps2l9 log line describes the game's side).
  Find that cause first: it likely unlocks 252B70, 258890, 258310 and the 25BE10 packet writers (261710/261BB0).
- `Ps2Sched` (251940) now runs to 0x41: `_34`, `_38` (buffer), `_3C` (qword count), `_40async : 1` at bit 5.
- Scripts `build/ps2l10/`: `mkv2.py`/`mkv4.py` (2526D0 remainder variants), `mkb70.py` (252B70), `mk890.py`,
  `mk890c.py`, `mk890d.py` (258890 pointer shapes), `docs10.py`, `ho10.py`; ps2l9's copied.

## ps2l9
- Linked `func_00257D90` (251940, 317): C89 declarations, `n = 0;` assigned before the slot address (keeps the
  scaled index in `a0` as the game does; dump `build/ps2l9/d2`). `Ps2Attr` (251940) now 0x3C bytes.
- Left: `func_002526D0` (157, row: the game sign-extends short products/remainders ours drops), `func_00252B70`
  (132: the game never folds `q++` into offsets and does not narrow `_24 * _08`; log ps2l9).
- `func_00254CC0` dumped: the nop-fill copies B17's `li t1,5`; row says what to look for.
- Scripts `build/ps2l9/`: `putcopy.py UNIT BLOCK OUT` (unit copy with a block in place, for mwdump
  --src-override), `d0.py`/`b70.py`/`d90.py`/`cc9.py` (variants), `docs9.py`, `ho9.py`.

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
1. The unfolded pointer increments (rows 258890, 252B70): a dump of 252B70's `*q++` stores, then 258890's registers.
2. 2526D0 remainders (row). Untried: 258310 (258890's sibling), 259590, 258E80, 2546F0 (irreducible); 240350/2405C0
   (need `Ps2DrawCtx` in 23DC20 laid out from 0x00: fields at 0x08-0x0B, 0x28, 0x60, 0x88, 0xA0, 0x100-0x106, 0x160-0x174),
   261710/261BB0 in 25BE10 (packet writers), 25C270.
3. Rows: 254CC0, 25B2E0/25B670 nops, 2543B0, 248680, 25CFA0, 260900, 260590, 244350, 249860/249C60, DB90.
4. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
