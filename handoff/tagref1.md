# tagref1 hand-off

Open targets, in order:
1. `init__23igPsx2ControllerManagerFP8igWindow` (alchemy_18D5C0): 5 diffs, multitap bit-test colouring only (row). Untried: `_multitap` read into a local before the port loop, a mask shifted per pass, then `declsweep.py`.
2. Guarded bodies with a creating tag site still written `igRef<T> x(T::instantiateFromPool(NULL), igTakeReference())`: alchemy_1169E0 (near line 29926), alchemy_1DDC30 (near 10243, 12908, 12947, 15331, 15758). Try `igNewRef<T> x(NULL);` in each with try.sh; it helps where the tag must sit above a caller temporary.
3. `func_001C8C30` (alchemy_1911B0, exact) keeps the old form: igNewRef moves its slots.

What worked: `igNewRef<T>` (`include/alchemy/igObject.h`): the constructor makes the creating call and passes its own `igTakeReference()` temporary, so the tag's slot comes after the caller's temporaries. Made `func_00202F60` and `func_00135790` exact unchanged otherwise; 13 bare sites converted with the full build OK.
`apply__11igTraversalFP6igNode` exact first try: inline `asm("sd $sp, 0(%0)\n\taddu $sp, %1, $zero" : : "r"(&D_00474008), "r"(0x70003FE0))` and `asm("ld $sp, 0(%0)" : : "r"(&D_00474008))`, the rest C.
Avoid: `slots = 1; if (...) slots = 4;` in init (branch instead of movz, 92 diffs).
Rows: `grep -n init__23igPsx2ControllerManager docs/hard-functions.md`; `## tagref1` in docs/matching-log.md.
Scripts: `build/tagref1/` (t.sh UNIT TAG, pc.sh, getblk.py, setrow.py, mvrow.py).
