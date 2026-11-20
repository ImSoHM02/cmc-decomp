fold14 (2026-11-20): AI action scores, the board marker object, Track slot names, igDirEntry notes; byte-identical.
Done: `AIActionScores actionScores[32]` at BattleAI 0xDC0 (ai.h; users are all asm). `BoardMarker` and `CellPos` moved
to `include/game/board.h` with `extern BoardMarker g_board_markers`; the C uses of D_004FE914-D_004FE970 in ten game
units are fields now (`entries[]`, `cell.height`, `pos`, `id2`, `unk5B`, `slots[]`). The split folds its labels:
`size:0x80` on g_board_markers (stops at the named g_cursor_cell_x, so it covers only 0x4-0xC) plus 570 lines in
`config/reloc_addrs.txt` from `build/fold14/relocgen.py WT` (every %hi/%lo of a D_ label in 0x4FE910-0x4FE990).
Track slots 0x20/0x24 are `setFrameRange`/`setup`. igDirEntry.h comments on 0x58/0x90 corrected (aread8).
Open, in order:
1. Symbol renames for the orchestrator: renames.tsv `# fold14` g_board_markers -> g_board_marker; later the
   named fields inside (g_cursor_cell_x/y, g_selected_actor, g_board_marker_flags) could become fields too
   (about 250 C uses; they need reloc lines like the D_ ones: relocgen.py with the names added).
2. igDirEntry slot 0x58's signature (`igObject *`) needs the symbol renames vfunc58__10igDirEntryFv and
   vfunc58__16igObjectDirEntryFv -> ...FP8igObject before the header can change.
3. D_00423B10 (range pattern grids): only func_00347F70 (asm) reads it, `lhu` at [pattern * 9 + row], bit
   `1 << col`; 0x190 bytes is not a whole number of 18-byte grids, so read the extent before typing it.
4. BoardMarker fields 0x16-0x2C, 0x48, 0x5B, 0x5C are named unk: read board_markers_update and func_003270B0.
