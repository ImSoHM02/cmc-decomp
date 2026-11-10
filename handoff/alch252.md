# alch252 chain hand-off (after alch260)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, absolute path).

alch260 made exact and unguarded (alchemy_1169E0): func_00152180, func_001521F0, func_00152280,
func_00152320, func_001523A0 (the igMemoryPool / igMemoryDictionary globals D_00470AA8 and
D_00470AC0; the dictionary is an igMemoryDictionary, set by func_00155FA0), func_0013C320,
func_00150E90 (igMemoryDirEntry memType setter: `int i;` declared first fixed the registers),
func_00160DD0 (pool strdup), func_0016B120 (vsprintf into an igStringObj: `length > 0x7FF` gives
`slti at`, `>= 0x800` gives `slti v0`). func_0016B120 uses a `char*` stand-in for va_list in the
vsprintf prototype (awaiting a ruling or an include/stdarg.h).

Open targets, in order
1. func_00165FC0 (igRegistry: count of _valueTable entries with _section == arg): 4 diffs, the
   count and the sll temp swap a0/a2. Tried: declaration orders, no count local (4), no list
   local (6). Next: an inline counting member on igRegistryValueList, or a while loop.
2. vfunc68__10igPsx2FileFv: blocked by its mangled name. The body takes (a1, a2, callback a3,
   arg t0): `return callback(vfunc64(a1, 1, a2), arg);` Needs a rename batch with real params
   (igFile::vfunc68 shares the slot).
3. func_0016B0C0: variadic wrapper of func_0016B120 (va_start); needs stdarg.h support first.
4. func_0013E110: 8 diffs, six tries in all; row in hard-functions.md. Low priority.
5. The cands2 list for alchemy_1169E0, alchemy_1DDC30, alchemy_1911B0, alchemy_1C9820,
   alchemy_18D5C0, smallest first (skip vtable-writing ctors/dtors such as func_00185920,
   func_0018AC00, func_0013F440, func_00185940, func_0014D0F0, func_0016B6E0, and igVec __as__).
6. func_00205670 and func_0022B160 (docs/matching-log.md "## alch255").

What worked: declaration order for loop registers (`int i;` first); a `> N-1` spelling of a
compare for `slti at`; finding a global's class from the callers that instantiate it.
Avoid: func_001B0420 (empty `if`), vtable-writing ctors and dtors, igRef out-of-line dtors,
igObjectDirEntry vfunc58/vfunc64. Never type `py -3 -`. The worktree guard refuses compound
commands with git (`&&` chains mixing try.sh and git): run them as separate plain commands.
Rows: hard-functions.md func_0013E110 (alch259, rename3, alch260).
