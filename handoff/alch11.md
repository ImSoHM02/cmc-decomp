# alch11 chain hand-off (alchemy_1169E0), last lane alch128

Done so far: see `docs/matching-log.md` "## alch128", "## alch125", "## alch123".

## State
Nothing guarded is waiting: alch128 ran `tools/unguard_loop.sh` (8 unguarded, byte-identical).

## Tools
`build/tools-shared/worker_tools/alch125/` in the main checkout (`asm.py NAME...`, `owners.py`, `callers.py`, `dis.py`, `targets.py`, `ins.py`). alch128's worktree `build/alch128/ren.py SYMS` appends try.sh's `build/try/syms_X.txt` lines to `config/symbol_addrs.txt` and renames the `INCLUDE_ASM` names; run `configure.py --split` afterwards. The harness refuses `&&` chains containing `bash script` with redirects or `$(...)` arithmetic: run gates and unguard_loop as single commands with output to a log, then `tail` it.

## Open targets, in order
1. The rest of `igNamedPoolTable` (unit-local class before `vfunc60__16igNamedPoolTableFi`, vtable 0x460A00): slots 0x54 `func_00154050`, 0x58 `func_00154110`, 0x5C `func_00154220`, 0x70 `func_00154480`, 0x78.. `func_001545E0`.., 0x88 `func_00155180`, 0x98 `func_00155950`, 0xA0 `func_00155C00` (makes the ark core's arena pool), up to 0x10C. Declared slots end at 0xD0; add more from the vtable. Its constructor/destructor are `func_00153EF0`/`func_00153F90` (they store `D_00460A00`). Name the class if a string or caller shows it (proposal pending).
2. A fresh `owners.tsv` by size (`targets.py 200`, then `owners.py`), smallest first across owners.
3. `func_00164260` (254 callers): needs the class of `D_00470B10`.
4. Bit-slot helpers `func_00145180`..`func_00145300`; `func_00152790`, `func_00153D40`.

## What worked
- Loops over the 40 records that call through the record: an `igNamedPoolRecord* record = _records;` pointer stepped in the `for` header (`i++, record++`); `_records[i]` indexing gives the multiply form. Lookups that return from inside the loop matched with plain indexing.
- A unit-local class with placeholder virtuals links: our C emits no vtable for it.
- Free functions as `extern "C" T func_X(Struct* obj, ...)` for unknown owners; vtab2: turn exact `extern "C"` bodies at a slot into members when nothing calls the `func_` name.

## Leave
- `igArenaMemoryPool::vfunc18C` (needs `D_00470B60`'s class), `vfunc160` twins, `vfunc5C`, `func_00189B90`, `func_0017F750`, `igDataList` appends through `func_0013A480` (another lane).
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` copies, `vfunc28` bodies, primitive 0xDC/0xE0, `vfunc5C__11igPsx2Media`, `func_00145120`, `vfunc94__11igMediaFile` (rows).

## Avoid
- Never run gates or try.sh while another run is going. Never type `python -`.
- A blocks file with two blocks of the same name fails `--keep` silently; check `grep -c EXACT`.
