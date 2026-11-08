# alch11 chain hand-off (alchemy_1169E0), last lane alch136

Done so far: `docs/matching-log.md` "## alch136" (no new exact; `func_0013DD80` declaration in
`alchemy_1911B0.c` fixed), "## alch133", "## alch131". Nothing guarded waits.

## Tools
- `build/tools-shared/worker_tools/alch131/grow.py` and `alch133/` (`asm.py NAME...`,
  `callers.py`, `owners.py`, `targets.py`): copy into `build/<lane>/`.
- Register dumps: `tools/mwdump.py src/alchemy/alchemy_1169E0.c MANGLED --src-override O.c --out D`,
  then `tools/mwdump_read.py D` (prints the function list) and `--function N` for the colouring.
  To make O.c, replace the INCLUDE_ASM line with the body (alch136 wrote a small `put.py`).
- try.sh takes about 16 s per run; one block per function per run.
- The harness refuses `&&` chains with `$VAR` commands or redirects into `bash`: one plain command per call.

## Open targets, in order
1. `vfuncC0__14igEventTrackerFv`: first rename slots 0x6C (`igResult vfunc6C(int offset, int* value)`),
   0xBC (`vfuncBC(int value, int offset)`) and 0xC0 (`vfuncC0(int size)`) in config, then
   `configure.py --split`. Body: `func_0013FDF0(this, size)`, `_hashIndex` setCapacity then
   setCount(size, 4), fill with `D_003F0280`, walk `_eventRecords` (2-byte headers, byte 1 =
   payload size; offset = p - start; p += 2 then += size) calling 0x6C, then 0xBC on `D_0042B270`.
2. `vfunc78__15igLocationTableFv` (76), `vfunc78__13igSymbolTableFv`, `func_0013ED10`,
   `vfunc74__16igCallStackTableFi` (124).
3. `func_0016C390`: needs the string-pool inline first (see "## alch133").
4. Remaining `func_0013A480` callers (grow.py, 21).
5. Rows: `vfunc58__19igPsx2ThreadManagerFP8igThread` (guarded, 10 diffs: locals declared at the
   top without initialisers; only id/index swapped), `func_0013A500`/`func_0013A800` (three forms tried in total).
   Only take them up with a new idea from the row's "next" text.

## Leave
- `igArenaMemoryPool::vfunc18C`, `vfunc160` twins, `vfunc5C` (incl. igEventTracker's),
  `func_00189B90`, `func_0017F750`.
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` copies, `vfunc28` bodies,
  primitive 0xDC/0xE0, `vfunc5C__11igPsx2Media`, `func_00145120`, `vfunc94__11igMediaFile` (rows).

## Avoid
- try.sh does not compile a block for a function that already has a NON_MATCHING body.
- Inline locals do not get later vregs than the caller's locals (alch136 `append` test).
- Never run gates or try.sh while another run is going. Never type `python -`.
