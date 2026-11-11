# alchemy_1DDC30 hand-off (after alch309)
Scripts: `build/alch309/` (apply.py, guard.py with R set; cands2.py, rowcheck.py need R set;
blocks h4.txt func_00202C60 exact, k1.txt igGroup::vfunc40, m1/m2.txt func_002143F0).
Done in alch309: func_00202C60 (472 bytes) exact via `UnkGeometryAttr2` view struct (meta
D_0046EFE8) and an inline `getOffset()` (ruling asked); func_00202E40 retyped to it.
Guarded: igGroup::vfunc40 (37 diffs, row), func_0020B8F0 (30 diffs, row; not tried this lane).

Levers that worked
- A field read in a loop test that the target loads before a virtual call in the same sum:
  an inline getter for the field (func_00202C60). The plain field loads after the call.
- s-register swap of index and list: declare `unsigned int i;` before the list local.
- From alch307: if/else count assignment instead of a ternary; `int last = count - 1;`.

Open targets, in order
1. func_002143F0 (igGroup remove child by index, returns igRef<igNode>, 102 instr): drafts
   m1/m2 at 87 diffs; the target re-reads `_childList` (0x1C) after the count where the drafts
   reuse it; uses igObjectList::removeAt inline and func_00214650(group, child->_flags). Next:
   an inline child-count getter on igGroup, or the count read through a local list pointer.
2. igGroup::vfunc40: read its row (out-of-line `0 < n` pretest on the counting loops).
3. func_0020B8F0: row; inline pool getter returning the attr, check with mwdump. Two tries.
4. Candidates: func_00214D40, func_0021E930, igEnvironmentMapShader2::vfunc24,
   igIniShaderFactory::vfunc54, func_002018D0, then cands2.py/rowcheck.py output (100-256).

Skip: as alch252's hand-off, plus func_00219930, func_0022D670 (64-bit key search).
Read: matching-log "## alch309"; hard-functions rows for igGroup::vfunc40, func_0020B8F0.
