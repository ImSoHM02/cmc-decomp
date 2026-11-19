# tagref1 hand-off

Open targets, in order:
1. `init__23igPsx2ControllerManagerFP8igWindow` (alchemy_18D5C0): 5 diffs, multitap bit-test colouring only (row). Untried: `_multitap` read into a local before the port loop, a mask shifted per pass, then `declsweep.py`.
2. Tag sites (23 left as `igRef<T> x(T::instantiateFromPool(NULL), igTakeReference())`): alchemy_1169E0 (6), alchemy_1911B0 (2), alchemy_1DDC30 (13), game_317E20 (1), game_3AC190 (1). All read better as `igNewRef<T> x(NULL);`; untested whether each stays exact (the slot moves only where the caller has other temporaries). Convert one unit at a time with try.sh, keep only the exact ones.
3. Other `kind: stack` rows whose tag sits above a caller temporary: try `igNewRef` first.

What worked: `igNewRef<T>` (`include/alchemy/igObject.h`): the constructor makes the creating call and passes its own `igTakeReference()` temporary, so the tag's slot comes after the caller's temporaries. Made `func_00202F60` and `func_00135790` exact unchanged otherwise.
`apply__11igTraversalFP6igNode` exact first try: inline `asm("sd $sp, 0(%0)\n\taddu $sp, %1, $zero" : : "r"(&D_00474008), "r"(0x70003FE0))` and `asm("ld $sp, 0(%0)" : : "r"(&D_00474008))`, the rest C.
Avoid: `slots = 1; if (...) slots = 4;` in init (branch instead of movz, 92 diffs).
Rows: `grep -n init__23igPsx2ControllerManager docs/hard-functions.md`; `## tagref1` in docs/matching-log.md.
Scripts: `build/tagref1/` (t.sh UNIT TAG, pc.sh, getblk.py, setrow.py, mvrow.py).
