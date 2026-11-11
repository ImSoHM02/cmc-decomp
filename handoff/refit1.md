# refit hand-off (refit3, 2026-11-12)

Read `docs/matching-log.md` "## refit3" and the rows named below. List: regenerate with
`python build/refit2/guarded.py . build/refit2/report.json > build/refit2/guarded.tsv`, then
`closedsel.py` as in refit2 (scripts in the shared `worker_tools/refit2/`; refit3's copies and
`rownote.py`, which appends a lane note to a row's last column, are in its `build/refit3/`).

Done by refit3: 2 exact and unguarded (`func_002FBFB0` 248 bytes, `func_002CD190` 544 bytes);
`func_002BA3A0` and `func_002C2710` down to the loop-end `nop` (difference 4, open); 8 rows rescored.

Open targets, in order:
1. Colouring only, one register dump each (`tools/mwdump.py`, then `tools/mwdump_read.py`):
   `func_003AE2E0` (27 words; dump `build/refit3/d1` shows 2.3 colouring the locals in descending
   virtual-register order, and declaration order does not change the numbering), `func_002E6000`,
   `func_0038B070`, `func_00377B20`, `func_00373130`, `func_002D2D90`, `func_0035A3A0`, `func_002C2990`.
2. `func_00326A50`: one `add.s` operand order; `dy * dy` is worse (86). Try a vector form.
3. refit1's leftovers: `func_00331140`, `func_00367350`; then the closed.tsv rows under 90%.
4. Look for other view structs called through a function table: the game's `lw t9; jalr t9`
   means a real C++ virtual call (a struct of function pointers gives `v0`). `D_00486518->unk94`
   is the Alchemy `igVisualContext` (`alchemy/igVisualContext.h`, slots `vfunc2A8`..`vfunc2B0`).

What worked: re-score first. Levers this lane: real virtuals for `$t9` calls; `if (f() == 0) x++;
break;` for a branch straight to the shared return; `last = op[1];` before `for (i = op[0]; ...)`
(load order and saved registers); `i == 0 ? 1 : 0` for the game's `li 1; movn`; an `igRef` release
written out with `_ptr` cached in a local where the game keeps `&ref` in a saved register.
Avoid: the `result` form on `func_00373130` (17); a `bool`/`u8` flag on `func_002C2990` (29-31).

Skip (rulings or open differences): `func_00379760`, `func_002CE980`, refit1's structural list,
rows citing 3, 4/33, 16, 20, 21, 22, 28; `func_002BB350`, `func_002AFAA0`, `func_0039AFA0`
(one difference-20 `andi`).
