# inline1 hand-off after ivt3 (writing `instantiateVtable` bodies)

Settings are fixed (inline2): `-inline level=8,bottomup` plus `config/alchemy_prefix.h`. Never add pragmas.
Standard form and scripts: as before, copies in `build/ivt3/` (`conv.py`, `syms.py`, `mapcmp.py`, `b.sh`, `jmap.py`,
`bdiff.py`, plus `rep.py REPORT UNIT...` listing non-100 ivt/dtor functions). ivt3 committed no code: two blockers.

## Blocker 1: the 1027D0 batch breaks game_31DE60's link (do this first)
- Converting igBlendFunctionAttr, igGeometryAttr1_5, igMaterialAttr, igTextureAttr (with `__dt__14igGeometryAttrFv`
  =0x10A6A0 from C, `__dt__15igRef<7igImage>Fv`=0x105460 kept as asm) compiles, but the link then fails:
  `game_31DE60.c.o: undefined reference to func_00106D50` (and func_0010A3D0). The bodies alone do it, without any
  symbol change: mwccgap no longer gives the template stubs their `func_` second symbol once the C has weak copies.
- The planned cleanup (callers onto mangled names) cannot be spelled in C: `__dt__22igRef<13igVertexArray>Fv` is not
  an identifier. game_31DE60's `func_00100200(arr, func_00106D50, 4, 2)` / `func_00100270(...)` are MWCC's array
  destroy/construct helpers, so the natural source is an `igRef<igVertexArray> x[2]` member array; rewriting those
  functions is a game-unit job. Short of that, `tools/cc.py` must keep the `func_` alias (asm_stub_aliases) always:
  a tool change for lane place2 / the orchestrator. Until one lands, 1027D0's bodies stay asm.
- jmap results to reuse: igGeometryAttr1_5 calls 0x10A6A0 (`__dt__14igGeometryAttrFv`, first user in C, drop its
  INCLUDE_ASM; 0x10A620 `igRef<igVec3fList>` copy sits between); igTextureAttr calls 0x105460 `__dt__15igRef<7igImage>Fv`
  (first user igTextureCubeAttr is asm; game_317E20 also uses func_00105460 by name: same alias problem).
  igBlendFunctionAttr and igMaterialAttr need no copies.

## Blocker 2: 238790's last body (igDataPump) and 1911B0's igVertexArray2
- 238790 has only `instantiateVtable__10igDataPumpFv` left (not 7). The original calls 0x109260 for `_destObj`
  (igRef<igObject>, offset 0x08); igVertexArray2 calls it for `_internalBuffer` (igRef<igObject>, 0x0C). 0x109260 is
  named `__dt__20igRef<11igLightAttr>Fv` (names1), emitted from C after igLightStateAttr::instantiateVtable. Without
  code folding, two igRef<igObject> users reaching it means it is really `__dt__16igRef<8igObject>Fv`. Next: rename
  it, then find why 1027D0's C emits igRef<igLightAttr>'s copy there and an igRef<igObject> copy early (.dead).

## Open targets (unchanged)
1027D0 (4, above). 1911B0 (7): igExternalImageEntry igFileImagePng igParticleArray igPsx2Image igPsx2ParticleArray
igPsx2VertexArray2 igVertexArray2 (+9 *Ext classes needing igContextExtInfoList). 1169E0 (21): see "## ivt3" list.
Do 1911B0/1169E0 bodies with no game-file alias users first (grep each copy's func_ name in src/game).

## Rows to read
matching-log "## ivt3", "## deadcopy1"; contributing rulings ivt1, ivt2, deadcopy1.
