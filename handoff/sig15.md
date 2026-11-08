# Hand-off: sig15 (cross-unit signatures)

Branch from main `55cd9a2`. Read `docs/matching-log.md` "## sig15" first.

## Done (fresh builds byte-identical, vtfix 456 same)
- igObject 0x48 `(igMetaObject* meta)`, base + igPsx2Image/igPsx2ParticleArray/igPsx2VertexArray1_1 (none read it).
- igFile 0x6C `int (const void* buffer, int size, int count)`, the write; overrides igMediaFile, igPsx2File, igMemoryFile.
- igImageUtils 0x54 dropped (vtable ends at getMeta 0x50, then padding). igImageLoader 0x54
  `bool (igStringObj*, igImage*)` (igTgaLoader), igImageConvert 0x54 `igImageConvertFunc (unsigned int, IG_GFX_TEXTURE_FORMAT, bool)`
  (igPsx2ImageConvert); the converter typedef `void (*)(void*, const void*, int)` is provisional.
- igThreadManager 0x54 returns `igThread*`; igLibraryLoader gets a 0x54 placeholder and 0x58 `void (igRef<igLibrary>*)`
  (provisional: one caller, no vtable; could also be a by-value `igRef<igLibrary>`, same caller code).
- igInfo 0x54 `bool (igIGBFile* file, igObject* object)` + igShaderInfo/igTextureInfo (bodies only, provisional).
- `vfunc9C__11igPsx2ImageFP6igFile` exact (lever: `igTakeOver`, not `igTakeReference()`, which stores a zero byte).

## Open, in order
1. `vfuncE0__16igVertexArray1_1FPUiiiP15igVisualContext` (1911B0): unblocked by 0x48. Sketch from the asm:
   new array (igRef, igTakeOver) from `func_00160E30(this)`; `array->_memPool = _memPool` (igRef assign);
   `result = array->vfunc58(format, count, access, context)`; `n = min(_count, count)` unsigned;
   `func_001AE0F0(&tmp /*sp 0x88*/, format, vfunc5C())`; loop `func_001A7020(array, i, this, i, &tmp)`;
   `array->vfuncB4(); array->vfunc48(_Meta); vfunc48(_Meta); func_001A7C10(this); func_0014F610(_data);`
   then take over 0x8/0x20/0x24/0x28/0x1C and `_memPool`, zero the array's fields, `vfunc4C(_Meta); vfuncE4(); return result;`
2. `vfunc94__11igPsx2ImageFPCc` (1911B0), now that igImageLoader 0x54 is typed.
3. `func_0019E840` (1911B0), uses 0x5C/0x60 and the write.
4. `vfunc54__19igPsx2ThreadManagerFv` (1169E0): block `build/sig15/b2.txt` (needs a `func_0015ECA0` prototype; see the log for its score).
5. igInfo 0x54 bodies (`vfunc54__6igInfoFP9igIGBFileP8igObject`, 1169E0) once `func_00145B40` has a prototype.

## Avoid
- `igTakeReference()` temporaries where the target has no zero-byte store: use `igTakeOver`.
