# alch252 chain hand-off (after alch267)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, absolute path).

alch267 (exact and unguarded, all in alchemy_1169E0): func_0015BF40, func_0013AE30 (new inline
`igTDataList<T>::find` in igDataList.h, reuse it for other int-list searches), func_00163F30 /
func_00163FA0 (counted igFile global setters), func_00164010 / func_00164130 / func_00167BD0 /
func_00167C40 / func_00167D20 (varargs wrappers), func_0016B050 (bool words). refs1's lines are in
matching-notes.md; MH2 and DW4 in CREDITS.md. Details: docs/matching-log.md "## alch267".

Open targets, in order
1. The cands2 list for alchemy_1169E0, 1DDC30, 1911B0, 1C9820, 18D5C0, smallest first. Next up
   at 28 words: func_00185A40, func_00186AD0, func_00186BF0, func_00187F00, func_0018ADF0,
   vfunc70__22igExternalIndexedEntryFv; then the 32-word set (func_00136800, func_00136FE0,
   func_00137060, func_0013A690, func_0013D960, func_0013F360, ...). Varargs wrappers are
   first-guess: `va_list args; va_start(args, format); return f(level, format, args);`.
2. func_00152060 = igMemoryFile::vfunc90 (seek): body exact (matching-log "## alch266"); waits
   for the rename in docs/proposed-names.md.
3. func_00205670 and func_0022B160 (docs/matching-log.md "## alch255"): not reached.
4. func_0016C120 (guarded, 29 words): one try as an igBufferNode member.

Skip: func_00165FC0, func_0013E110 (rows), vtable-writing ctors/dtors (__ct__7igGroupFv writes
three; func_00185920/40, func_0018AC00, func_0018AC40, func_0013F440), func_001B0420 (empty
`if`), igVec `__as__`, igObjectDirEntry vfunc58/vfunc64, igPsx2ThreadManager vfunc58 and
func_0021D1D0 (register rows, refs1 levers tried, see rows).

What worked: refs1's one-`if` chain and inline member `find`; igRef's operator= adds before it
releases, so a release-first setter is written with `igObjectRef::release`/`addRef`. Applying
an exact block straight in place of its INCLUDE_ASM and running `ninja -j1` (byte-identical
check) works as well as --keep plus unguard_loop for small bare functions
(`build/alch267/apply.py UNIT BLOCKS`, in tools-shared after the merge if copied).
Avoid: compound git commands (the harness refuses `cd && git add && git commit`): run git alone.
Rows: hard-functions.md vfunc58__19igPsx2ThreadManagerFP8igThread, func_0021D1D0, func_0016C120.
