fold13 (2026-11-20): the 2D animation types in keymgr.h, game_337FF0's light view, Track slots 0x20/0x24; byte-identical.
Done: `include/game/keymgr.h` holds Anim2D (0x118, with game_373860's destructor/operator delete inline
members under `#ifdef __cplusplus`), Anim2DMgr, Anim2DRes, Anim2DInst, Anim2DGroup(Frame), Anim2DXform; the views
in game_2B7750, 2BB7A0, 36EB00, 373860, 3B8680 are gone (Anim2DLists, Anim2DResGroup(Member), 36EB00's
UnkKeyTarget folded in).
Clashes: 0x4C `f32 time` (lwc1), Mgr 0x80 `u16 count` (lhu/sh), Inst 0x0C `f32 time`, 0xD0 `s32 *vars`,
0xDC `dataId`, 0xE5/0xF8 `camCount`/`camUsed`, 0xF4 `dataPos`, 0x100 `res`, 0xA4 `ColorChannel channel`
(keymgr.h now includes layer2d.h). game_337FF0's UnkAnim337/UnkAnimTarget337 became `EntryLight *` and
`ref30->setAmbient(color1)` (slot 0x7C). renames.tsv block `# fold13` names the four Track slot overrides.
Open, in order:
1. Track's `unk20`/`unk24` in track.h keep their names (comments only); a lane that may rename methods
   names them `setFrameRange`/`setup` after the rows are applied.
2. Anim2D fields still unk: 0x50-0x5C, 0xB8, 0xBC, 0xC0-0xC8, 0xD4, 0xD8, 0xE6, 0xE8, 0x114.
Scripts: `build/fold13/ed36.py`, `ed373.py`, `edinst.py`, `ed337.py` (one-off cuts and renames; fieldref --path did
the 36EB00 instance fields).
