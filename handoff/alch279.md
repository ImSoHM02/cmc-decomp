# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: build/alch316/rc.txt
(instruction counts). Copy the .py/.txt tools from worker_tools/alch316 (apply.py, guard.py: set R; the
newer scripts find the worktree themselves). PS2 layer 23DC20..261EF0 is out.

alch316 (log "## alch316"): func_001C25B0 and igImage::vfunc54 exact. Guarded with rows:
func_001C7750 (108, switch delay slots), func_001A7940 (34, one loop index fold).

Open targets, in order (rc.txt, smallest first, rows and Skip removed)
1. igPsx2VisualContext::vfunc11C (172), func_001D8C00 (176, 1C9820), igVertexArray2Helper::vfuncE0 (180),
   func_00196BD0 (188), igPsx2VisualContext::vfuncBC (188), func_001D63A0 (196), then on up rc.txt.
2. vfunc110 (168): jump table on prim calling func_001B6630 (a row, skipped); after that function.
3. Rows: func_001A7940 (the `(i + 11) << 2` fold: try an index local), func_001C7750 (switch).

What worked
- A module-local inline helper reproduces "load all arguments, then test one" (func_001C25B0's
  insertString); pending a ruling.
- `if (_pClut._ptr)` where the target shares one load between the test and igRef::operator='s
  own test; `_pClut.instantiate(pool)` for release-then-store of a new object.
- `unsigned char n = (...) >> 4; if (n != 0)` gives one `andi` + `beqz`; `if (n)` gives two,
  `> 0` gives `blez`.
- `x == 0 || x == 1` on an enum gives the branch-materialised bool (`li 1`/`bnez`/`li 0`, `andi`).
- Look for a matched sibling first: igIndexArray::vfunc54 and igVertexArray1_1::vfuncF0 were the
  templates for func_001A7940; func_0019E5A0 (igClut copy) for igImage::vfunc54.

Avoid
- igXxxMetaField::vfuncDC family (1C9820): igIntMetaField's unfolded igStringRef null test.
- Heredocs, `python -`, multi-step shell chains (the harness refuses them); write scripts.
Skip: rows; igCapabilityManager::vfunc58; func_00114110; igRef dtor copies; func_00103A30;
vtable ctors/dtors; func_001B0420; igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0;
igPsx2ImageConvert 0x64/0x68; igPsx2VisualContext vfunc100; func_001D8250, func_001DC0A0,
func_001C7DE0, igVertexArray2Helper::vfuncA8/AC/B0, igVisualContext::vfunc41C,
func_001C9820/9A30, func_001DACB0, igTextureAttr::vfunc58, vfunc2F8, vfunc1E0, func_001B2DE0,
vfunc174, func_001C54C0, func_001B6630, igImage::vfunc90 (250 instr, not a vfunc54 twin).
