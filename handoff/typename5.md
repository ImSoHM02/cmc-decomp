# typename5 hand-off (unit-local Unk types)

Done (each byte-identical; one guarded score moved):
- game_2A7270 `g_pads` is `Pads` (`&g_pads.pads[0]`, `&g_pads.pads[i]`); `D_004866A8` stays `extern Pad` (pads[1]'s own symbol). game_2CB350/game_2D2310 call `pad_vibrate(Pad *, s32, s64, s32)` on them.
- stage.h `UnkEntryObj`/`UnkEntryNode` -> `igTransform`/`igAnimationModifier` (`_m`, `setM`, `_boneIndex`, `_transform`, `_type`).
- light.h `UnkSceneNode`: slot 0x58 is igNode's `getParent` (was `child`; the comments said child): a view of igAttrSet, kept (getParent returns igNode*, which the group calls and `ref->_ptr = parent` take as the same view).
- game_36EB00 `UnkBuffer` -> keymgr.h `Anim2DGroup` (func_00370EC0 ctor, _EF0 deleting dtor, _F50 init, _F60 clear).
- game_2D9980 `UnkIdList` -> `IntList` (casts dropped; guarded `script_op_actor_create_linked_pair` 98.82 -> 98.55, in its row).
- Type rows: `UnkBits8` -> `Flags8`, `UnkEffect` -> `Effect` (moves `__ct__9UnkEffectFi`).

Open, in order:
1. game_2B2C00 declares `extern char g_pads[]` and calls `pads_hold_controllers(g_pads, g_controller_mgr)`, but game_2A7270 defines it `(void)`: settle the prototype (check the asm for a0/a1 use) and use `Pads`.
2. `UnkSceneList` (game_32E630) is an igNodeList (`ig_node_list_instantiate_from_pool`; count 8, data 0x10): needs a typed element read (`igTObjectList<igNode>` has no `get` yet).
3. Next without rows (build/typename5/open.py): `UnkMetaFieldView`, `UnkCardRecord`, `UnkLists337`, `UnkActorTemp34A`, `UnkBattleCardBits`, `UnkStageObj`, `UnkTempActor`.
Left on purpose: typename4's list, `UnkLayerVec4` (layer2d.h comment), `UnkGroupView`/`UnkRefObject` (views).
Scripts in build/typename5/: check.sh (~2.5 min), open.py, retype.py, entry.py, group.py, padcall.py.
