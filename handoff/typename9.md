# typename9 hand-off (unit-local Unk types)

Done (each byte-identical):
- Script blocks: the labels D_0048FD4C/D_0048FDA0/D_0048FDB4 are views of g_script_data's members (the opcodes reach the same bytes as fields), so they stay views, now declared in script.h with the block types. ScriptThread holds the three blocks itself; cdraft23's ScriptStateCopy view is gone. game_2CB350/game_3B1960 spell the registers as `g_script_data.regs[n]` (scores up).
- BoardTimer: board.h has the u16 layout (used, cellX, cellZ, count; card, record, power); BoardTimerCard view gone (add_card 99.38 -> 99.53, the rest hold).
- UnkMsgKey -> message.h MsgGroupInfo (script_op_msg_load_group 96.79 -> 94.48 under ruling typename2; row 325).
- AngleTable, ScriptVarBlock named (renames rows).

Open, in order:
1. game_32E630's `UnkAnim` is igAnimationCombiner (made by its instantiateFromPool; states at 0x18 = `_animationStateList`, `node` at 0x0C is an igAnimationSystem field): swap it with the real class and `igRef<igAnimationCombiner>`; check the vtable calls `node->unk58()`/`unk5C()`. game_317E20's `UnkAnimRef` is a different type (a callback's view, value at 0x04).
2. open.py from `UnkAttr` on, skipping the placement.h family (UnkFloat12, UnkPlacement, UnkPlaceVec, UnkPlacementEx) and UnkSideCell: their names are in mangled symbols, so they need symbol rows first.
Scripts in build/typename9/: check.sh, fdiff.sh (compares full-build objects, so useless for guarded bodies), open.py, addrows.py, retype.py, bufview.py.
