# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch449)
Scripts: `build/alch449/` (ap1.py, apg.py, cands_range.py, row445.py from alch445; log449.py,
names449.py). ap1.py copies everything after its `//== NAME` marker to the end of the file:
split a multi-block try file into one-block files (head/sed -n/tail) before applying.
try.sh takes several `//==` blocks in one file: batch two or three functions per try (about
3 minutes under `nice -n 19`; add `-v` to see the diff lines, grep `!!`).
The lower half (below 0x150000) is the alch1169lower chain's.

Done in alch449 (matching-log "## alch449"), all exact and bare, full build OK
- `func_00189270` (RPC with send/receive buffers, 376 bytes), igMallocMemoryPool `vfunc144`
  (348), igPsx2File `vfunc90` (seek, 332), igArenaMemoryPool `vfunc15C` (348) and `vfunc160`
  (108). 15C/160 use a static inline `UnkArenaCanShare` (int 0/1 return): ruling pending; if it
  is refused, put both back to INCLUDE_ASM or guard them.

Open targets, in order
1. Not yet tried: `func_00180CF0`, `func_00185FE0`, `func_00186280` (96-instruction group).
   igMallocMemoryPool `vfunc15C`/`vfunc160` (0x183B..) are likely the twins of the arena ones:
   start from igArenaMemoryPool's bodies (malloc header layout differs, check the asm).
2. `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 40 80`, largest first.
3. `func_00158190` (row, 3 lines) and igMediaFile `vfunc54`'s row; igPsx2Thread vfuncA8/AC (row).
Skip: `__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130,
igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810, func_00156F10, func_00170FC0; every
function with a hard-functions row unless named above.
What works: a matched twin's shape; C89 declarations in register order; `A == B` in a ternary
can still compile `xor B,A` when A is a call: a named local for the call result flipped it
(vfunc90). A `||`/`&&` test turned into a 0/1 word before the branch (li 1) came from an
inline helper with `if (...) return 0; return 1;` returning int (bool return gives daddiu).
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files. Long tries and
builds get moved to the background by the harness: wait for the notification.
