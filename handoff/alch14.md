# alch14 chain hand-off (alchemy_1DDC30, 1027D0, 238790), after alch175

Read the log's "## alch175" and "## alch171"; rows for `vfunc54__13igTextureInfo...` (1027D0, new),
`findBinding__11igAnimation...`, `vfunc94__16igHashedUserInfo...`, `vfunc74__19igVertexArrayHelper...`.

## Done (alch175)
- `removeDataPump__14igDataPumpInfoFP10igDataPump` exact and linked (list local + by-value `find`).
- igTextureAttr 0x8C typed `char* vfunc8C(int unused, igMemoryPool* pool)` (renamed `...FiP12igMemoryPool`).
- igTextureInfo 0x54 (`0x1148A0`): NON_MATCHING body in src (231). Everything but the casts lines up.

## Open targets, in order
1. igTextureInfo 0x54: the three `func_00160B00` casts. The target stores the cast result in each arm
   (`beqz v0; nop; b; sw s0` / `move s0,zero; sw s0`); an inline `igDynamicCast<T>(igObject*)` template
   (`build/alch175/b4_trial.txt`, 77 diffs) is the best so far and needs a ruling before it goes in a header.
   Then try a `bool` declaration of `func_00160B00` in 1027D0 (1DDC30 has `bool`) or `!= NULL`.
2. igAnimationDatabase 0x54 (`0x1FFA50`, 1DDC30) with the same `find` (and probably the same cast).
3. igVertexArrayHelper placeholders: 0x5C (0x230430), 0x60 (0x2301E0) `(igGeometryAttr*, LIST*)` (igIntList vs
   igUnsignedIntList undecided: find a caller), 0x68, 0x70, 0x7C, 0x8C-0x9C, 0xAC; vfunc84 typed and unwritten.
4. findBinding (24; count spelling is free, list re-read and `sltu` bool left), igHashedUserInfo 0x94 (35), igShaderData 0x54.
5. Bare 100-300-byte candidates (`build/alch159/own.py`): `vfunc68__10igGeometryFib`, `vfunc64__10igGeometryFPC11igMatrix44f`,
   `vfunc58__17igCommonTraversalFP6igNode`.
6. `vfuncAC__26igPsx2EnvironmentMapShaderFP11igTraversal` (guarded static, NON_MATCHING only); retype candidates
   from alch163's list (igTransformSequence1_5 0x90/0xEC, igSimpleShader 0x90, igNode 0x78, ...).

## What worked
- A by-value inline parameter whose address is taken gives the target's "store item to the stack after reading the
  list, load it once before the loop" shape; the list must be read into a local first or the store moves up.
- Comparisons written in the order the target's operands appear (`bne a0,v0`: item first).
- try.sh replaces a guarded body when the block has the same name (use that to score NON_MATCHING bodies).
- `build/alch175/putnm.py UNIT BLOCKS` puts a blocks file in as NON_MATCHING bodies (@head after the last include).

Avoid: `git`/`bash`/`python` inside compound commands, `$(...)`, loops or heredocs (the guard refuses them).
The ternary or if/else cast spelled inline in the body (231/220): the arm store is not there.
Half-done: nothing uncommitted. Scripts: `build/alch175/` (putnm.py, rows.py, docs.py, vtfix.py, rn.py).
