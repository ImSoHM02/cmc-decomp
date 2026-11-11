# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 400 > cands.txt`, then `rowcheck.py cands.txt 0 400` (decimal size
bounds) drops rows and other units. Copy the .py tools from build/alch302 (set R in apply.py,
dumpasm.py, guard.py, rowcheck.py, scan.py, genreg.py). PS2 layer 23DC20..261EF0 is out.

alch302 (log "## alch302"): exact func_001B8FF0, func_001C2AB0, func_001C7050 (1911B0) and
func_001D8EC0 (1C9820); a new row for func_001B6630 (102 diff, bare).

Open targets, in order
1. `cands2.py 400` through rowcheck: not run by alch302; smallest first.
2. func_001C54C0 (CLUT builder for func_001C5390: widths a1/a2, 256 or 16 entries, each word
   two channels expanded to 8 bits, then func_001B3BE0, igClut::instantiateFromPool(NULL),
   slot 0x5C(7, n, data), func_001B3E20; returns the handle). No twin; unstarted.
3. func_001B6630 (row): only the texture-coordinate pointer is left (unfolded `+11`, a ternary
   start in a0); try an inline taking the component index.
4. func_001B2DE0 (~520 bytes, args unclear), igVisualContext::vfunc68 (after the slot 0x70
   retype), func_001C9820/9A30 via a func_001D8510 loop, func_001DACB0 (s through a copy),
   igTextureAttr::vfunc58, igPsx2VisualContext vfunc15C/vfunc2F8, igVertexArray2Helper::vfuncB0,
   igVisualContext::vfunc41C.

What worked
- Twin of a matched body: func_001B2120 was the template for both list builders (only the
  sizes, globals and the tail differ).
- `x > 1` for `slti at, ..., 2` where `x >= 2` gives `slti v1`.
- By-value igObjectRef result kept in a typed ref: `igRef<T> v = (T*)f(...)._ptr;` (copy with
  add-ref, then the temporary released); plain `igObjectRef v = f(...)` elides the copy.
- Assign-then-release of a freshly made counted object: `field = T::instantiateFromPool(p);
  igRef<T>::release(field);`.
- An if/else chain assigning the result in every branch (no pre-set) for a value passed
  straight to a call.

Avoid
- Guarded bodies with an unfolded constant draw an equiv_check WARN: leave them bare.
- Heredocs in Bash are refused by the harness: write files with the Write tool.
Skip: rows; igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies (func_00116670/
166F0/16770/16960); func_00103A30; igVec*MetaField vfuncDC; vtable ctors/dtors, instantiateVtable;
func_001B0420; igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68;
igPsx2VisualContext vfunc100; func_001D8250, func_001DC0A0; igVertexArray2Helper::vfuncAC; func_001C7DE0.
