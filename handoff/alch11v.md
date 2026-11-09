# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch237 (from `8b6ec1d`). See matching-log "## alch237".
## Done this lane
- igMemoryPool 0x148 overrides exact: malloc (0x1837A0), arena (0x171470), alias (0x134620).
  - Lever: int counters read into locals after the title block; the first declared local gets
    the highest saved register, so order the declarations by the target's s-registers.
  - Value casts re-extend at the call: malloc/arena `int` locals passed as `(long)`, alias
    `long` locals passed as `(int)` (alias net count `long netAllocs = _nAllocs - _nFrees;`).
    Needs a ruling together with alch236's `(int)` slot casts.
  - Arena/alias reproduce MWCC losing varargs values (arena: 10 stack args all the net-high
    value; alias: the 0x17C value never reaches t1). Natural C reproduced it with no tricks.
## Open targets (in order)
- igEventTracker 0x74 (7 diffs; `i` s2 vs s0). Source order is exhausted (alch220/236/237 rows);
  next is the IR colouring dump (`python tools/mwdump.py`, `tools/mwdump_read.py`).
- igLocationTable 0x64, igMemoryDictionary 0x70/0x78 (rows; try the declaration-order lever).
- game72's `func_002AFEB0`: member-wise `igQuaternionf::operator=` in igTypes.h (not tried;
  full gates must show no exact function lost anywhere, rulings alch20-22).
## Avoid
- `python -`, compound shell commands with `;`/`for`/heredoc appends: the worktree guard
  refuses them. Write a script file (`build/alch237/gen148.py SRC OUT OLD NEW` makes variants).
- `long` is 64-bit: `unsigned long` slots print through `(int)` casts.
- `long` locals with `(int)(a - b)` give `dsubu`; the target's `subu` needs int arithmetic.
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE -v` (one block per function per file).
- `python build/alch237/show.py NAME [-f]` prints a function's asm on one line.
- Blocks: `build/alch237/m5.txt` (malloc), `a2.txt` (arena), `l4.txt` (alias), `e1-e3.txt` (0x74).
- CPU: owner asked for `ninja -j1`, one build at a time, gates once at the end.
## Rows to read
- `docs/hard-functions.md`: igEventTracker 0x74, igLocationTable 0x64, igMemoryDictionary 0x70/0x78.
