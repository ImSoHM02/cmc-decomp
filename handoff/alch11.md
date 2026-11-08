# alch11 chain hand-off (alchemy_1169E0), last lane alch119

Done so far: see `docs/matching-log.md` "## alch119", "## alch116", "## alch113".

## State
See "## alch119" for whether the unguard loop ran; anything still under NON_MATCHING from alch119 is exact and only waits for `tools/unguard_loop.sh`.

## Tools
`build/tools-shared/worker_tools/alch113/` (`asm.py NAME...`, `targets.py`, `owners.py`, `dis.py`, `callers.py`). Copy single scripts to `build/LANE/` and `sed -i 's#build/alch113#build/LANE#'` them; owners.py reads `build/LANE/targets.txt` (from `targets.py 200`). alch119's blocks are in its worktree `build/alch119/b/` (v1..v4, k2).

## Open targets, in order
1. Owner groups from `owners.tsv`, smallest first. Not yet looked at in depth: igMemoryPool `func_001542E0`/`func_00154320` (index into a 40-entry array of 0x90-byte records at +0x18, fallback `&D_00427ED0`; owner of `a0` unknown), igArenaMemoryPool `func_0017BA70` (calls `func_00177EE0(this)` then `func_00173680(this, a1)`), igMallocMemoryPool `func_00152790`, igPsx2File `vfunc78`/`vfunc80`, igMediaFile `vfunc80`.
2. `func_0017F750` (ELF symbol swap, row): body settled, only the a1/a2-across-calls puzzle left.
3. `func_00164260` (254 callers): `D_00470B10->vfunc78()` if set, then `fflush(stdout)` (`_impure_ptr->_stdout`); needs the class of `D_00470B10`.
4. `func_00189B90` (path conversion, row), `vfunc94__11igMediaFileFv` (row).
5. The 0x4C/0x50 bit-slot helpers `func_00145180`/`451D0`/`45220`/`45290`/`45300` (and the older `45200`/`45270`/`452E0`): a struct with 16 two-bit states at 0x4C and 16 words at 0x50; owner unknown (called from igEventTracker 0x60/0x64/0x90 with a local).

## What worked
- Free functions as `extern "C" T func_X(Class* obj, ...)` with typed fields; plain C first try for setters and lock/unlock helpers.
- `if (a == NULL && b == NULL) return false; return true;` puts the false block first (the `||` and two-`if` forms do not).
- A 16-bit byte swap through a plain `unsigned short` local (not a union) lands at sp+14 as in the target.

## Leave
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` destructor copies (igObjectDirEntry 0x58/0x5C/0x64/0x68, igMemoryPool 0x150 are such add/release copies), `vfunc28` bodies, primitive 0xDC, `D_00470B60`'s class, `vfunc5C__11igPsx2Media`.

## Avoid
- Never run gates or try.sh while another gates/try run is going. Never type `python -`.
- Changing a virtual's parameter types renames its overrides: fix `symbol_addrs.txt` and the INCLUDE_ASM line, run `configure.py --split` before building.
