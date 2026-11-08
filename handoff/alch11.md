# alch11 chain hand-off (alchemy_1169E0), last lane alch143

Done so far: `docs/matching-log.md` "## alch143" (2 exact, linked), "## alch138" (24), "## alch136",
"## alch133", "## alch131". Nothing guarded waits.

## What worked
- `targets.py 200` sorted by size, `owners.py` (paths set to your lane dir), then
  `build/alch143/fp.py 64 100` for a one-line opcode fingerprint per row: pick plain field logic.
- Member bodies in `func_ADDR` blocks: try.sh writes the symbol line to `build/try/syms_*.txt`;
  add it to `config/symbol_addrs.txt`, rename the INCLUDE_ASM line, `python configure.py --split`.
- Field locals: igMemoryFile getc matched once `_iSeekPosition` was read into a local first.

## Open targets, in order
1. `vfuncC0__14igEventTrackerFv`: first rename slots 0x6C (`igResult vfunc6C(int offset, int* value)`),
   0xBC (`vfuncBC(int value, int offset)`) and 0xC0 (`vfuncC0(int size)`) in config, then
   `configure.py --split`. Body: `func_0013FDF0(this, size)`, `_hashIndex` setCapacity then
   setCount(size, 4), fill with `D_003F0280`, walk `_eventRecords` calling 0x6C, then 0xBC.
2. `vfunc78__15igLocationTableFv` (76), `vfunc78__13igSymbolTableFv`, `func_0013ED10`,
   `vfunc74__16igCallStackTableFi` (124).
3. igStackMemoryPool `init`: slot looks like `init(void*, unsigned long, bool)` (plain sd/sb);
   needs a rename of every igMemoryPool `init` override. Then body as in "## alch143".
4. igMetaField slots BC/C0/C4/D0: signatures from the bodies (BC: aligned `_size` when persistent
   and not run-time; C0/C4/D0 take the field's data pointer), about 15 headers to change.
5. `func_0016C390`: needs the string-pool inline first (see "## alch133").
6. Remaining `func_0013A480` callers (grow.py, 21).
7. Leftovers (two tries each, see logs): `func_0013B940`, `func_0015C740`, `func_0013AE30`,
   `vfunc5C__16igCallStackTableFi`.
8. Rows: `vfunc58__19igPsx2ThreadManagerFP8igThread`, `func_0013A500`/`func_0013A800`.

## Leave
- `igArenaMemoryPool::vfunc18C`, `vfunc160` twins, `vfunc5C` (incl. igEventTracker's),
  `func_00189B90`, `func_0017F750`, varargs `func_00151F70`/`FA0` (need `FPCce` renames).
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` copies, `vfunc28` bodies,
  primitive 0xDC/0xE0, `vfunc5C__11igPsx2Media`, `func_00145120`, `vfunc94__11igMediaFile` (rows),
  `getMeta` bodies, `func_0018C8E0`. Unknown owners: `func_00145220`/`290`/`300`, `func_0015AA70`,
  `func_00165FC0` and alch138's list.

## Avoid
- try.sh does not compile a block for a function that already has a NON_MATCHING body.
- The harness refuses heredocs and `&&` chains with redirects plus git: one plain command per call.
- Never run gates or try.sh while another run is going. Never type `python -`.
