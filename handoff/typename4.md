# typename4 hand-off (unit-local Unk types)

Done (each byte-identical; objdiff changes only the four scores below):
- game_312140: `UnkVtxUv` -> `igVec2f` (ruling typename3; `vtx_write_points_2d` 93.69 -> 91.64, `vtxwriter_put_quad` 90.27 -> 87.81, in their rows); `UnkList` -> `igDataList` (`_count`/`_data`); `UnkDevice`/`VtxLock` -> `igVertexArray`/`igVertexArrayLock` (`vfunc64`/`vfunc68`, `_component`...).
- game_31DE60: `UnkSlot4`, `UnkRefHolder` -> `igObjectRef` (func_00321450/60 ctors, func_003213D0 deleting dtor).
- New `include/game/pad.h`: `Pads`/`Pad`/`PadMotor` replace game_2A7270's `UnkFlagsObj`/`UnkTimedObj`/`UnkTimedSlot` and the `UnkPadState` views (2DF9B0, 2F9AF0, 37E970, 385700).
- `UnkRgba` (2FC0B0, 3239B0) -> `UnkColor`; game_36EB00 `UnkSoundReq` -> filequeue.h `FileReq` (owner `Anim2DRes *`, callback typed).
- game_2AB7A0 `entry_copy_node_position` 61.73 -> 80.41 (row pointer + four f32 locals; only the low-half mask left).

Open, in order:
1. game_2A7270 still declares `extern Pad g_pads` and casts `(Pads *)&g_pads`; `D_004866A8` is `pads[1]` (keep the label's relocation).
2. Left as is: `UnkObjList` (track.h, a mixed view, in `igRef<>` signatures), `UnkWorldPos`/`UnkActorVec4` (game types; UnkWorldPos is in mangled symbols), `UnkNode` (36DCC0, C-style vtable view; a C++ class swap risks the call form), `UnkDriverInfo` (36EB00, 0x2C bytes, not FileReq's 0x20).
3. Next by count: `UnkEntryNode`/`UnkEntryObj` (stage.h), `UnkSceneNode` (light.h), `UnkBuffer` (36EB00), `UnkIdList` (2D9980), `UnkBits8` (a generic bit byte; name row only).

Scripts in build/typename4/: check.sh (split, OK build, report vs report_start.json), retype.py, pads.py, vtxarr.py, slot31.py.
