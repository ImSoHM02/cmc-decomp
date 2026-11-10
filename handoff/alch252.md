# alch252 chain hand-off (after alch258)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch257/`, absolute path).

Done in alch258 (alchemy_1169E0, all unguarded): `include/ctype.h` (newlib table `D_0043F978`
plus `isspace`); func_0013E740, func_0013E7A0, func_0013F3E0, func_0013E800, func_0013E8A0,
func_0013E950, func_0013D9E0. The invented `igTextParserView` is gone: the parser object is
igDriverDatabase, with `_dbIndex` (0x34) typed `const char*` in its header (hand note).

Open targets, in order
1. cands2 list for alchemy_1169E0, alchemy_1DDC30, alchemy_1911B0, alchemy_1C9820,
   alchemy_18D5C0, smallest first. Next small ones: func_001523A0 (alchemy_1169E0, 20 instr:
   struct-return virtual 0x78 on the global `D_00470AC0`, else `D_0042B278`; class of
   `D_00470AC0` unknown, find it with metamap.py), vfunc68__10igPsx2FileFv, func_0013C320.
2. func_0013E110 (igDriverDatabase entry reader): needs the two classes it news modelled first
   (0x10 bytes, ctor func_0013F550, parser func_0013EA10; 0x1C bytes, ctor func_0013F700(obj,
   index), parser func_0013ED10; vtable at offset 4, deleting dtor at slot 8). It compares the
   token with `D_00429B00`, then with the 13-entry string table `D_00429A60`.
3. func_00205670 and func_0022B160 (docs/matching-log.md "## alch255").

What worked: `bool result = false;` set true in the success branch (target `daddiu s0, 1`);
4 KB `char buffer[0x1000]` locals; prototypes in a try.sh `//== @head` block.
unguard_loop needs a report.json that already shows the functions exact: run the gates first.
Avoid: func_001B0420 (alchemy_1911B0) is an empty `if (p) {}` (refused); vtable-writing ctors and
dtors, igRef out-of-line dtors, igObjectDirEntry vfunc58/vfunc64.
Never type `py -3 -` (no script file). sed with a `$var` file operand is refused by the guard:
spell paths out or use the Edit tool.
Rows: none new. Log: docs/matching-log.md "## alch258".
