# alch201 hand-off

Read `docs/matching-log.md` "## alch201" (and "## triage2" for the list). Blocks `b2`-`b5.txt` and triage2's
`guard.py` (run as `guard.py alchemy_1DDC30 NAME BLOCKS`, unit name without path or `.c`) are in
`build/tools-shared/worker_tools/alch201/`.

Done (exact, unguarded, alchemy_1DDC30): `func_0021CF50`, `func_0020C020`, `func_00213D90`.

What worked: the igTraversalFunctionList fill shape (else-if chain, `func_0022EC60(list, meta, fn)`), with the
registered functions that already have other types passed through an `(igTraversalFunction)` cast and the `()`
ones retyped `int (igTraversal*, igNode*)`. Unknown-class metas stay `extern igMetaObject* D_...;` in the head.
For loops that call a slot with one of two values, a single call with a ternary argument; parameter
signedness moves the saved-register order (`unsigned int flags` fixed 10 register diffs in `func_00213D90`).

Open targets, in order:
1. `func_0022EA60` (guarded, 1 diff, beq operand order): hard row has the next tries (`switch (result)`, the
   ternary return).
2. `func_001B3950`, `func_001B40C0` (alchemy_1911B0), then the rest of triage2's `protos.py` list smallest
   first (regenerate with `tri3.py`/`sub3.py` from a fresh report).
3. `func_00207370`: still needs data placement (34-entry local table from `D_003F6750`).
Avoid the other lane's targets (`func_001A8930`, `func_001A75C0`, igVertexArray1_1 0xF4,
igGeometry/igGeometryAttr named members).

No half-done work in the tree.
