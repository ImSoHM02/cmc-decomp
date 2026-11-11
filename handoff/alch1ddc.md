# alchemy_1DDC30 hand-off (after alch312)
Scripts: `build/alch312/` (apply.py, guard.py, rowcheck.py with R set; cands2.py finds its root
itself). Blocks: a1 func_00214D40, b3 func_0021E930, c2 igEnvironmentMapShader2::vfunc24,
d1 igIniShaderFactory::vfunc54 (all exact and applied); m1/m2 func_002143F0 drafts (87 diffs).

Done in alch312 (all exact, unguarded): func_00214D40 (408 bytes), func_0021E930 (412),
igEnvironmentMapShader2::vfunc24 (408), igIniShaderFactory::vfunc54 (432).
New view struct `UnkWorldTransform : igTransform` (meta D_00473000, 0x6C world matrix,
0xAC igMatrixObject) beside func_00209660, which casts its node to it.

Levers that worked
- Node register: the view-struct type as the parameter itself, not a cast local (the cast
  local is numbered last and lands in a low s-register).
- Child to s0 in a loop: declare the else-branch locals (pool, attr) C89-style at the loop
  top before the child.
- Two inlined list clears in one function: fresh locals for the second (reused locals swap
  the second clear's s-registers).
- Earlier: inline getter for a field read before a slot call (alch309); `unsigned int i;`
  before the list local; if/else count instead of a ternary.

Open targets, in order
1. func_002018D0 (128 lines): inlined exact binary search of manager->_lightAttrAddrs; the
   key is stored at sp+0x3C then copied to sp+0x38 (two by-reference inline levels, e.g.
   `find(T* item) { return find(&item); }` plus a `const T&` search); then
   `_lightAttrStackAddrs[index]` plus the igLightStateAttr stack base (getClassMeta-style
   registerClass check), the stack's top attr (cachedOverride / last / default) and its
   byte at 0x14. Returns 0 for a null object or no match.
2. func_002143F0 (igGroup remove child by index, 102 instr): m1/m2 at 87 diffs; the target
   re-reads `_childList` after the count. Try an inline child-count getter on igGroup.
3. igGroup::vfunc40 and func_0020B8F0: their hard-functions rows; two tries each.
4. cands2.py/rowcheck.py output (100-256 instructions), smallest first.

Skip: as alch252's hand-off, plus func_00219930, func_0022D670 (64-bit key search).
Read: matching-log "## alch312"; hard-functions rows for igGroup::vfunc40, func_0020B8F0.
