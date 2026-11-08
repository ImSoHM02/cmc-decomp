# alch11 chain hand-off (alchemy_1169E0), last lane alch125

Done so far: see `docs/matching-log.md` "## alch125", "## alch123", "## alch120".

## State
Nothing guarded is waiting: alch125 ran `tools/unguard_loop.sh` (4 unguarded, byte-identical).

## Tools
`build/tools-shared/worker_tools/alch123/` in the main checkout (`asm.py NAME...`, `owners.py`, `callers.py`, `dis.py`, `targets.py`, `ins.py`); alch125's copies and blocks are in its worktree `build/alch125/` (`b/v1..v3`, `ed1.py`, `docs125.py`). The harness refuses long `&&` chains with sed/heredoc python: run steps as separate commands and write scripts with the Write tool.

## Open targets, in order
1. The vtable-0x460A00 class (igObject subclass, 40 name records at 0x14; `game-engine.md` alch125 line). Its lookups are written as free functions on the unit-local `igNamedPoolTable` struct. `func_00155B40` (slot 0x30: `memset(records, 0, 0x1680); vfuncAC(); igObject::vfunc30(reset);`) and `func_00155BA0` (slot 0x0C: `igObject::vfunc0C(); for (i = 39; i >= 0; i--) vfuncC8(i); memset(...)`) need it declared as a class with its slots (0x50..0xC0 are `func_0015xxxx` in the vtable). Then rename the struct to the class.
2. A fresh `owners.tsv` by size (`targets.py 200`, then `owners.py`).
3. `func_00164260` (254 callers): needs the class of `D_00470B10`.
4. Bit-slot helpers `func_00145180`..`func_00145300`; `func_00152790`, `func_00153D40` (`D_00470AB0`/`AB8`).

## What worked
- Slot renames: edit `config/symbol_addrs.txt`, the INCLUDE_ASM name, the base and derived headers, then `build/tools-shared/venv/Scripts/python.exe configure.py --split` after `--keep`.
- Free functions as `extern "C" T func_X(Struct* obj, ...)` with a unit-local struct for unnamed layouts.
- For loops searching a fixed array with `return` inside matched first try.

## Leave
- `igArenaMemoryPool::vfunc18C`: needs `D_00470B60`'s class (slot 0x2C returns `igResult` through a0, takes a2/a3 on). Reading: `if (_size) return D_0042B278; _systemAllocated = (unsigned long)n < _systemAllocated ? _systemAllocated - n : 0; return D_00470B60->vfunc2C(a2, n);`.
- `vfunc160` twins (row, alch125: three more attempts with the ruled inline, best 17).
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` copies, `vfunc28` bodies, primitive 0xDC/0xE0, `D_00470B60`'s class, `vfunc5C__11igPsx2Media`, `func_00145120`, `func_0017F750`, `func_00189B90`, `vfunc94__11igMediaFile` (rows).

## Avoid
- Never run gates or try.sh while another run is going. Never type `python -`.
- try.sh's source restore can fail with "Device or resource busy"; check `git status` after each run.
