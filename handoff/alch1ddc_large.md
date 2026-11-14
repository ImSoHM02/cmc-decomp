# alchemy_1DDC30 large functions (after alch466)

Band: `cands_range.py alchemy/alchemy_1DDC30 0 FFFFFFFF 80 700 --root WT`, smallest first.
Scripts: `build/alch466/` (cands_range.py, fam.py, put_bare.py NAME BODYFILE, ed_e2.py, ed_e3.py, docs_add.py).
Run try.sh, py and git as separate plain commands; the chk file is `build/try/alchemy_1DDC30.chk`.

Done: alch466 `func_0022D670`, igEnvironmentMapShader2 `vfuncA8`, igVertexArrayHelper `vfunc6C`
(exact, 1892 bytes).

What worked
- Written whole from the asm, a matched neighbour as template (vfunc5C for vfunc6C; func_00201120's
  flag path for the pushes in vfuncA8). Two of three exact on the first or second try.
- `list->get(i)` (the igDataList inline) where the target computes `(i - 1) << 3` rather than an offset.
- One shared counter for two loops where block-scoped counters swap s-registers.

Open targets, in order
1. `func_0022D270` (212, igTransformSequence1_5 key matrix; draft `build/alch466/e1.txt`, 221 diff).
   The target runs the centre-of-rotation block after either rotation branch with one test per bit:
   bit 2 -> quaternion -> centre; else bit 4 -> angles -> centre; else skip. Tried `(b2 || b4) { if (b2) }`,
   the centre written in both branches, a bool flag: each tests again or keeps the flag in s4.
   Next: an `else { goto }`-free shape such as a `switch (ch & 6)` with case 2/4/6, or the centre code
   as an inline member; check also `igVec3f center(_centerOfRotation)` for the s4/s5 `&center.y` caching.
2. `func_00202500` (148, igBillboard matrix; draft `build/alch466/b1.txt`, 144 diff). Target: viewInverse in
   s3, billboard s2, out s1, modelView s0; position x/y kept in registers, z reloaded; ours caches
   `&position.y`/`&position.z` (addiu v1,sp,N). Next: position as three floats or a different
   addition form; then the parameter colouring.
3. Then `func_00223E80`, `func_00201FF0`, `func_002253A0`, `func_002234B0` (320-328), `func_00203400`,
   igAnimationCombiner `vfunc58`, then the 400-460 ones (brief order).
Skip: the brief's skip list; every function with a hard-functions row.
