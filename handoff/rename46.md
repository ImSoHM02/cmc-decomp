# rename46 hand-off

Base fbb60b70. Batch split and full build byte-identical. Log: docs/matching-log.md `## rename46`.

Applied (headers marked `hand: rename46`):
- igMetaObject `_abstractProxy` as `igMetaObject* (*)()`; stage.h UnkMemFile `proxy` the same;
  game_2AB7A0/game_340C20 casts dropped, game_33D360 `D_005032F0` typed; func_0015D750 calls it bare.
- `_stack_size = 0x00030000` (symbol_addrs), ignored_addrs `low_memory` split around 0x30000.
  Side effect: four data words in data_3FE1E4/data_416C18 now read `.word _stack_size` (same bytes);
  a later lane matching those tables may want them back as numbers (needs a per-address override).
- igNamedPoolTable: `__ct__...Fv` (0x153EF0), virtual `__dt__...Fv` (0x153F90, slot 0x100, was
  vfunc100), static `__nw__16igNamedPoolTableFUi` (0x159510) / `__dl__16igNamedPoolTableFPv` (0x159550);
  func_00135060 `new igNamedPoolTable`, func_00136910 `delete D_00470AC8`.

Exact and bare: func_0018AD20 (200 B).

Blocked: igNamedPoolTable ctor/dtor bodies (exact in the objdiff base, blocks build/rename46/b3.txt).
A C ctor makes the compiler emit `__vt__16igNamedPoolTable` and cc.py refuses it (34 slots still
free `func_` functions). Adding `__vt__16igNamedPoolTable = 0x00460A00` alone also breaks the full
build. Do not retry without the slot batch. Row: hard-functions "rename46".

Open targets, in order:
1. igNamedPoolTable slot batch: every `func_` slot of vtable 0x460A00 as a mangled member, plus the
   vt symbol; then put b3.txt in bare.
2. igTransformSequence1_5 vfuncEC (row "rename45"; not reached here).
3. Carried: 0x109260 rename (alchemy_1027D0 weak-copy order), then igVertexArray2 instantiateVtable.

Scripts: build/rename46/rename46.py (batch), docs46.py, put.py; blocks b2.txt (func_0018AD20), b3.txt.
