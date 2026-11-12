# rename41 hand-off

Base 5a1ef8f3. Slot batch applied in one split, full build byte-identical (re-checked after the
bodies with a fresh `configure.py --split` and `ninja -j4 build/SLUS_209.40.ok`).

Applied (symbol_addrs, headers marked `/* hand: rename41 */`):
- igCallStackTracer / igPsx2CallStackTracer 0x58 `unsigned int* vfunc58(int x, int depth)` (`...Fii`).
- igTransformSequence(pure) / igTransformSequence1_5 0xE0 `void vfuncE0(unsigned char drivenChannels)` (`...FUc`).
- igEnvironmentMapShader2 / igPsx2EnvironmentMapShader 0xB8, 0xBC, 0xC4, 0xC8
  `void (igCapabilityManager* manager)` (`...FP19igCapabilityManager`); the pass builders
  `func_00235FC0`, `func_002363E0`, `func_00236790`, `func_00236BE0` take `(shader, manager)`.
- igVertexArrayHelper 0x9C and igNamedPoolTable 0x88 were already applied by rename38.

Exact and bare (alchemy_1DDC30): igPsx2EnvironmentMapShader `vfuncB8` (lever: `level > 2` /
`level > 1`, not `>=`), igTransformSequence1_5 `vfuncE0` (first try, vfuncDC idioms).

Open targets, in order:
1. igEventTracker `vfunc60` (alchemy_1169E0, 1096 instructions) is now unblocked: call
   `_callStackTracer->vfunc58(D_003F0010, value + 1)`. m2c draft
   `build/tools-shared/m2c/alchemy/alchemy_13C170/func_00140370.c`; shape and varint
   idioms in `handoff/alch1169lo.md` (alch416).
2. igEnvironmentMapShader2 `vfuncB8` (base, alchemy_1DDC30, 84 instructions): unblocked, outside
   this lane's list. C8, BC, C4 with manager; `_configured = true`; with `_envMapTexture`: an
   igAttrList from `instantiateFromPool`, `func_00161B00` appends, `_applyType` = 2,
   `func_00211920` / `func_00114410` as in the Psx2 vfuncC4, then four appends.
3. igEventTracker `vfunc90` (1176, the formatter), per alch1169lo.md.

Scripts: build/rename41/ (rename41.py batch, docs41.py, eng41.py, b8b.txt, e0.txt, plus
rename40's apply.py, guard.py, slot.py, cmpfn.py, opdiff.py, mkov.py with R set).
Log: docs/matching-log.md `## rename41`.
