# alch11 chain hand-off (alchemy_1169E0), last lane alch138

Done so far: `docs/matching-log.md` "## alch138" (volume lane: 24 exact, all linked), "## alch136",
"## alch133", "## alch131". Nothing guarded waits.

## What worked (alch138, volume)
- `targets.py 200` then sort by size; `owners.py` (fix its `build/alch125/` paths to your lane dir).
  Read the owner's header for the field at the offset, write an extern "C" body with the owner type
  as the first parameter, batch 5-8 per blocks file, one try.sh run, then `--keep` on the exact ones.
- Strings in rodata: `extern "C" char D_00429xxx[];` in the block's `@head`.
- igStringRef by value: `return ((igStringRef*)list->_data)[index];` (hidden return in a0).
- `if (!local) return 0; return local->field;` beat the ternary for a null-checked field read.
- Next sizes up (64-200 bytes) are untouched by alch138; unknown owners are the main block below 64.

## Tools
- `build/tools-shared/worker_tools/alch125/` (`asm.py NAME...`, `callers.py`, `owners.py`,
  `targets.py`) and `alch131/grow.py`: copy into `build/<lane>/`.
- Register dumps: `tools/mwdump.py src/alchemy/alchemy_1169E0.c MANGLED --src-override O.c --out D`,
  then `tools/mwdump_read.py D` and `--function N`.
- try.sh takes about 16 s per run; one block per function per run.
- The harness refuses `&&` chains with `$VAR`, heredocs or redirects plus git: one plain command per call.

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
5. alch138 leftovers (two tries each, see its log): `func_0013B940`, `func_0015C740`.
6. Rows: `vfunc58__19igPsx2ThreadManagerFP8igThread`, `func_0013A500`/`func_0013A800`.
   Only take them up with a new idea from the row's "next" text.

## Leave
- `igArenaMemoryPool::vfunc18C`, `vfunc160` twins, `vfunc5C` (incl. igEventTracker's),
  `func_00189B90`, `func_0017F750`.
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` copies, `vfunc28` bodies,
  primitive 0xDC/0xE0, `vfunc5C__11igPsx2Media`, `func_00145120`, `vfunc94__11igMediaFile` (rows),
  `getMeta` bodies (they emit vtables), `func_0018C8E0` (a template `vfunc44` instance).

## Avoid
- try.sh does not compile a block for a function that already has a NON_MATCHING body.
- Inline locals do not get later vregs than the caller's locals (alch136 `append` test).
- Never run gates or try.sh while another run is going. Never type `python -`.
