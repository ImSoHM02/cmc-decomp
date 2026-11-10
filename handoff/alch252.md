# alch252 chain hand-off (after rename3)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, absolute path).

rename3 applied the batch: `__ct__24igDriverDatabaseSettingsFv` (0x13F550),
`__ct__23igDriverDatabaseSectionFi` (0x13F700), deleting destructors `__dt__21igDriverDatabaseEntryFv`
(0x13DC10), `__dt__24igDriverDatabaseSettingsFv` (0x13F5B0), `__dt__23igDriverDatabaseSectionFv`
(0x13F770), and `_ctype_` (0x43F978; `include/ctype.h`). Byte-identical. The invented
igDriverDatabase method names (skipWhitespace, readToken, ...) stay proposals.

Open targets, in order
1. func_0013E110: alch259's body (row's alch259 cell) now scores 8 diffs with `try.sh`, call names
   agree. Left: (1) the first strcmp's `lui a1,D_00429B00` lands in the `bnez a0` slot (target loads
   it after the join); (2) the loop's `addu` writes the index register and the token goes to v0
   (target: address in v0, token in v1). Next: table extern as `const char* const D_00429A60[13]`;
   the token pointer read once into a local before the `if`/`else`. Avoid: a settings-name local
   before the NULL test (104 diffs).
2. func_001523A0 (20 instr): `if (D_00470AC0) return D_00470AC0->vfunc78(arg); return D_0042B278;`
   with a 4-byte struct return (igResult?). `D_00470AC0` is a refcounted igObject set by
   func_001521F0 (calls slot 0x60 on the old one, then releases it). Find its class with
   metamap.py from the vtable slot 0x60/0x78 owners.
3. vfunc68__10igPsx2FileFv, func_0013C320, then the cands2 list for alchemy_1169E0,
   alchemy_1DDC30, alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, smallest first.
4. func_00205670 and func_0022B160 (docs/matching-log.md "## alch255").

What worked earlier: `bool result = false;` set true in the success branch; 4 KB buffers;
prototypes in a try.sh `//== @head` block. unguard_loop needs a report.json that already shows
the functions exact: run the gates first.
Avoid: func_001B0420 (empty `if`), vtable-writing ctors and dtors, igRef out-of-line dtors,
igObjectDirEntry vfunc58/vfunc64. Never type `py -3 -`. The worktree guard refuses compound
commands (subshells, `&&` with heredocs, `bash x > log; echo`) in some forms: write scripts with
the Write tool and run single plain commands.
Rows: hard-functions.md func_0013E110 (alch259, rename3). Log: docs/matching-log.md "## rename3".
