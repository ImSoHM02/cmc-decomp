# inline1 hand-off (out-of-line destructors in `instantiateVtable`)

Read `docs/matching-log.md` "## inline1". No source was changed; the cause needs a ruling first.

## Cause
The original's inliner works bottom-up with a size limit. MWCC 3.0b52 has both, off by default:
`-inline level=8,bottomup` (or `#pragma inline_bottom_up on`) and `#pragma inline_max_size(N)`
(pragma only, no command-line form). Our out-of-line `~igNode`/`~igGroup` are identical to
`0x1DF930`/`0x1DFA50` but for call targets, so the class source is right.

## Numbers (alchemy_1DDC30, 58 INCLUDE_ASM instantiateVtable, standard form, jal targets masked)
- level=8 as configured: 0. Bottom-up: 31. Bottom-up + inline_max_size 220..244: 35 (+ both copies).
- Bottom-up with and without size 224 changes no function in alchemy_1DDC30, 18D5C0, 1027D0, 1169E0.

## The form a matching lane would apply (after the ruling)
1. `config/cflags.txt`: `-inline level=8,bottomup` for the Alchemy units (all four tested; no loss).
2. The size limit: `#pragma inline_max_size(224)` at the top of the unit, or a ruling on another
   carrier (a project header included by Alchemy units). Without it, igCamera, igShaderData,
   igBoundingBoxesMaker, igCompressedTransformSequence1_5Data stay inlined (31 instead of 35).
3. Then write each body in the standard form and name the copies:
   `__dt__6igNodeFv = 0x1DF930`, `__dt__7igGroupFv = 0x1DFA50` (`igRef<igNodeList>` 0x1DF8B0 is named).
   The copies come out as weak functions after their first user, igTransformRecorder's body.

Worked example (igCamera, exact under step 1+2, no header change):
    void* igCamera::instantiateVtable() {
        igCamera* object = new (NULL) igCamera;
        void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
        delete object;
        return vtable;
    }

## Open
- 23 still miss: 15 template bases (old reason), and igSorter, igCommonTraversal, igCompiledGraph,
  igMorphInstance, igPlanarShadowShader, igPsx2EnvironmentMapShader (original inlines more than ours),
  igFrustCullTraversal, igCompileTraversal: not read.
- Other Alchemy units with `instantiateVtable` (alchemy_1027D0's seven-class families, names2) likely
  gain too: run `build/inline1/allivt.py` adapted to the unit.
- Whether the game region's inliner is the same (compiler-id says the game needs bottom-up too).

## Scripts (build/inline1/)
`allivt.py "PRAGMAS"`, `pragall.py UNIT "PRAGMAS"`, `sweep.sh` (SIZES=...), `units.sh`, `cc.sh`, `lv.sh`, `ms.sh`.
Both Python scripts restore the unit; check `git status` after an interrupted run.
