# alchemy_1DDC30 hand-off (after alch315)
Scripts: `build/alch315/` (apply.py, guard.py, rowcheck.py with R set; cands2.py; twinfind.py
LO HI lists near-identical mnemonic sequences among the unit's candidates and matched asm).

Done in alch315 (all exact, unguarded, first or third try):
- func_002099E0 (448 bytes): igBillboard's common-traversal callback.
- func_0021E1A0 (272), func_0021E2B0 (464): igIntersectTraversal group and transform callbacks.
- func_00224380 (448), func_00224540 (448): the D_00472D58 node's draw passes.
UnkListNode is merged into UnkTransformNode (one view of the D_00472D58 node class, now with
0x3C list, 0x44 alpha, 0x58/0x5C/0x90/0x98/0x9C/0xA4/0xC0/0xC4 attrs, 0x74 igColorAttr, 0x94
bool). func_00201D50 now takes igAttr*.

Levers that worked
- Matrix locals with no identity call: `float m[4][4];` (as igTransformSource); declaration
  order sets their frame slots (the first declared got the higher slot, 0x80).
- A stack-top select laid out with the empty case first: `if (count == 0) top = NULL; else ...`;
  a pointer computed in the branch's delay slot is declared before the if.
- Registered callback signature `(igTraversal* t, igNode* node)` plus cast locals matched both
  igIntersectTraversal callbacks; igTObjectList::removeAt and igTDataStack::pop are inline.

Open targets, in order
1. func_00222F90, func_002209F0 (fabs through a sign bitfield on a stack float),
   igPlanarShadowShader::vfunc20 (112 each); func_0021C130 (by-value igRef return with
   igDriverDatabase, 112).
2. func_002018D0, func_002143F0 (as alch312's hand-off: binary search; inline child count).
3. igGroup::vfunc40 and func_0020B8F0: their rows.
4. rowcheck output 116-256, smallest first (func_002194F0, func_00203220, ...).

Skip: as alch252's hand-off, plus func_00219930, func_0022D670, func_0021E480 (327 lines).
Constructs for a ruling: `(igGroup*)node` and `(char*)` casts in func_00224540 (the callees'
prototypes func_00224760/func_00224700 are typed that way).
