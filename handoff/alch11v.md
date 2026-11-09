# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch236 (from `7cb4c62`). See matching-log "## alch236".
## Done this lane
- igMemoryPool 0x68 `bool ()`, 0x148 `void (const char* title)`, 0x150 `void (igEventTracker*)`
  typed in igMemoryPool.h and the alias/arena/malloc/stack headers; mangled renames applied
  (`FPCc`, `FP14igEventTracker`; `build/alch236/ren1.py`).
- Exact and unguarded: 0x150 in all five classes, 0x148 base, 0x68 base.
  - 0x148: `(int)vfuncB4()` etc. as format arguments (truncation of the 64-bit slot values,
    `dsll32`/`dsra32`). Needs a ruling (a value cast, not same-type).
  - 0x68: one `int i;` at the top shared by both loops, `igMemoryPool* pool` loop-local.
    `igMemoryPoolArray { igMemoryPool** _data; int _count; }` declared in the unit for
    D_00470AB8/D_00470AB0 (data at 0, count at 4).
## Open targets (in order)
- 0x148 overrides (alias 0x134620, arena 0x171470, malloc 0x1837A0), still INCLUDE_ASM:
  same title prefix, then many slot values (0x170-0x17C, 0x198/0x19C, func_001713F0 buffers),
  all passed as `int` (dsll32/dsra32) on a long printf; malloc is the shortest.
- Register work: igEventTracker 0x74 (7 diffs; try `int i;` without initialiser at the top,
  the 0x68 lever), igLocationTable 0x64, igMemoryDictionary 0x70/0x78 (rows).
- game72's `func_002AFEB0`: member-wise `igQuaternionf::operator=` in igTypes.h (not tried;
  full gates must show no exact function lost).
## Avoid
- `python -` and compound `( ...; echo )` bash wrappers: the guard refuses the latter; write a
  script file and run one plain command.
- An `unsigned short` constructor parameter: MWCC re-extends it in the callee.
- `long` is 64-bit: slots returning `unsigned long` print through `(int)` casts.
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE -v` (one block per function per file).
- `python build/alch236/show.py NAME` prints a function's asm on one line.
- `build/alch236/gen68.py` (variant generator pattern), `e1.txt`/`e2.txt` (0x74 tries).
- CPU: owner asked for `ninja -j1`, one build at a time, gates once at the end.
## Rows to read
- `docs/hard-functions.md`: igEventTracker 0x74, igLocationTable 0x64, igMemoryDictionary 0x70/0x78.
