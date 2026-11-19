# stackalch1 hand-off

Open targets, in order (Alchemy, `kind: stack` family):
1. `init__23igPsx2ControllerManagerFP8igWindow` (alchemy_18D5C0): stack order solved in a probe only. The igRef tag must be a temporary of an inline that makes the `instantiateFromPool` call itself (block `build/stackalch1/i3.txt`, 5 diffs left, all the multitap bit-test registers). Needs an `include/` change (an igRef or per-class ref constructor taking the pool) and a ruling; check the other 25 tag sites with it.
2. `getKeys__16igDataPumpSourceFlPlPiPlPiPl` (alchemy_238790): all spill slots now right (one shared `long range;`). Left: binary-search loop shape and registers, CLAMP/BOUNCE double stores (row).
3. `vfunc24__18igAttrStackManagerFv`, `vfunc80__6igNodeFP6igNode`, `func_00201D50`: the parameter's stack copy family. `func_00161F10` is now exact through alch445's `igObjectList::find(igObject* item, int start)` (by-value item, address to the search): try the same by-value find on the lists these use (igTNonRefCountedObjectList has `find(T* item)` already).
4. Colour rows in the list (vfunc20/vfunc318 igPsx2VisualContext, vfunc78 igCommonTraversal) are register colouring, not stack.

Already exact before this lane (rows may be stale): removeDataPump, vfunc78 igCommonTraversal, vfunc54 igShaderInfo, vfunc70 igCallStackTable, vfunc140 igAliasMemoryPool.

What worked: declaring a local before its first assignment to change vreg numbering (vfuncAC: `igResult result; MessageLevel level;` first, exact); one variable shared across branches gives web-ordered spill slots.
Avoid: free inlines returning `igRef<T>` by value (not inlined); `value.instantiate(NULL, tag)` (address escapes).
Scripts: `build/stackalch1/` (pc.sh, getblk.py, putbody.py and unguard.py take `alchemy/UNIT`, mvrow.py, scores.py).
