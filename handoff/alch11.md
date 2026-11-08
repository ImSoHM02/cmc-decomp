# alch11 chain hand-off (alchemy_1169E0), last lane alch120

Done so far: see `docs/matching-log.md` "## alch120", "## alch119", "## alch116".

## State
Nothing guarded is waiting: alch120 ran `tools/unguard_loop.sh` (12 unguarded, byte-identical).

## Tools
`build/tools-shared/worker_tools/alch119/` (`asm.py NAME...`, `owners.py`, `callers.py`, `dis.py`) and `worker_tools/alch113/targets.py`. Copy single scripts to `build/LANE/` and `sed -i 's#build/alch11[39]#build/LANE#'` them; `targets.py 200 > build/LANE/targets.txt`, then `owners.py` writes `owners.tsv`. alch120's blocks: its worktree `build/alch120/b/` (v1..v8, k1).

## Open targets, in order
1. Small functions whose slot is still `Fv` but take parameters (need a `config/symbol_addrs.txt` rename, the INCLUDE_ASM line and `configure.py --split`; do them as one batch): `igPsx2File::vfunc80`/`igMediaFile::vfunc80` (ungetc(c): -1 when binary or at position 0, else steps back and returns c if the byte matches, -1 if not), `igArenaMemoryPool::vfunc160(igMemoryPool*)` (index compare against 64), `vfunc18C`, `igObjectDirEntry::vfunc80`/`vfunc90`, `igSymbolTable::vfunc58`/`vfunc70` (hash index: `((p - _lowAddress) / _hashIncrement) % _hashCapacity`, 0 when either is 0).
2. The class with 40 records of 0x90 bytes at 0x14 (`func_001542E0`, `00154320`, `00154590`, `00155B40`, `00155BA0`; see `game-engine.md` alch120 line): class not named yet; find it from its vtable in `alchemy_1169E0_vtables` before writing.
3. `func_0017F750` (ELF symbol swap, row): only the a1/a2-across-calls puzzle left.
4. `func_00164260` (254 callers): needs the class of `D_00470B10`.
5. `func_00189B90` (row), `vfunc94__11igMediaFileFv` (row).
6. The 0x4C/0x50 bit-slot helpers `func_00145180`/`451D0`/`45200`/`45220`/`45270`/`45290`/`452E0`/`45300`: owner unknown.
7. `func_00152790`, `func_00153D40`: index into `D_00470AB0`/`D_00470AB8` (type unknown).

## What worked
- Free functions as `extern "C" T func_X(Class* obj, ...)`; extern declarations of later-defined helpers go at the top of the block.
- Return-type-only changes need no rename (vfunc17C/180 to `igResult`, igFile `vfunc7C` to `int`).
- Zeroed allocation (`vfuncCC`/`D0`): write `count * size` twice, no `total` local.

## Leave
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` add/release copies (igObjectDirEntry 0x58/0x5C/0x64/0x68, igMemoryPool 0x150), `vfunc28` bodies, primitive 0xDC (`vfuncDC__12igMemoryPool`, and 0xE0 is its aligned twin), `D_00470B60`'s class (arena 0x190), `vfunc5C__11igPsx2Media`, `func_00145120` (delete helper).

## Avoid
- Never run gates or try.sh while another run is going. Never type `python -`.
- try.sh's source restore can fail with "Device or resource busy"; check `git status` after each run and `git checkout` the unit if blocks stayed in.
