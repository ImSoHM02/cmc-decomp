# PS2 layer hand-off (alch83; units `alchemy_23DC20` to `alchemy_261EF0`)

133 bodies exact and linked, 23 behind `NON_MATCHING`. Read `docs/matching-log.md` "## alch74" and "## alch83".
Compiler settled: 3.0.3-020716, `-O4,s -sdatathreshold 1`. Rerun `configure.py --split` after re-wrapping.

## Levers that work
- Declaration order of locals picks registers (`int i;` before `int result = 1;` in `func_00240E90`).
- `x == 0 ? dflt : x * k` keeps the game's branch order; small `switch`es: descending cases, all `break`.
- A struct copy (not two field stores) when the game re-reads a global pointer only between pairs (`func_00251E10`).
- Run `tools/unguard_loop.sh` with the gates' `build/alch83/report.json`, not `report_start.json` (0 taken out).

## Open targets, in order (all `INCLUDE_ASM`; forms in `build/alch83/*.c`, kept in the worktree only)
1. `func_00251E10`: exact in objdiff and guarded. Unguarded, the linker puts its code after `func_00251EF0`
   (build differs only in `jal func_00251E10` targets). Find why (64-bit constant? section order?) and unguard.
2. `func_00261A50` 99.9: a block scope `{ Ps2SemaParam done = D_003FCBA0; ... }` puts the inner copy higher (sp+0x30);
   the game has `lock` (copied first) there. Assigning `done` instead of initialising goes word by word (55 vs 45).
   Next: ask for a ruling, or a second block scope around `lock` with `done` outer is impossible (copy order).
3. `func_0024CF30` (b `f1.c`): `p = D_0047A5A4->_30;` before `D_003F9078._lo = 0x401B;` (union) gets the head right.
   Left: ours computes `p + 8` early into `a1`; the game adds after reloading `D_0047A5A4`. `*p++`, a struct pointer
   and `p + 1` all give the same 36 diffs.
4. `func_00260450` (`h1.c`): everything but the game's re-reads of the `_state` bitfield (3 per check; ours CSEs them:
   64 vs 73). Separate `if`s don't help. It is the thread scheduler: maybe `volatile` state (needs evidence/ruling).
5. `func_0025BAB0` (`i1.c`, alarm handler): game's `while` condition materialises `!(D_0047D518 != 0)` (`sltu`/`xori`)
   and reloads `D_0047D518` in the body. `while (p && p->_08 == time)` and the `!= NULL` spelling: 55 diffs.
6. `func_00240D00` (`e1.c`): the 0x180 loop gets an entry branch in ours; the game's has none. Separate counters same.
7. `func_0024A260` (`c1.c`): `p = (*packet)++; *p = D_003F8FB8;` fixes the load order. Left: our `nop` between the
   first `c.eq.s` and `bc1t`; the game has none.
8. `func_00240E00`: locals `s`/`total` first still give our total `t0`, game `t1`; a `flags` local adds `t3`.
9. Earlier list: `func_00251EF0`, `func_00251FD0`, `func_00260FB0` (extra `nop`), `func_00252090`, `func_0024D430`,
   `func_00252140` (same family, untried).
10. Unwritten 62-85: `build/alch83/unw.py 90 61` (copy of alch74's); `func_0025F640`, `func_0025BD00`, `func_002525C0`.

## Skip
- `func_00245F70`, `func_0023FC10`, `func_00260B90`, `func_002468E0` (hand-written); `func_00259480`,
  `func_00241EB0`, `func_00258D90` (jump tables in asm data); `func_00244BE0`.
