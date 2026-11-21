# aread14 hand-off (Alchemy small units' comments, igRef destructor names)

- Target 1: uncom.py's 77 heads in 1C9820, 1027D0, 23DC20, 241750, 246400, 251940, 25BE10 and
  238790 were all false positives (comment above `#ifdef NON_MATCHING`, prototypes, call sites)
  except igGeometryAttr1_5::vfuncA0, now commented. `build/aread14/real.py UNIT` filters
  uncom.py's list to real misses (it looks above the `#ifdef` and inside the guarded block).
- Target 2: the nine Alchemy igRef<T> destructors (0x11BD20..0x11BF20, 0x11E950, 0x13D960,
  0x221600, 0x227E90) already carry their mangled names in config/symbol_addrs.txt; `func_` is
  only the INCLUDE_ASM file name (split.py names `<` symbols by address) and functions_seed.txt.
  No rows: rename.py refuses a `<` name as "not a valid identifier", and nothing is left to do.
  The three game_31DE60 copies stay `func_` per rename49 until UnkScene's constructor is C.
- Target 3: 12 rows (`# aread14` block in config/renames.tsv) for the PS2 layer's timer,
  alarm, VRAM placement and two GS setters; test-applied (split, build OK, `--check` clean),
  then reverted so the merge applies them.
- Open: 25BE10's remaining func_ heads (0x25EEF0, 0x261340 symbol table, 0x261B10/0x261B90
  semaphore pair, 0x25C070 VRAM setup) only with more evidence; 23DC20's 0x23DD00 (depth
  register copy) could take `ig_ps2_gs_update_depth_registers` after a look at its callers.
- Scripts in `build/aread14/`: real.py, ifd.py, ctx.py, funcs.py (func_ heads with comments).
