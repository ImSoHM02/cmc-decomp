# read25 hand-off (naming: game_340C20, game_312140)

Rows: `config/renames.tsv` block `# read25, 2026-11-20` (functions, data, five types).

Functions left without a name, in order:
- game_340C20: `func_00341120`, `func_003415B0` (out-of-line `_Meta` getters of igBlendFunctionAttr and igAnimationCombiner; the mangled `getStaticMeta__19igAnimationCombinerFv` belongs to Alchemy's own copy `func_002383C0`, so the game copies need a decision on duplicate names); `func_003415E0`/`func_003415F0` (setup and cleanup thunks) and `func_00341A20`/`func_00341AA0` (make and release `D_00503368`, made by `func_001F9710(func_00159600(3))`): name once `func_001F9710`'s class is known. `UnkAnimTimer` (field `active` at 0x30) waits on the same.
- game_312140: `func_003174C0` (direct children compared by exact meta, then `func_003170D0` on each; name after reading its tail), `func_003132A0` (max of a transform source's slot 0xFC; read the source class), `func_00316A20` (textured quad writer), `func_00312540`, `func_003133E0`, `func_00313AC0`, `func_00313CF0`, `func_003147C0`, `func_00314330` (big data-pump and material builders under `scene_build`), `func_00317890`, `func_003175F0` (name lookup in a tree, `cam_anim_get_view`), `func_00312140` (empty).
- Trivial `*p` getters `func_003174A0`, `func_003174B0`, `func_00317880` left unnamed (inline igRef accessors).

Field changes made in game_312140.c (local types): `UnkOwner.unk20` and `UnkListOwner.list20` -> `attributes`, `UnkListOwner.list1C` -> `children`, `UnkBlendFunctionView.unk28` -> `haveVertexColor`.
Proposals for other headers: none.
Doubt: `UnkOwner` and `UnkListOwner` are the same igAttrSet view; only `UnkListOwner` has a type row (`AttrSetView`); merging them is a code change for a later lane.
