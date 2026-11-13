# alch1169lo chain hand-off (alchemy_1169E0; after alch438)
Scripts: `build/alch438/` (alch436's .py; ap1.py puts a //== block in place of its INCLUDE_ASM
line; addlog436.py appends a text file to the matching log; retype.py and sw.py are one-off
edit scripts). One try ~40-60 s; run tries and builds under `nice -n 19`, `ninja -j2`. Write log
text to a file and append it with a script.

Done in alch438 (matching-log "## alch438")
- igArkCore 0x394/0x398 are `igStringRef` now: the teardown's cast is gone (`= NULL` picks
  `operator=(const char*)`), the getters return `const char*`.
- `igProgramFile::vfunc58` (360 bytes), `func_00188D50` (368, IOP reset) and `func_0015F2C0`
  (476, igObject's two static fields) exact, first or second try.
- `func_00188D50` uses the Sony sample idiom `while (!SifIopReboot(image));` (empty loop body):
  awaiting a ruling. A `switch` over the device mode sorts its compares; the `if` chain
  `mode == 1 || mode == 0` matches.
- A full build once showed 18 bytes off in `game_37E970.c.o` that ninja had rebuilt; deleting
  the object and rebuilding gave OK (non-repeatable compile).

Open targets, in order
1. `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 80 300`, largest first:
   func_00158190 (276), func_00170FC0 (196), func_001575E0 (140); then the 80-96 group.
   Field setups like func_0015F2C0: `func_001321B0` and `func_0015C3A0` are templates
   (`func_0015C570(field, name)` takes an `igStringRef` by value).
2. igMediaFile `vfunc54` row's next step (natural pointer source for the path).
3. alch431's list: igEventTracker `vfunc64` WARN, igArenaMemoryPool `vfuncE4` sentinel,
   igMallocMemoryPool `vfuncE4` swap, igArenaMemoryPool `vfunc184`.
Skip: `__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130,
igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810; every function with a
hard-functions row.
Avoid: awk, `$(...)` in commands, `for` loops; use scripts.
