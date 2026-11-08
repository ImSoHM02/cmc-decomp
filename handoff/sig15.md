# Hand-off: sig15 chain (after alch165)

Branch from alch165's last commit. Read `docs/matching-log.md` "## alch165" and "## sig15".

## Done (alch165, exact and linked, build byte-identical)
- `vfuncE0__16igVertexArray1_1...`, `func_0019E840`, `vfunc94__11igPsx2ImageFPCc` (1911B0); `vfunc54__6igInfoFP9igIGBFileP8igObject` (1169E0).
- `func_00244D00` now `(int handle)` in alchemy_241750 too (cast to `Ps2Node18*` in a local); the field is an igIntMetaField.

## Open, in order
1. `vfunc54__12igShaderInfoFP9igIGBFileP8igObject` (1DDC30, 49 diffs): row in `docs/hard-functions.md`.
   The target copies `object` to a stack slot before the inlined search (by-value item whose address is taken,
   the `igTObjectList::sortedFind` shape). Try an `int find(T* item)` on igTObjectList forwarding `&item`, then
   run the gates (other `find` callers must stay exact). Block: `build/alch165/b4.txt` (has the @head
   declaration of `func_00145B40` for 1DDC30; it returns bool).
2. `vfunc54__13igTextureInfoFP9igIGBFileP8igObject` (1027D0, 0x1148A0): same find copy (igRef `lw 0x98; sw 0x8C`),
   two branches (igTextureAttr: name from attr slot 0x8C `(1, D_00470AA0)`, freed via `D_00470AA0` slot 0xF4;
   igImage: field `D_0046F328` cached from igTextureAttr's meta, sprintf of a prefix and the name).
3. `vfunc54__19igAnimationDatabaseFP9igIGBFileP8igObject` (1DDC30, 0x1FFA50): `object == this` returns
   `func_00145B40(file, this, name or "", object)`; then five `func_001FF840(this, list, file, object)` tests on
   0x18/0x14/0x1C/0x20/0x24, then an igTransformSource search with a 0x1000 sprintf buffer.
4. The other render-list functions (`func_00244D50`, `0x244D90`, `0x244DA0`, `0x244E30`, `0x244E80`): int in 1911B0,
   struct pointers in 241750; unify like `func_00244D00`.

## Levers that worked
- A temporary `igStringRef` from `const char*` (callee takes `const igStringRef&`) instead of a named local:
  locals get the higher stack slots, temporaries the lower ones.
- `igRef<T> x = T::instantiateFromPool(...); igRef<T>::release(x);` where the target counts then drops
  (inc with null test, dec without).

## Avoid
- Named locals for values the target keeps as call temporaries (stack slots swap).
