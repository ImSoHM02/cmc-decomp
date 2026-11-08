# triage2 hand-off

Read `docs/matching-log.md` "## triage2" (category table) and the three triage2 rows in `docs/hard-functions.md`.
Scripts: `build/triage2/` in the triage2 worktree (`tri3.py`, `sub3.py`, `protos.py`, `guard.py`, blocks `b1`-`b10.txt`,
outputs `t1DDC.tsv.sub`, `t1911.tsv.sub`); copy them to your lane before use. Run `tri3.py UNIT REPORT OUT`, then
`sub3.py OUT UNIT`, then `protos.py OUT.sub UNIT` for the list.

Done: `func_00202750` exact and linked (igBitMask fill: fall-through `switch` with `case 0: break;`, `memset` in
`default`; `memset` declared in the unit's head). igVertexArray1_1 slot 0xF4 retyped `int` (returns the size).
Guarded near misses: `func_001A8930` (8, registers) and `vfuncF4__16igVertexArray1_1Fv` (12, registers).

Recommended next lanes, in order:
1. Typed-prototype body lane (1DDC30 and 1911B0, 21 + 22 left): `protos.py` lists them by size. Start with
   `func_00213D90`, `func_0022EA60`, `func_0022E840`/`func_00212D80` (both `(igTraversalFunctionList*, igMetaObject*)`,
   likely a family with `func_0021CF50`, `func_00207370`, `func_0020C020`), `func_001B3950`, `func_001B40C0`.
   Skip `func_002280E0` (raw `void*` prototype, owner unknown) and `func_001ABF80`.
2. The two guarded register near misses (rows give the next spelling), then `func_001A75C0` (row: `unsigned char n`).
3. Signature lane: igVisualContext/igPsx2VisualContext `Fv` placeholders (most of 1911B0's 35) and igTransformSequence
   (1DDC30's 18); igGeometryAttr 0x7C takes a `const igMatrix44f*` (`vfunc64__10igGeometryFPC11igMatrix44f` passes it).
4. Type-research lane for the 91 + 31 unprototyped `func_` with asm callers only.
5. Rename lane: 16 vtable-only `func_` in 1DDC30.

Blocked: the 6 + 14 generated per-class functions (vtables, refcopy1 placement); the igVertexArrayHelper template member.

No half-done work in the tree. Rule: no `python -`; write scripts with the Write tool and run them by file name.
