# read9 hand-off (naming: game_32B1C0, game_32E630)

Rows: `config/renames.tsv` block `# read9, 2026-11-20` (functions, two vtables, `g_attack_streak`, eight types).

Functions left unnamed, in order of payoff:
- game_32B1C0: `func_0032C6C0` (2704 bytes asm; reads g_board and actor angles; its result feeds `func_0032D150`, which then returns the actor's cell kind), `func_0032D150`, `func_0032B480` (a look angle through the camera node; purpose unclear), `func_0032D640` (wrapper of the unnamed `func_0032A6F0`), stubs `func_0032C5C0`, `func_0032D6E0`, `func_0032DE10`, `func_0032DE20`, `func_0032DFF0`, `func_0032E430`.
- game_32E630: `func_00334030` (reads a loaded clip's igDataPumpInfo/igActorInfo/igSceneInfo/igAnimationDatabase), `func_00333260`, `func_003339E0` (loader job 3), `func_003374A0` (per-frame, from stage_update), `func_00337180`, `func_00334EB0` (makes the igLightSet/igLightStateSet of a light set), `func_003360C0` (billboards, "billscale"), `func_00330480` and its three callees, the slot functions `func_00331660` (seek, slot 0x20), `func_00331780` (0x24), `func_00331990`/`func_003325D0` (0x30, update), `func_003320F0` (0x34), `func_003322F0`, `func_003323E0`, `func_00331E40`, `func_00331F30`; the reference getters/setters `func_00331110`/`func_003314F0` (0x10), `func_00332D20` (clip 0x18), `func_003370F0`, `func_00333FB0`.
- Constructors `func_0032EB50`, `func_00331340`, `func_00331C80` stay held back (rename50: by-value igRef parameters).

Open questions:
- game_32E630's `UnkScene` looks like `StageEntry` (flags 0xF0, chain 0x124/0x128; `scene_queue_build` gets every new entry). Check field by field and fold it into `include/game/stage.h`; the `scene_*` rows would then become `stage_entry_*`.
- `UnkLight`, `UnkLightSet`, `UnkScene` are defined differently in game_31DE60, game_3239B0, game_337FF0 and game_33D360, so no type rows were given for them.
- Members use the mangled form (read1 ruling) for the track slots; `track_pause`, `track_resume`, `track_set_frame` (applied earlier) could follow as `pause__13UnkTimedTrackFv`, `resume__13UnkTimedTrackFv`, `setFrame__8UnkTrackFf`.

Field proposals for other headers (include/game/actor.h, battle.h): `UnkSlotState` (AttackState) 0x0E hitChance, 0x10 the chance of bit14_1 (role unknown), 0x15 knockedOut, bit14_0 hit; `UnkActorInfo` 0x08 hp.
