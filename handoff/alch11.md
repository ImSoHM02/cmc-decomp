# alch11 chain hand-off (alchemy_1169E0), last lane alch123

Done so far: see `docs/matching-log.md` "## alch123", "## alch120", "## alch119".

## State
Nothing guarded is waiting: alch123 ran `tools/unguard_loop.sh` (5 unguarded, byte-identical).

## Tools
`build/tools-shared/worker_tools/alch120/` (`asm.py NAME...`, `owners.py`, `callers.py`, `dis.py`, `targets.py`). Copy single scripts to `build/LANE/` and `sed -i 's#build/alch1[0-9][0-9]#build/LANE#g'` them. alch123's blocks: its worktree `build/alch123/b/` (v1..v6, k1, k2). Doc inserts: write the text to a file and use a small Python script (the harness refuses `sed 'Nr file'`).

## Open targets, in order
1. Slot renames still left from the old batch: `igArenaMemoryPool::vfunc18C` (`igResult` through `a0`, `this` in `a1`, an int in `a3`; clears or lowers the 64-bit field at 0x30 unless 0x50 is set, then returns `D_00470B60->vfunc2C(...)` with a2/a3 passed on) and `igObjectDirEntry::vfunc90(X* obj)` (`n = obj->vfunc64(); r = func_0015FBB0(_ref, n, obj, obj->_BC, obj->_A4 byte); obj->vfunc60(n + r)`; class of obj unknown, find it from the callers). Both need a `symbol_addrs.txt` rename, the INCLUDE_ASM line, the base-class slot and `configure.py --split`.
2. The class with 40 records of 0x90 bytes at 0x14 (`func_001542E0`, `00154320`, `00154590`, `00155B40`, `00155BA0`; `game-engine.md` alch120 line): find it from its vtable in `alchemy_1169E0_vtables` first.
3. A fresh `owners.tsv` by size (`targets.py 200`, then `owners.py`).
4. `func_00164260` (254 callers): needs the class of `D_00470B10`.
5. Bit-slot helpers `func_00145180`..`func_00145300` (owner unknown); `func_00152790`, `func_00153D40` (`D_00470AB0`/`AB8`).

## What worked
- Free functions as `extern "C" T func_X(Class* obj, ...)`; extern declarations of helpers go at the top of the block.
- A slot rename cascades to every class that declares the slot (base included); empty or constant C bodies just take the parameter and keep their code.
- Arm order: MWCC keeps the source order of `if`/`else` arms (vfunc58 needed the in-capacity arm first).
- Reading a field into a local before its test fixes register swaps (igSymbolTable vfunc70).

## Leave
- `vfunc160` of igArenaMemoryPool/igMallocMemoryPool (hard-functions row, alch123: three attempts used).
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` add/release copies, `vfunc28` bodies, primitive 0xDC/0xE0, `D_00470B60`'s class, `vfunc5C__11igPsx2Media`, `func_00145120`, `func_0017F750`, `func_00189B90`, `vfunc94__11igMediaFile` (rows).

## Avoid
- Never run gates or try.sh while another run is going. Never type `python -`.
- try.sh's source restore can fail with "Device or resource busy"; check `git status` after each run.
