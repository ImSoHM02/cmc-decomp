protocheck2 (2026-11-20): `tools/protocheck.py` gained `--fix-returns`, `--hoist NAME...` and `--widths`
(docs/building.md "Declarations that disagree"; toolchain.md "C linkage hides signature mismatches").
`--fix-returns --skip game_37E970 game_341B00 game_2E2C60 game_385700` (fold18's units): 84 prototype lines
in 33 units, byte-identical. Kept 89: 54 a use reads the value, 16 skipped units, 18 a return type the unit
doesn't know (AnimNode, UnkVec4, UnkRefObject...), 1 not one line. Rerun with --dry-run for the list.
`--hoist`: actor_resolve_code into actor.h (`--header`; the suggestion was fold18's battle.h; three u8-code
prototypes widened to s32 first, byte-identical) and flag_test into layer2d.h: 28 unit copies gone.
Refused (a unit that includes the header disagrees): flag_get_number (s32 vs u16 return, values used),
xform_move_to (18 units, param types), actor_set_card (game_3AC190 UnkTempActor*, u16 in 34A070/3A63C0),
msg_get (9 units), flag_set/flag_clear (game_2E7D50 s32: giving it u16 broke the match, so reverted).
anim_stop_in_range has no C definition and two signatures. Units that don't include the header keep
their copies; `--add-include` exists but was not used: layer2d.h is a poor home for the flag functions, and
a `flags.h` (or the flag functions in their own header) needs the orchestrator's choice first.
`--widths`: 0 of 320 asm-only globals have a declaration no asm access agrees with (width/sign at offset 0).
Open, in order: 1. a flags header (flag_test/set/clear/get_number) with --add-include; 2. next repeats
(func_0014F610 26 units, no def; file_load_start/take; g_frame_time); 3. the [3] parameter rows by build.
Report: `python tools/protocheck.py --out build/protocheck2/report.txt`.
