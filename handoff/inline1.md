# inline1 hand-off after ivt4 (writing `instantiateVtable` bodies)

Settings are fixed (inline2): `-inline level=8,bottomup` plus `config/alchemy_prefix.h`. Never add pragmas.
Scripts in `build/ivt4/` (`conv.py UNIT CLASS... rm=FUNC`, `syms.py NAME=ADDR`, `jmap.py UNIT FUNC...`, `b.sh`,
`bdiff.py`, `mapcmp.py`, `rep.py`, `fscore.py`, `swap.py`). Tool changes now in: template stubs keep their `func_`
name (game C callers link), and pooled `$gp` literals used by two C units link to one copy.

## Copy recipe
Convert a batch, build, run `jmap.py`. For each `func_X -> __dt__...` pair: if the copy's `INCLUDE_ASM` sits right
after its (now C) user, name it (`syms.py`) and drop the `INCLUDE_ASM` (`conv.py rm=`); if it sits earlier, name it
and rename its `INCLUDE_ASM` to the new name. Touch `config/symbol_addrs.txt`, build, gates.

## Open
- 1169E0 (16 left, `grep -n 'INCLUDE_ASM(.*instantiateVtable'`): igLocationTable igMediaFile __internalObjectList
  igIGBFile igExternalInfoEntry igExternalIndexedEntry igExternalDirEntry igEventTracker igDriverDatabase igDirectory
  igAliasMemoryPool igArenaMemoryPool igStackMemoryPool igMallocMemoryPool igStandardQueue igPsx2File.
  Copies already named: `__dt__10igDirEntryFv` 0x11FA10, `__dt__6igFileFv` 0x122840 (users igExternal*Entry,
  igMediaFile, igPsx2File).
- 1911B0: igVertexArray2 (needs 0x109260 as igRef<igObject>), plus 9 *Ext classes needing igContextExtInfoList.
- 238790: igDataPump (needs 0x109260 too).
- 0x109260: renaming it `__dt__16igRef<8igObject>Fv` alone makes 1027D0's C keep its igRef<igObject> copy at
  0x102A70, after `arkRegister__33igVisualContextAttrDefaultManagerFv` (its calls match the original's; the copy
  is probably emitted for the exception-action table of its `igObjectRef` local). Find what that local really was
  in the original (a type whose destructor needs no copy), then retry the rename.
- `alchemy_1911B0`'s `func_001B8F40` matched as a scratch with pointer stores (`build/ivt4/scratch_b8f40.txt`,
  gitignored); it needs a typed struct before it goes in. Its 0.6f now links to the pool's one copy.
