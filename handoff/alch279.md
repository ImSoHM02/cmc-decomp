# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: build/alch316/rc.txt
(instruction counts). Copy the .py/.txt tools from worker_tools/alch319 (apply.py, guard.py: set R; the
newer scripts find the worktree themselves). PS2 layer 23DC20..261EF0 is out.

alch319 (log "## alch319"): igPsx2VisualContext::vfunc11C, func_001D8C00, func_00196BD0 exact.
Guarded with a row: func_001D63A0 (48, float registers only).

Open targets, in order (rc.txt, smallest first, rows and Skip removed)
1. func_001B05C0 (200, 1911B0: nested format switches, writes -1 then a code to *t0),
   igPsx2ImageConvert::vfunc58 (200), func_001D43A0 (200, 1C9820: box by matrix, 8 corners, float heavy),
   igPsx2VisualContext::vfunc438 (208), igImage::vfunc7C (212), then on up rc.txt.
2. func_001B6630 and vfunc110 (rows): try alch319's lever below on the texture-coordinate pointer.
3. Rows: func_001D63A0 (corner z/y register swap), func_001A7940, func_001C7750.

What worked
- `unsigned int component = _texCoordIndex[0] + 11;` then `_pVertexArray->_vdata[component]`: the
  unsigned index keeps the explicit `addiu 11` (an int index folds it into `lw 44(...)`). This is
  exactly func_001B6630's row problem: try it there first.
- Re-reading `_pVertexArray->_vdata` rather than a `void** vdata` local fixed a v1/a0 swap.
- Switch compare order 1, 2, 0 = cases written 0, 2, 1 (MWCC compares last-first).
- `if (p) igObjectRef::release(p);` for a static release of global lists (func_001D8C00).
- func_001321B0 (alchemy_1169E0) is the template for meta-field registration lists (func_00196BD0).
- `if (box->_min.x > box->_max.x) return 0;` gives the target's `c.le.s` + `bc1t` over a `b` return.

Avoid
- igVertexArray2Helper::vfuncE0 and igPsx2VisualContext::vfuncBC: mangled `Fv` but read argument
  registers; they wait for a rename batch (proposed-names, alch319).
- Heredocs, `python -`, multi-step shell chains, `sed` chains with `&&` plus python (refused).
Skip: as alch316's list (rows; igCapabilityManager::vfunc58; func_00114110; igRef dtor copies;
func_00103A30; vtable ctors/dtors; func_001B0420; igVec `__as__`; func_001DB710/7E0;
func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68; vfunc100; func_001D8250, func_001DC0A0,
func_001C7DE0, igVertexArray2Helper::vfuncA8/AC/B0/E0, igVisualContext::vfunc41C,
func_001C9820/9A30, func_001DACB0, igTextureAttr::vfunc58, vfunc2F8, vfunc1E0, vfuncBC,
func_001B2DE0, vfunc174, func_001C54C0, igImage::vfunc90), plus the alch319 brief's Skip list.
