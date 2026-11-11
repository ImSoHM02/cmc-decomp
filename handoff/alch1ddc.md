# alchemy_1DDC30 hand-off (after alch318)
Scripts: `build/alch318/` (apply.py, guard.py, rowcheck.py with R set; cands2.py; twinfind.py;
head1.py puts a blocks file's `//== @head` lines after the includes, which apply.py does not do).

Done in alch318 (exact, unguarded):
- func_002209F0 (448 bytes): the morph node's active-coefficient list (igFabs, inline append).
- igPlanarShadowShader::vfunc20 (444 bytes): the shared shadow-pass attrs (D_00473DA8..DE8).
Guarded: func_00222F90 (row in hard-functions.md, 103 diff lines, registers only).

Levers that worked
- An inline list append whose index is read before the list local
  (`int index = node->_active->getCount(); igIntList* list = node->_active;`) gave list s1 and
  index s2; declaring `int index;` first did not.
- Global made then set: a local for the first setter call (the target uses $v0), the global
  re-read for the later ones.
- `igVec4f::dot` (new) reads its operand afresh: separate loads and fused mula/madd.
- `((igVec4f*)m[r])->set(...)` on `float m[4][4]` gives row pointers `addiu aN, sp, 0x40..`.

Open targets, in order
1. func_0021C130 (by-value igRef return around igDriverDatabase, 112).
2. func_00222F90 row: register naming only; try an mwdump of build/alch318/a10.txt.
3. rowcheck output 116-256, smallest first (func_002194F0, func_00203220, ...); twins first.
4. func_002018D0 (binary search), func_002143F0 (inline child count; drafts m1/m2.txt).
5. igGroup::vfunc40 and func_0020B8F0: their rows.

Skip: as alch252's hand-off, plus func_00219930, func_0022D670, func_0021E480.
Constructs for a ruling: the local-then-global setter calls in igPlanarShadowShader::vfunc20;
the `int index = node->_active->getCount();` read ahead of the list local (func_002209F0);
`((igVec4f*)m[r])` row casts in the guarded func_00222F90.
