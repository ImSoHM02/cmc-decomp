# sinit1 hand-off (alchemy_1DDC30 static initialiser)

Read: `docs/matching-log.md` "## sinit1" (and "## order2" Q3 for the background).

Open targets, in order
1. Tool change in `tools/cc.py` (orchestrator or a tools lane): prove the addresses of the data a
   C `.init` section refers to by pairing its `%hi`/`%lo` relocations with the original
   static-initialiser words (the unit's `asm/data/.../UNIT_init.data.s` piece, `lui`/`addiu` at the
   same offsets), as `name_data_refs` does for a function with its asm file. The 15 anonymous
   12-byte registration blocks (`@605`, `@606`, ... one `.bss` section each) must land at
   `global - 0x10`. The `.ctor` word needs `__sinit_alchemy_1DDC30.c` at 0x45B370.
2. Then in `config/main.yaml` drop `[0x35B3F0, data, alchemy/alchemy_1DDC30_init]` and
   `[0x35BC64, data, alchemy/alchemy_1DDC30_ctor]`, so the compiler's `.init` (0x368 bytes; the
   piece is 0x370 up to 0x35B760, check the 8 bytes of padding) and `.ctor` link at the C unit's
   `.init`/`.ctor` subsegments. The `.bss` can stay an asm piece (`data_place` cuts the globals out).
3. Apply the source change: `git apply build/sinit1/globals.patch` if the lane's gitignored
   scripts are still there; otherwise rebuild it with order2's `mk1ddc.py` plus `D_00473D98`
   (`igRef<UnkPathResolver> D_00473D98(NULL);` with `class UnkPathResolver` moved above the
   `#ifdef NON_MATCHING` of `func_0021CA90`). It deletes the 37 tail lines 0x238360-0x238710.
4. Name 0x13D960 (bare `func_0013D960`, unit alchemy_1169E0) `__dt__24igRef<15UnkPathResolver>Fv`
   in `config/symbol_addrs.txt` (needs the orchestrator's agreement: a placeholder class name).
5. `configure.py --split`, `ninja -j4 build/SLUS_209.40.ok`, then `guarded.py --list` (115 now;
   expect 115 - 37 = 78 if the tail and four destructors link from C).

What worked
- Object-level checks pass: `.init` equals the original word for word modulo relocations
  (`build/sinit1/cmpinit.py`), 1715 functions same / 0 differ against the undefined-globals copy
  (`cmpobj.py`), and with the three new names the tail is the original's four destructors.

Avoid
- Don't try to place the blocks by naming them: they are compiler locals. Moving the unit's whole
  `.bss` to C would need about 280 more definitions in exact order (788 asm labels, about 505
  defined by C).

Also: with the three names, objdiff scores the C copies of the AlphaState and PixelPipelineMode
destructors 100% (bare 115 -> 117). Deleting their INCLUDE_ASM lines (0x2225D0, 0x222650) is
untested: check where the C emits them before a full build.
