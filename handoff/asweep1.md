# asweep chain hand-off (near-miss sweep of guarded Alchemy functions), after asweep2

List: asweep1's `build/tools-shared/worker_tools/asweep1/list.txt` (55 guarded Alchemy functions at
95% or more), rows via its `rows.py`. asweep2's tries are in `build/asweep2/` (blocks `*.txt`,
`sub.py` applies `@@old/@@new/@@end` edits to a block, `docs.py` the doc edits).

Done by asweep2 (exact, unguarded, build byte-identical):
- `func_00209740`: `igCommonTraversal* traversal = (igCommonTraversal*)a;` (a typed copy of the
  first parameter is numbered after the second and swaps their saved registers).
- `createBinding__11igAnimation...`: `int i;` declared before `count`/`bound`, `for (i = 0; ...)`.

Tried, rows updated (asweep2, 2026-11-10): `vfunc54__19igAnimationDatabase...` (4),
`func_001C8800` (7, frame), `vfunc54__15igParticleArray...` (8), `func_0021D1D0` (10, dump in
`build/asweep2/dm0`: inline push's `this` v39 and `index` v40 come after all locals).

Open targets, in order:
1. Declaration-order puzzles the two levers above may move: `vfunc74__15igVisualContextFv`
   (wants index s3 ... contexts s0; try `int index;` first plus the contexts pointer as the
   last-assigned field copy), `vfuncF4__16igVertexArray1_1Fv` (three saved registers permuted),
   `readPad__16igPsx2Controller...` (pressure/window swap), `func_00231080`, `func_00204FC0`
   (a1/a2 temporaries).
2. `vfunc54__19igPsx2ParticleArray...` (11): same v0/v1 pattern as the base's sprite branch.
3. `func_001DA530` (9), `func_001DA0F0` (12): FP operand order, many tries already; low odds.
4. The rest of `list.txt`.

Skip: the alch238 four (done), 3.0.3 rows, `vfunc12C` (ruling), `vfunc318` (dumped),
`update__10igDataPumpFl` (ruling 6), `vfuncA4__20igMemoryRefMetaField...` (b;nop),
`func_001A2F10`, `func_001C8420`, `func_001A5B90`, `func_001BEC20`.

Avoid: `try.sh --keep` with a block holding the whole `#ifdef NON_MATCHING` region nests a second
guard; put such a block in by hand. A try block for a function whose guard region starts before
its signature must copy the whole region.
Read: `docs/matching-log.md` "## asweep2".
