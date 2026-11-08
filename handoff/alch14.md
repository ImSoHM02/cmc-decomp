# alch14 chain hand-off (alchemy_1DDC30, 1027D0, 238790), after alch179

Read the log's "## alch179" and "## alch175"; rows for `vfunc54__13igTextureInfo...` (1027D0),
`findBinding__11igAnimation...`, `vfunc94__16igHashedUserInfo...`, `vfunc74__19igVertexArrayHelper...`.

## Done (alch179)
- Nothing new exact; no source change. The cast template's arm shape is found (below).

## Open targets, in order
1. igTextureInfo 0x54: with `template <class T> inline T* igDynamicCast(igObject* object) { if (object &&
   func_00160B00(object, T::_Meta)) { return (T*)object; } return NULL; }` (`build/alch179/t2.txt`) every cast has
   the target's store in each arm. 231 diffs (252 vs 248) only because the target fills four delay slots with a
   `lui at` (cast: `beqz s0; lui at,_Meta`; addRef test: `beqz v1; lui at,<next global>` taken from the join) and
   ours leaves `nop`; pool s2 vs s0. `build/alch179/scan.py asm/nonmatchings` lists the 6 functions with that
   addRef/lui shape; no exact function has it. Find the lever there first (all six would move).
   The template still needs a ruling; the ternary form (77) is closer by count but has the wrong arm shape.
2. igAnimationDatabase 0x54 (`0x1FFA50`, 1DDC30): same cast arms, same addRef/lui shape; five `func_001FF840`
   calls on fields 0x18/0x14/0x1C/0x20/0x24 (`== 1` returns), then the cast and the 0x1000 buffer.
3. igVertexArrayHelper placeholders: 0x5C (0x230430), 0x60 (0x2301E0), 0x68, 0x70, 0x7C, 0x8C-0x9C, 0xAC.
4. findBinding (24), igHashedUserInfo 0x94 (35), igShaderData 0x54.
5. Bare: `vfunc68__10igGeometryFib` (39 lines: igNode::vfunc68's flag set, then the object at
   `this + D_00473D78->_offset` gets +0x18 = 2/1/0 from flag bits 0x8/0x4; D_00473D78 is an unnamed metafield
   pointer next to `D_00473D70` (traversal list); type the field's class first), `vfunc64__10igGeometryFPC11igMatrix44f`,
   `vfunc58__17igCommonTraversalFP6igNode`.
6. `vfuncAC__26igPsx2EnvironmentMapShaderFP11igTraversal`; retypes from alch163's list.

## What worked
- If/return inline bodies give a store in each arm; a ternary gives one store after the join.
- A by-value inline parameter whose address is taken: read the list into a local first.
- try.sh replaces a guarded body when the block has the same name.

Avoid: `git`/`bash`/`python` inside compound commands, `$(...)`, loops or heredocs (the guard refuses them);
write scripts with the Write tool and run them by file name.
A `bool` declaration of `func_00160B00` in 1027D0 changes nothing. Half-done: nothing uncommitted.
Scripts: `build/alch179/` (t1-t4 blocks, scan.py, docs.py, log.py).
