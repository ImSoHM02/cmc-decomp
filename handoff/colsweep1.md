# colsweep1 hand-off

Lane: `tools/declsweep.py --split-init --max 24` over the guarded colour-kind drafts of 18 game units
(game_2A7270 .. game_309F50). Mechanical pass, no hand rewriting.

Result: 45 drafts swept, none exact. 7 listed names have no guarded draft (INCLUDE_ASM only or
already bare): `func_002B5E80`, `func_002B4710`, `func_002DADA0`, `func_002E63E0`, `func_002F5BE0`,
`func_002F71B0`, `func_00311C20`. Every swept row's Status cell now ends with its declsweep result
(tries, best diff, and the order when a `--split-init` order beat the draft). Table in
`docs/matching-log.md` "## colsweep1".

What this says: for most of these drafts the register difference is not in the declaration order.
In 37 of 45 the draft as given was already the best order. Several rows labelled colour carry
another difference (`func_002F9210` div1, `func_002DFF50` zero store, `func_002B8350`,
`func_002D2730`, `func_002E7280`, `func_002E7400`, `func_002F6E00`, `func_002F82B0` with
instruction counts that differ): hardkind's colour label is too generous for those; re-kind them.

Open targets, in order (smallest diff first, colour only, nothing more for declsweep to try):
1. `func_002DFF50` (1), `func_002E09D0`, `func_002E0A80`, `func_002E2440`, `func_00302C70` (2 each):
   read the rows; the next step there is a compiler-dump question (regs1), not order.
2. `func_002B0160` (3), `func_002B0210` (5), `func_002FF9E0` (5), `func_002A9BB0`, `func_002B8930`,
   `func_002FBB50` (6): a `--k`/colouring dump (docs/matching-notes.md mwdump) to see which vreg
   takes the wrong register, then a construct that renumbers it (temporaries, not declarations).
3. Improved but not exact with `--split-init` (needs a ruling before it goes in a draft):
   `func_002D57F0` 63 to 35, `func_002F9210` 25 to 7, `func_002CECB0` 63 to 53.

Avoid: re-running declsweep on these; it was run with up to 60 tries on the closest.
Scripts: `build/colsweep1/sweep.py` (ext + declsweep per UNIT:FUNC), `sweep2.py`
(UNIT:FUNC:orig|best:MAX), `stat.py` (Status cells from sweep.log), `ext.py`.
