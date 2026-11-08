# PS2 layer hand-off (alch92; units `alchemy_23DC20` to `alchemy_261EF0`)

Matched 6885 -> 6889; `func_00251E10`, `func_00260450`, `func_0025C230`, `func_002603A0`, `func_002603E0` linked.
Read `docs/matching-log.md` "## alch92" and "## alch83". Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`.
Rerun `configure.py --split` after re-wrapping.

## Levers that work
- `volatile signed char _state : 7;` on `Ps2Thread` (ruled): the game re-reads the state at every compare.
- Re-read a global array element instead of a local pointer (`D_0047D6D0[i]->_state` twice) when the game takes
  the field address once in a register (`func_00260450`).
- A function with a struct assignment must sit in an `extern "C" { }` block, not `extern "C" void f()`, or 3.0.3
  emits it after the next asm function (`build/alch92/order.sh UNIT pattern` shows the emit order). Pending ruling.
- Declaration order of locals picks registers; small `switch`es: descending cases, all `break`.
- Run `tools/unguard_loop.sh` with the gates' `build/alch92/report.json`.

## Open targets, in order (all `INCLUDE_ASM`; no forms kept from alch83, write from the asm)
1. `func_0025BAB0` (alarm handler, `alchemy_251940`): the body reloads `D_0047D518` right after the loop test
   with no call between: evidence for `volatile Ps2Alarm* D_0047D518` (list shared with the interrupt; threads
   ruling alch69-71). Try that first; the `sltu`/`xori` test may follow from it.
2. `func_0024CF30`: `p = D_0047A5A4->_30;` before `D_003F9078._lo = 0x401B;`; left: ours adds `p + 8` early.
3. `func_00240D00`: the 0x180 loop gets an entry branch in ours.
4. `func_0024A260`: `p = (*packet)++; *p = D_003F8FB8;`; left: a `nop` between `c.eq.s` and `bc1t`.
5. `func_00240E00`: our total in `t0`, game `t1`.
6. `func_00261A50` keeps its hard-functions row (no new block-scope tricks).
7. Untried family: `func_00251EF0`, `func_00251FD0`, `func_00260FB0`, `func_00252090`, `func_0024D430`, `func_00252140`.
8. Unwritten 62-85: `unw.py 90 61` (alch83's copy is gone; get alch74's from `worker_tools/alch74/`).

## Skip
- `func_00245F70`, `func_0023FC10`, `func_00260B90`, `func_002468E0` (hand-written); `func_00259480`,
  `func_00241EB0`, `func_00258D90` (jump tables in asm data); `func_00244BE0`.

## Open question
- The handbook calls the layer plain C. `-lang c` would make the `extern "C" { }` block unnecessary; it needs the
  per-function `extern "C"` behind `#ifdef __cplusplus` (orchestrator's call: flag change).
