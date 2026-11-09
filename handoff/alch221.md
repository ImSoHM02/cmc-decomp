# alch221 hand-off (alchemy_1C9820 bare functions under 400 bytes)

## Done (exact, unguarded, linked)
- `func_001D4A20` box against plane: empty-box test, then `bool cuts = func_001D60B0(plane, box);
  return cuts ? IG_VOLUME_OVERLAP : IG_VOLUME_OUTSIDE;` (the bool local gives the target's
  `andi 0xFF`; returning the call's ternary directly drops it).
- `func_001DBCE0` quaternion from angles: the four shared products declared before the first store
  (`cxcz`, `sxsz`, `szcx = sz * cx`, `czsx = cz * sx`), `z = cy * szcx + sy * czsx`.

## Open, in order (rows in docs/hard-functions.md, lines ~372-379)
1. `func_001DA6A0`: 1 diff with alch219's body and `float sx, sy, sz, cx, cy, cz, sxsy, cxsz;`
   (colouring solved). Only m20's `mula.s` operand order is left and defuse_check WARNs, so it is
   bare. Next: m11 spelled `cx * cz + sxsy * sz`, or make m20 the first user of `cx * cz`.
2. `func_001DA530` (9, guarded): three `add.s` operand orders; alch221's spellings were worse.
3. `func_001DA0F0` (12, guarded): v loaded first but multiplied on the right.
4. `func_001D4290` (26): load order right, only the argument colours differ.
5. `func_001DBED0` (23), `func_001D71F0` (46 best), `func_001D6AF0` (76, not tried).

## Skip
`func_001D90E0`/`func_001D9160` are `__dt__igRef<...>` weak copies (the split names them so);
`func_001DB8C0`, `func_001DB710`/`func_001DB7E0`, `func_001D8250`, `func_001D9B10`, the
`vfuncDC` sprintf bodies, the 48-byte copies at 0x1DDAE0...

## Scripts (build/alch221/, gitignored)
- `decl.sh` + `decls.txt`: declaration orders of DA6A0's locals (b3.txt body); `m20.sh` + `m20.txt`:
  m20 spellings on `d_3.txt` (the 1-diff body); `cxcz.sh`; `sph.sh` (D71F0 variants, `s_4.txt` = 46).
- alch219's `guard.py`/`drop.py` copied here; `k8.txt` (DBCE0 exact), `a2.txt` (D4A20 exact).
