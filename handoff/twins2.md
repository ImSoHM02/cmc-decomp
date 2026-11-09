# twins2 hand-off (2026-11-09)

Read `docs/matching-log.md` "## twins2" (family table). Script: `build/twins2/fam2.py REPORT OUT [--loose]`
(copy it from this lane's worktree or rewrite: about 90 lines). It matches exact functions by address via
`config/symbol_addrs.txt`; matching by name overcounts, because the report names unit-end template
members by their template names while the `.s` files keep `func_` names.

Main finding: in 1911B0, 1DDC30, 1027D0, 1C9820 and the PS2 layer there is no large twin volume left.
Outside the igRef<T> copies, 20 open functions have a strict twin and 39 a loose one (immediates
normalised). Five are now exact and linked (arkRegister of igParticleArray and igGeometry,
`func_001BD3B0`, `func_00103700`, `func_00107F30`).

Open targets, in order:
1. `instantiateVtable__23igTraversalFunctionListFv` (1DDC30): the intermediate vtable `D_0046C570` is an
   `igTDataList<T>` instance (T = the traversal function pointer). Its 0x44/0x54 entries are the
   functions now named `vfunc44/vfunc54__23igTraversalFunctionListFv` (0x238560, 0x2383A0), which need
   renaming to template members. That is a header and symbol change for the orchestrator.
2. Pairs with no exact member: write one by hand, then the other from it. Smallest first:
   `func_001FEF30`/`func_001FEFB0` (30 ins), `func_00226B50`/`C10`/`CD0` (46, loose),
   igGeometryAttr1_5 0x8C/0x90 (68, loose), five igPsx2*Ext `instantiateVtable` (86, loose; they may
   need igRef copies), `func_00245550`/`56F0` (103), then igPsx2VisualContext 0x32C/0x330 and the
   1C9820 pairs (190-212).
3. `func_0010FC50` (`func_00161F10(a0->0xC)`, called by igAttrPool 0x30) and `func_0021CE00`
   (list element at 0x74, called by `func_002098A0`): first find the owner types.

Blocked, don't retry: `func_001F2AB0`, `func_001E95B0`, `func_00105300`, `func_0019B390`, `func_001999E0`
(out-of-line class ct/dt copies called only from asm `instantiateVtable`: refcopy1 placement);
`vfunc58__15igShaderFactoryFv` (signature lane).

Proposed names: `func_00194E30` igParticleArray::arkRegister, `func_001EE610` igGeometry::arkRegister,
`func_001BD3B0` igPsx2VisualContext getter of `_matrixOptimizationEnable` (0x55D).
No half-done work in the tree. Write scripts with the Write tool; heredocs are refused by the harness.
sig20 (2026-11-09): target 1 not reached. Note `vfunc54__23igTraversalFunctionListFv` (0x2383A0) is already C
in 1DDC30 (asm/matchings): the rename means deriving igTraversalFunctionList from `igTDataList<T>`, T the
traversal function pointer type, and dropping its own 0x44/0x54 declarations.
