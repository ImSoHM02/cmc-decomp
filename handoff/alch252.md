# alch252 chain hand-off (after alch259)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, absolute path).

alch259 made nothing exact. It declared the driver database entry classes unit-local in
alchemy_1169E0.c just above func_0013E110 (no code): `igDriverDatabaseEntry` (`_type` 0x0,
vtable 0x4), `igDriverDatabaseSettings` (0x10, ctor func_0013F550) and
`igDriverDatabaseSection(int)` (0x1C, ctor func_0013F700). Names in docs/proposed-names.md.

Open targets, in order
1. Rename batch first: func_0013F550 -> `__ct__24igDriverDatabaseSettingsFv`, func_0013F700 ->
   `__ct__23igDriverDatabaseSectionFi`. Without it, func_0013E110's body draws an equiv_check WARN
   (call targets differ) and a behav_check HIT, so the body was taken out again.
2. func_0013E110: the hard-functions row has the 10-diff body (name local; loop with
   `const char* key = D_00429A60[i];` read before the token string; `delete` with no null test;
   `igObjectRef::release(token)`). Left: the first strcmp's `lui a1` hoisted into the `bnez` slot,
   and a v0/v1 swap in the loop. Next: the key of the first strcmp as a local before the NULL
   test, or the table typed `const char* const[]`.
3. func_001523A0 (20 instr): `if (D_00470AC0) return D_00470AC0->vfunc78(arg); return D_0042B278;`
   with a 4-byte struct return (igResult?). `D_00470AC0` is a refcounted igObject set by
   func_001521F0 (calls slot 0x60 on the old one, then releases it). Find its class with
   metamap.py from the vtable slot 0x60/0x78 owners.
4. vfunc68__10igPsx2FileFv, func_0013C320, then the cands2 list for alchemy_1169E0,
   alchemy_1DDC30, alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, smallest first.
5. func_00205670 and func_0022B160 (docs/matching-log.md "## alch255").

What worked earlier: `bool result = false;` set true in the success branch; 4 KB buffers;
prototypes in a try.sh `//== @head` block. unguard_loop needs a report.json that already shows
the functions exact: run the gates first.
Avoid: func_001B0420 (empty `if`), vtable-writing ctors and dtors, igRef out-of-line dtors,
igObjectDirEntry vfunc58/vfunc64. Never type `py -3 -`. Shell commands that write files with
sed `r`, or multi-command lines with `&&` plus heredocs, can be refused by the worktree guard:
use the Write/Edit tools.
Rows: hard-functions.md func_0013E110 (alch259). Log: docs/matching-log.md "## alch259".
