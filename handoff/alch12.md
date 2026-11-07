# alch12 hand-off

Open targets, in order:
1. **Weak destructor copies in `alchemy_1027D0` (block 1 below).** About 25 functions of 128 bytes, the cheapest bytes left. They need one rename first.
2. `arkRegisterFields__*` in `alchemy_1027D0` (about 40, 200-900 bytes): `build/tools-shared/worker_tools/alch10/genfields.py NAME...`, behind `NON_MATCHING`. Not tried in this lane.
3. `igTextureCubeAttr` and the `igMaterialAttr`/`igBlendFunctionAttr` families (block 2).
4. `alchemy_1C9820`: not started. The by-value matrix returns and `arkRegisterFields__7igAABoxFv` are still untested.

## 1. Destructor copies
The compiler emits `igRef<T>`'s destructor as a weak copy right after the `instantiateVtable` that first uses it, and those positions match the original. `build/alch12/t/dtorder.py alchemy_1027D0` prints both orders. Names read off that alignment:
- `func_00102900` `__dt__24igRef<15igVisualContext>Fv`
- `func_00104970` `__dt__22igRef<13igTextureList>Fv`
- `func_001049F0` `__dt__6igInfoFv`
- `func_00104A90` `__dt__13igNamedObjectFv`
- `func_00109260` `__dt__20igRef<11igLightAttr>Fv`
- `func_0010B600` `__dt__32igRef<23igNonRefCountedAttrList>Fv`
- `func_0010DF00` `__dt__23igRef<14igAttrListList>Fv`
- `func_0010DF80` `__dt__25igRef<16igMetaObjectList>Fv`

Applying them (drop the `INCLUDE_ASM`, add the name) compiled, then failed at the link with `undefined reference to __dl__FPv`. The copies call the global `operator delete`, which is `func_001004F0`, and that symbol has no such name yet. Game files call it by address (`game_2B7750`, `game_309F50`, `game_317E20`, `game_31DE60`, perhaps more), so this lane could not rename it and took the copies back out.
**Next:** a lane allowed to edit those game files names `0x1004F0` `__dl__FPv`, then applies the eight names. `build/alch12/t/batch2.py` holds the list. The link was never reached past that error, so byte identity with these copies is unproven.

Copies that the current C emits elsewhere or not at all, so they need more than a name:
- `func_00103040`: same shape as `igStringRef`'s destructor (it calls `func_0016BEE0`), but it sits at 0x103040 and the base object emits that destructor after igNamedObject's.
- `func_001030C0`, `func_00106D50`, `func_00107DB0`/`E30`/`EB0`, `func_0010A3D0`/`450`/`4D0`/`620`, `func_0010FAA0`, `func_001165F0`..`func_00116960`: T unknown; read the neighbours.

## 2. Blocked on game-file names
- `igTextureCubeAttr`: the asm shows `_cubeImage` is an array of six `igRef<T>` built with `func_00100270` and destroyed with `func_00100200`. `func_001054E0` looks like the element constructor and `func_00105460` the element destructor. `func_00105300` looks like the base destructor (it takes the object and 0, and `__dl__8igObjectFPv` follows); its body was not read. `game_317E20` names `func_001054E0` and `func_00105460`.
- `igMaterialAttr` and `igBlendFunctionAttr`: `_Meta` is `D_0046EEA0`/`D_0046F1D8` and the register functions are `func_00108A50`/`func_0010D690`. `game_312140` and `game_340C20` use those names.
- `func_00103AC0`, `func_00103FF0`, `func_00104280`, `func_00104510`, `func_00108CB0` look like `instantiateFromPool` copies; `func_00103AC0` and `func_00103FF0` are called by game files. Check the other three before renaming.

## What worked
- Order: `genslots`, `sigbase`, `fixkept` on the same spec, `put`, `chk`, `applysyms`, `touch config/symbol_addrs.txt`, gates. `alchemy_meta` was not needed for slots that already have a placeholder.
- `genslots.py` misses fields whose comment has a two-digit offset (`/* 0x0C`): my `sed` fix did not apply. Write those slots by hand or fix the regex.
- The `func_` thunks pair by name through `extern "C"` prototypes; `chk.py` prints them as `ambiguous`, so score them with the gates.

## Avoid
- A full gate run takes about 2 minutes after a symbol change. Budget for it: this lane spent 6 minutes on three runs.
- `applysyms.py` needs `NAME = 0xADDR; // type:func` lines. Other formats are skipped silently.
