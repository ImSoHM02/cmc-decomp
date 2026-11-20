# flake1: objects that differ in the merge build and match when rebuilt alone

- Cause: mwccps2 2.3 itself. From unchanged input it writes a second object in some runs:
  game_2D2310 about 1 in 20 (script_op_415750_15, `mtc1` into `$f12`/`$f13`), game_378090 1 in 50,
  game_2B7750 and game_2D9980 about 1 in 30. Same rate with the raw compiler, under a debugger's
  heap and with two compiles at once: per process, not the parallel build, not cc.py's temp files.
  game_33D360 and game_2C3500 gave one object in 150 runs each on today's sources.
- Fix: `tools/cc.py` `stable_compile` now runs every 2.3 compile (and stable_units.txt units) until
  one object leads by 3 (`STABLE_LEAD`). 25 rebuilds of seven units in one `ninja -j2`: 0 differing
  (12 odd compiles outvoted), against 2 of 25 with `CC_STABLE=off`.
- Cost: at least 3 compiles per 2.3 compile instead of 1 (2 for listed units).
- Scripts: `build/flake1/repeat.py` (N compiles of a unit, counts distinct objects; `--raw`,
  `--par K`, `--dbg`), `build/flake1/rebuild4.py` (rebuild units in one ninja run, compare to
  references), `build/flake1/dbgrun.py` (run a command as a debuggee).
- Open: the cause inside mwccps2 (it imports GetTickCount and the clock functions; no ASLR flag).
- The "Warning" blocks in full builds (alchemy_1169E0 "return value expected", game units
  "not initialized before being used") are source warnings from mwccgap's two compiles (the
  `build/cctmp/...` file is its copy of the source), not a temp-file problem.
