# Hand-off: sig21 chain (signatures and prototypes)

Merge sig21's last commit. Read `docs/matching-log.md` "## sig21" and the last line of `docs/contributing.md`
"Rulings" (its "To do" list).

## Done
- `igMetaFieldFactory` is `igMetaField* (*)(igMemoryPool* pool)` (igMetaObject.h). The 15 factory functions
  (`func_0011EDB0`, `func_001252B0`, `func_0012FF10`, `func_00117A90`, `func_00128E30`, `func_00121250`,
  `func_00127010`, `func_0011AAF0`, `func_0011D500`, `func_001173B0`, `func_00116CD0`, `func_0012F230`,
  `func_0011B460`, `func_00118480`, `func_001272E0`) now return `igMetaField*` and take the pool in every unit (seven Alchemy units
  plus game_340C20). Bodies in 1169E0 downcast their callees' `igObject*`. `func_0015DB70` is back in C.
  Script: `build/sig21/factproto.py <files>` (regex pass; idempotent).

## Open, in order
1. Rename 0x15F4F0 to `__nw__8igObjectFUii` in `config/symbol_addrs.txt` (line with `FUiP12igMemoryPool`), and
   in `igObject.h` change `operator new(size_t size, igMemoryPool* pool)` to `operator new(size_t size, int extra)`.
   NULL is `0` here (common.h), so the 368 `new (NULL) X` sites in 7 files pick the int overload with no source
   change (check one site's relocation after the build). `func_00159510` then calls `operator new(size, 0)`.
   Body: `return (char*)D_00470AA0->vfuncC4(size + extra) + extra;` (see the 3-arg overload just above it).
   Whether `new (NULL)` should become `new (0)` at the 368 sites needs the orchestrator's ruling.
2. igCallStackTable slots 0x60/0x68 take the same argument, then `vfunc64__16igCallStackTableFv`.
3. `vfunc54__12igMemoryPoolFv` (hook `D_00470A90(this, a1, a2)` else `a2 == 4`): find a caller for a1's type.
4. `vfunc190__17igArenaMemoryPoolFv`; `func_001BD3B0` one prototype; `func_00160A90` callers `true`.

## Avoid
- The full gates take about 8 minutes here (configure --split 1.5 min, the build 7); plan one cycle per change.
- The named `X::instantiateFromPool` entries keep their `(igMetaFieldFactory)` casts (they return `X*`).
