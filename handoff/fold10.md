fold10 (2026-11-20): battle manager window table and game_32E630 folded; byte-identical, no guarded score moved.
Done: battle.h `WindowMenu` (was UnkBattleSide + UnkBattleCursor; 0x0A a union of `u16 unk0A` with `u8 index`/`s8 sindex`,
the cursor's `value` -> `unk0A`, its `unk0C` -> `base`); `BattleMgr` 0x150 `WindowMenu *menus[64]` (cursor = menus[3],
side160 = [4], cursor2 = [7], side184 = [13]); 11 units moved (build/fold10/foldmenu.py, foldhdr.py).
game_32E630 on stage.h's StageEntry/Stage (build/fold10/fold32e.py, fold8's script keeping `UnkStatus`). fold8's
"0x50 frame" was not the igResult return: clip_load_data (now an igRef user) was held back past func_00333900's
INCLUDE_ASM; a braced `extern "C" { func_00333900 prototype }` after it releases it (game81). stage.h unchanged
there; StageEntry 0x10C is now `struct UnkLightSet *lights` (game_2AB7A0's unk10C use renamed).
Open, in order:
1. Image2DBank (viewclust 11) into a header: entries are 0xA8 bytes from 0xC (24 of them, then 24 pointers at 0xFCC);
   game_2B7750's Image2DEntry is the fullest entry view (channels at 0x44, key 0x78, script 0xA4); game_36EB00's
   UnkBank1Entry is the bank indexed as an array: `&g_image2d_bank[handle].chan` is `&bank->entries[handle]`
   (another spelling of the address; check codegen), its 0x4C/0x58/0x64/0x70 are the channels + 8; game_2BB7A0 reads a `void **items` at bank 0x0 (the header);
   game_337FF0's Image2DBank derives from UnkRec33D and its entries are `UnkLightSlot : UnkLight` with destructors
   (its constructor/destructor need them): keep destructors in the header type and check 2B7750 still matches.
2. WindowMenu: 0x02 count, 0x06 columns, 0x0A cursor, 0x0E scroll done (fieldref --rename); 0x0C `base` is the
   chosen item (the script jumps by it): rename it when a reader agrees.
3. game_337FF0's UnkActor2/UnkOwned33B into StageEntry (fold8 item 2; 0x10C there is `UnkCounter *`, a clash with
   `lights`: read it).
Scripts: build/fold10/checks.py R UNIT... (equiv+behav --no-detail), docstructs.py.
