# Hand-off: sig22 chain (signatures and prototypes)

Merge sig22's last commit. Read `docs/matching-log.md` "## sig22".

## Done
- 0x15F4F0 is `igObject::operator new(size_t size, int extra)` (`__nw__8igObjectFUii`), in C and exact:
  `return (char*)D_00470AA0->vfuncC4(size + extra) + extra;`. All 368 `new (NULL) X` sites now read
  `new (0) X` (7 alchemy files); `func_00159510` calls `operator new(size, 0)`. Every object names
  `__nw__8igObjectFUii`, none the old `FUiP12igMemoryPool`.
- igCallStackTable slots: 0x60 `int (unsigned int* stack)` append, 0x64 `int (unsigned int* stack)` find-or-add,
  0x68 `int (unsigned int* stack)` find (-1 if absent), 0x6C `unsigned int (unsigned int* stack)` hash,
  0x70 `void (unsigned int* stack, int index)`. Renamed in `config/symbol_addrs.txt` (`...FPUi`, 0x70 `...FPUii`).
- `vfunc64__16igCallStackTableFPUi` in C (`if (index != -1) return index; return vfunc60(stack);`).

## Open, in order
1. `vfunc60__16igCallStackTableFPUi` (guarded, 86%): row in `docs/hard-functions.md` (top of "Open").
2. `vfunc54__12igMemoryPoolFv` (hook `D_00470A90(this, a1, a2)` else `a2 == 4`): find a caller for a1's type.
3. `vfunc190__17igArenaMemoryPoolFv`: a tail call `D_00470B60->vfunc30(a1, a2, a3)`; D_00470B60 has no
   declaration yet (users: `alloc__18igMallocMemoryPoolFUiUs`, `func_001505C0`, `func_00150630`,
   `func_00156F10`, `func_001575E0`); type it from those first.
4. `func_001BD3B0` one prototype: alchemy_1027D0 declares `bool (igVisualContext*)`, alchemy_1911B0 defines
   `bool (igPsx2VisualContext*)`; put one declaration in a header.
5. `func_00160A90`: its 37 callers already pass `true`; the parameter is `int mode` and goes to
   `func_00160A30` as is. Retype only if `func_00160A30` treats it as a flag.

## Avoid
- Setup re-splits when `config/symbol_addrs.txt` changes; don't edit sources during setup (sig22's baseline
  already contains the operator new change, so its "better" count misses it).
- A forward declaration of `func_0013A8E0` sits before the call stack bodies (defined later in the file).
