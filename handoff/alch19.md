# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106 exact (20 field setups, 86 slot and module functions), 2 misses with rows. Read `docs/matching-log.md` "## alch19".

## Open targets, in order
1. Light getters at `_pLightList` (0x1BA0A0-0x1BA1A0, vec3 and vec4 copies): same `at` form as 0x1B9780, members of `igPsx2LightEntry`.
2. igPsx2VisualContext's other slots, by size: `python build/alch19/lssm.py 80 128`. Then `igPointSpriteExt`, `igVertexArray2Helper` (member at 0xC is unnamed in its header), `igPsx2Image` slots.
3. Field setups left: `igVisualContext` (rerun `gen2.py`), `igPrimLengthArray1_1` (`func_0015AEA0`), `igPsx2VisualContext` (`func_0014C990`), `igPsx2VertexArray1_1` (name table: teach `string()`).
4. Rows: `func_001A3680`, `func_001A8090`.
5. 9 exact bodies are waiting on the rename pass: list in the log, bodies in `build/alch19/h1.c` and `h2.c`.
6. M0009 `igRef<T>` copies: only those `dtsolve.py` marks `L`. instantiateVtable (18) not tried.

## What worked
- `lssm.py MIN MAX`, read 30-60 bodies, write `hN.c`, `hN.decl`, `hN.sig`. `t/sig.py hN.sig` sets the slot in a class and its subclasses (`t/sigbase.py` sets only the named class: a mismatch with the subclass's line shows as "redeclared"). `try1.sh hN.c hN.decl` restores `clean.c`, inserts, compiles and scores in 20 s. 96 of 98 ended exact.
- Check a slot's header line first: some are named already (0xCC is `getRenderDestinationSize`).
- After a clean score: `addsyms.py` for field slot globals, `t/applysyms.py syms_hN.txt` for names, `cp` the unit to `clean.c`, gates.

## Avoid
- `applysyms.py` prints `SKIP used ...` when a C file uses the `func_` name. Read all of its output (no `tail`), and turn the block back into `INCLUDE_ASM` with `revert_skipped.py`, or the link fails on undefined `func_` names. Check with `grep -n func_XXXX src/alchemy/alchemy_1027D0.c` before writing a slot: its applies call about thirty slots by address.
- A block that was built once moves its `.s` to `asm/matchings/`; to restore `INCLUDE_ASM`, move it back (the script does).
- Never run gates while editing the unit.

## Half-done
Nothing uncommitted. `handoff/alch19-gate-proposals.txt` not written: no proposals needed.
