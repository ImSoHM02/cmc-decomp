# rename35 hand-off

Base 4cf7d8d8. Slot batch applied in one split, full build byte-identical.

Applied (symbol_addrs, headers with `/* hand: rename35 */`, INCLUDE_ASM names):
- igImage 0x58 `(igImage*, int x, int y, int width, int height)` -> `vfunc58__7igImageFP7igImageiiii`. Game caller func_0033CD70 unchanged (cmpfn 0 diff).
- igProgramFile/igElfFile 0x6C fourth `int arg3` (`...FPCcPcii`); igElfFile vfunc68 passes 0, never read.
- igArenaMemoryPool 0x1A0 `void (void* address, int size)` -> `vfunc1A0__17igArenaMemoryPoolFPvi` (only vtable with the slot).

Exact and bare: igImage `vfunc58` (alchemy_1911B0, 1004 bytes; alch375's t58b.txt).

Open targets, in order:
1. Rename batch: igSymbolTable slot 0x68/0x6C `size` as `int` (`vfunc68/6C__13igSymbolTableFPCcUiUiPCc` -> `...FPCcUiiPCc`).
   Evidence: igElfFile vfunc68's last two diffs (st_value/st_size load order) vanish with `(int)symbol->st_size`
   (EXACT, block build/rename35/e68g.txt); both matched bodies store size into an `int record[4]`. Re-check them after.
2. igElfFile `vfunc68` (alchemy_1169E0, guarded at 2 diff): after item 1, drop the cast (block e68e.txt) and go bare.
3. igArenaMemoryPool `vfunc1A0` (alchemy_1169E0, guarded at 14 diff, registers in the range loop): row in
   docs/hard-functions.md; next is a pair-struct view of the ranges.
4. rename34's list: igImage `vfunc5C`, igIGBFile `vfunc6C`, igVertexArrayHelper `vfunc90`/`vfunc84`, slot 0x68 rename.

Avoid: a second `rangeEnd` pointer in vfunc1A0 (141 diff); a `size` local in igElfFile vfunc68 (no change).
Scripts: build/rename35/ (rename35.py, docs35.py, docs35b.py, chkdiff.py for try.sh .chk files; blocks
t58b, e68e/e68g, a1a0/a1a0b/a1a0c).
Rows: docs/hard-functions.md `vfunc68__9igElfFileFP13igSymbolTablei`, `vfunc1A0__17igArenaMemoryPoolFPvi`. Log: `## rename35`.
