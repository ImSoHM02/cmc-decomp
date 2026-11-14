# alchemy_1DDC30 large functions (after alch470)

Band: `cands_range.py alchemy/alchemy_1DDC30 0 FFFFFFFF 80 700 --root WT`, smallest first.
Scripts: `build/alch470/` (cands_range.py, fam.py, put_bare.py NAME BODYFILE, docs_add2.py + rows.txt).
Run try.sh, py and git as separate plain commands; `try.sh ... -v` prints the side-by-side diff
(always written to build/try/alchemy_1DDC30.chk). Guard with `try.py put UNIT BLOCKS --guard` (venv python).

Done: alch466 three exact (1892 bytes). alch468 `func_00201FF0` guarded (25 diff). alch470
igAnimationCombiner `vfunc58` guarded (300 diff), no new exact function.

type1: typed D_00473DF0..D_00473E98 above `func_002234B0` (now exact, 1304 bytes). Their creator
is not in the split (no store by name anywhere); classes come from slots and fields, marked "slots"
where only a bool slot 0x78 backs them. Levers: a `pixels` local, one reused `igClearAttr* clear`
local (s0), `black` declared before the `_clearMode`/`_mask` stores and `white` after them.

`func_00224CF0` is NOT a twin (other globals D_00473EB0..D_00473FB0). Types read from its asm:
EB0 ? (sw 2 @0xC, sb 1 @0x18, sw -1 @0x14, sw 1 @0x24); EC8/ED8/EE0/EE8/EF0 unit 0..4 setEnabled(1);
ED0 unit 0 setEnabled(0); EB8 78(0); EC0 igClearAttr (mode 2, `_depth` 1.0, `_depthF` 1.0f);
F00 igClearAttr (white, mode 3); F08 78(5),5C(0); F10/F18/F20 78(1) units 0,1,2; F28/F30/F38 same;
F40/F48/F50 igColorMaskAttr (0,0,0,0)/(0,0,0,1)/(1,1,1,0); F58 78(0); FA8 78(1); FB0 blend (4,5);
EF8 mode 2 at 0xC, unit 0; then `igRef<igGeometryAttr> g = func_00224B80();`, F60's 0x20 list
cleared inline (release loop, zero loop, count 0) and func_00161B00(list, g); F68 ortho
func_001DAA00(&_m, -1,1,-1,1,-5,5); F70 look-at func_001DACB0(&_m, eye(0,0,5), (0,0,0), up(0,1,0));
F80/F78 78(0); F88 igColorAttr setColor((0,0,0,1)); FA0 78(1); F98 80(2), 78(0) (stencil func?);
F90 78(1), 7C(1). Not tried.

Open targets, in order
1. `func_00201FF0` (25 diff) and igAnimationCombiner `vfunc58` (300 diff): read their rows.
2. `func_0022D270`, `func_00202500` (alch466 rows/notes, drafts in worker_tools/alch466 e1.txt, b1.txt).
3. `func_00205030` (400, char* object family; not started), `func_002281E0` (igSorter package draw,
   inlined binary search + setCount), `func_00218DD0` (ini shader factory, ~15 untyped callees).
4. `func_00224CF0` (types above), `func_00223E80`, `func_002253A0` (node views still partly
   untyped), `func_00203400`.
Skip: the brief's skip list; every function with a hard-functions row.
