# cpatch5 hand-off (2026-11-09)

Read `docs/compiler-id.md` "Differences 2 and 7" and `docs/matching-log.md` "## cpatch5".

The compiler is `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa`. `port_passes.py` takes `usefloatacc` and `fast_fptosi` as two more pass names. The older ids still build unchanged: `df-pl` keeps SHA-256 `47f4e061...`.

Open:
- 16 reviewed `config/gate_known.txt` findings have new fingerprints: equiv lines 21, 25, 47, 65, 66, 68, 71, 84, 87, 108, 116, 169, 193; behav lines 128, 184, 195. The new ones are printed in `build/cpatch5/gates_run2.txt` of this lane, or rerun the gates. Each needs re-review and a new entry.
- KD7 rows (`func_0032F440`, `func_002DFBE0`, `func_002C1500`, `func_002E7580`, `func_003C3130`) now get `cvt.w.s`. Some still have our `dsll32`/`dsra32` after it, from a cast the C wrote for 2.3's `fptosi` result. Respell them in a game lane.
- Three functions are slightly worse (`func_002C1A30`, `func_0032D6F0`, `func_00370D30`). These are float sums whose fusion changed, so respell them for the new rule.
- Many KD2/KD7 functions are still `INCLUDE_ASM`. A sweep that writes the dot-product and conversion functions should now get exact ones.
- `fast_fptosi` handles only what 2.4's check handles: a `float` source and a 32-bit int result. `(u32)` and 64-bit results still call the runtime, as in 2.4.

Scripts in this lane's `build/cpatch5/`: `cc1.sh` and `cmp.sh` (compile a test file with any compiler id), `dis.py` and `refs.py` (x86 listing and address references), `ptab.py` (pragma ids), `wrap.py`, `tailcmp.py`, `twin.py` (twins between builds), `ug.sh` (the unguard runs).
