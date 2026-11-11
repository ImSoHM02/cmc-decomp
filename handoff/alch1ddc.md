# alchemy_1DDC30 hand-off (after alch321)
Scripts: `build/alch321/` (apply.py, guard.py, rowcheck.py, head1.py with R set; cands2.py;
twinfind.py). apply.py and guard.py do not place `//== @head` lines: add prototypes by a small
script after the `/* hand: alch321 */` lines near `func_00160E30`'s declaration (ap1-ap3.py).

Done in alch321 (exact, unguarded):
- func_0021C130 (436 bytes): by-value igRef<igDriverDatabase>; new inline `igStringObj::getString()`.
- func_00203220 (468 bytes): box over a transform sequence's keys; new inline `igAABox::makeEmpty()`.
Guarded: func_002194F0 (row in hard-functions.md, 15 diff lines, s-registers only; dump in
build/alch321/dread.txt).

Levers that worked
- An inline getter written as a call argument: its branch comes after the earlier arguments'
  loads (`lw a0` in the `bnez` delay slot). A local with `if (!s) s = D_003F0408;` before the call
  put the load after the join. May also settle alch318's alchemy_1169E0 rows (func_00166360,
  func_00167F50, igPsx2Folder::vfunc58/5C): another lane's unit, not tried here.
- `igRef<igAABox> x(...)` then `x->makeEmpty()` reads the pointer once; the written-out chained
  stores re-read it before the max stores.
- Success path nested (`if (isA) { ... return true; } return false;`) where the target lays the
  success block first.

Open targets, in order
1. func_002194F0 row: try `mwdump_read --sim` on value's live range.
2. rowcheck 116-256 from func_00208830 (float, sqrt `c1` ops: check how other units write sqrtf),
   func_0020E4A0, func_00220CF0, igPsx2EnvironmentMapShader::vfuncC4, func_00204560, ...
3. func_002018D0 (binary search), func_002143F0 (inline child count; drafts in alch318's m1/m2).
4. func_00222F90 row; igGroup::vfunc40 and func_0020B8F0 rows.

Skip: as alch318's hand-off (alch252's list, func_00219930, func_0022D670, func_0021E480).
Constructs for a ruling: `igStringObj::getString()` and `igAABox::makeEmpty()` (new inline
members in generated headers, hand-marked).
