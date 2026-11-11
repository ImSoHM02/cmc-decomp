# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 256 > cands.txt`, then `rowcheck.py cands.txt 100 256`. Copy the
.py/.txt tools from build/alch306 (set R in apply.py, guard.py, rowcheck.py, scan.py, genreg.py,
dumpasm.py). PS2 layer 23DC20..261EF0 is out.

alch306 (log "## alch306"): igPsx2VisualContext::vfunc15C exact; vfunc174 guarded at 9 diff;
func_001C54C0 down to 28 diff (still bare).

Open targets, in order
1. func_001B2DE0 (~130 words; read its callers for the arguments first). Not started.
2. `cands2.py 256` + `rowcheck.py cands.txt 100 256`: not run yet; smallest first.
3. igPsx2VisualContext::vfunc174 (row; 9 diff, float registers only; block build/alch306/w1.txt).
   The 1.0f is loaded right after the first copy load in the target and lands in f0.
4. func_001C54C0 (row; 28 diff, registers only; block build/alch306/c4.txt). Next: one
   `tools/mwdump.py` dump of c4 to read the invariants' virtual-register order.
5. func_001B6630 (row, 102): see its row.

What worked
- vfunc15C: `sqrtf(v.dot(v))` where the target reloads x for the scale (igVec3f::dot does not
  reuse its loads); `v[1]`/`v[2]` (operator[]) where the target keeps `&v.y`/`&v.z` in
  s-registers across a call. Look for both in the other light setters and normalisers.
- func_001C54C0: a sub-expression as its own statement (`a = ((a >> 1) & 0x7F) + (a & 1);`)
  moved the loop tail's schedule to the target's (37 -> 28).
- Branch arms in the target's layout order; int literal to float gives mtc1/cvt.s.w; a loop
  invariant as a local before the loop moves MWCC's hoisting order.

Avoid
- Heredocs and `python -`; write files with the Write tool.
- Guarded bodies with an unfolded constant draw an equiv_check WARN: leave them bare.
Skip: the old Skip list (rows; igCapabilityManager::vfunc58; func_00114110; igRef dtor copies;
func_00103A30; vtable ctors/dtors; func_001B0420; igVec `__as__`; func_001DB710/7E0;
func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68; igPsx2VisualContext vfunc100;
igVertexArray2Helper::vfuncAC), func_001D8250, func_001DC0A0, func_001C7DE0,
igVertexArray2Helper::vfuncB0, igVisualContext::vfunc41C, func_001C9820/9A30, func_001DACB0,
igTextureAttr::vfunc58, vfunc2F8.
