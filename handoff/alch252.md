# alch252 chain hand-off (after alch269)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, and apply.py from alch267;
fix apply.py's hard-coded worktree path `R` first).

alch269 (exact, in place, all in alchemy_1169E0): func_00185A40, func_00186AD0, func_00186BF0,
func_00187F00, func_0018ADF0, func_00136800, func_00136FE0, func_00137060, func_0013F360.
igArkCore 0x2C is now `__internalObjectList* _unknown2C` (a function list). Details:
docs/matching-log.md "## alch269".

Open targets, in order
1. The cands2 list for alchemy_1169E0, 1DDC30, 1911B0, 1C9820, 18D5C0, smallest first: the
   rest of the 32-word set (func_00145340, func_0014CEC0, func_00155F20, func_00159400,
   func_0015A9F0, func_0015BE60, then the 1027D0-free entries further down).
2. func_0013A690 (row in hard-functions.md; block build/alch269/b3.txt, 27 of 31 words).
3. vfunc70__22igExternalIndexedEntryFv: body in docs/proposed-names.md, waits for the rename
   to take `igIGBFile*` (the mangled name changes).
4. func_00152060 = igMemoryFile seek (rename5's), func_00205670 and func_0022B160
   (matching-log "## alch255": classes still unknown), func_0016C120 (row).

Skip: func_0013D960 (igRef destructor copy, no owner), func_00165FC0, func_0013E110 (rows),
vtable-writing ctors/dtors (func_00185920/40, func_0018AC00/40, func_0013F440, __ct__7igGroupFv),
func_001B0420 (empty `if`), igVec `__as__`, igObjectDirEntry vfunc58/vfunc64,
igPsx2ThreadManager vfunc58 and func_0021D1D0 (rows).

What worked: first guesses from the asm shape matched 9 of 10; a class returned by value
(`extern "C" igStringRef f(...)`) gives the hidden return pointer plus the inline release tail.
A file-scope callee defined later in the unit needs its `extern "C"` line in the block.
Avoid: compound shell commands (the harness refuses `cd && ... > file` mixes and powershell);
a header change makes the next `ninja -j1` rebuild every objdiff object (about 5 minutes).
Rows: hard-functions.md func_0013A690, func_0016C120.
