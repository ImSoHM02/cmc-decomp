# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 256 > cands.txt`, then `rowcheck.py cands.txt 100 256`. Copy the
.py/.txt tools from build/rename28 (set R in apply.py, guard.py, rowcheck.py, scan.py, genreg.py,
dumpasm.py). PS2 layer 23DC20..261EF0 is out.

rename28 (log "## rename28"): the batch is in (igVisualContext slot 0x70 `(x, y, text)`;
func_00246FF0/func_00247010 in ps2layer.h with `void*` pointers; func_0015D390 in igMetaObject.h;
igPsx2LightEntry `igVec3f _70`). igVisualContext::vfunc68 exact.

Open targets, in order
1. func_001C54C0 (row; 37 diff, registers only): draft `build/rename28/c54b.txt`. Next: locals
   for the other loop invariants in the target's hoisting order, or a shared expansion inline.
2. igPsx2VisualContext::vfunc15C: rename26's block (`build/rename28/b4r26.txt`, `_70` now an
   igVec3f) scores 137 diff, 133 vs 139 words: unworked; start from the asm, not that draft.
3. func_001B2DE0 (~130 words; read its callers for the arguments first).
4. `cands2.py 256` + `rowcheck.py cands.txt 100 256`: not run yet; smallest first.
5. func_001B6630 (row, 102): a local inline with the component index gave 105; try a member
   inline on igVertexArray in a test-only header copy, or the start through a second accessor.

What worked
- Branch arms in the target's layout order: `if (flag) {...} else {...}` rather than `if (!flag)`
  (vfunc68 went 20 diff -> exact).
- An int literal assigned to a float global (`D_003F3130 = 1000000;`) gives `mtc1`/`cvt.s.w`.
- A loop-invariant written as a local before the loop moved MWCC's hoisting order to the target's.
- Header batch: test the first header with try.sh on a stub block (`build/rename28/stub.txt`),
  then the rest, one `configure.py --split`, one `ninja -j4` (about 5 minutes at -j4).

Avoid
- Heredocs and `python -`; write files with the Write tool.
- Guarded bodies with an unfolded constant draw an equiv_check WARN: leave them bare.
Skip: the old Skip list (rows; igCapabilityManager::vfunc58; func_00114110; igRef dtor copies;
func_00103A30; vtable ctors/dtors; func_001B0420; igVec `__as__`; func_001DB710/7E0;
func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68; igPsx2VisualContext vfunc100;
igVertexArray2Helper::vfuncAC), func_001D8250, func_001DC0A0, func_001C7DE0,
igVertexArray2Helper::vfuncB0, igVisualContext::vfunc41C, func_001C9820/9A30, func_001DACB0,
igTextureAttr::vfunc58, vfunc2F8.
