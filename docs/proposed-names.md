# Proposed names

Names that workers propose while matching wait here for a batch rename pass by the orchestrator. Renaming per lane causes merge conflicts everywhere.

Rules:
- One row per symbol. The evidence is what the function does or what the data holds (calls, strings, the fields it uses), not a guess from its neighbours.
- Use the project's naming style: `unit_verb_object` for functions (for example `map_unit_move`), `g_` for globals, types in PascalCase.
- A batch rename updates the symbol files, sources, headers and docs in one commit. Then the done rows move to `docs/renamed-symbols.md`, so old names in the logs stay searchable.

| Old | Proposed | Kind | Evidence | Lane |
|---|---|---|---|---|
| `vfunc80__12igMemoryPoolFv`, `vfunc80__17igArenaMemoryPoolFv`, `vfunc80__17igAliasMemoryPoolFv`, `vfunc80__18igMallocMemoryPoolFv` | the same with `Fb` (`igResult vfunc80(bool enable)` in igMemoryPool.h and the three pool headers) | signature | igArenaMemoryPool's override reads `a2` (a bool: sets or clears `_poolOptionFlags` bit 8); `igArenaMemoryPool::vfunc70` passes the 1 it also stores in `_isActive` and is EXACT with the bool signature (`build/alch276/c4.txt`) | alch276; applied (rename8) |
| `D_0048FD40` | `g_script_data` | data | Script bytecode pointer: every opcode reads `D_0048FD40[D_0048FD9C]` (`func_0038B460`, `func_003A7320`) | game1 |
| `D_0048FD9C` | `g_script_pos` | data | Script read offset, advanced by every opcode handler | game1 |
| `D_0048FDA1` | `g_script_step` | data | Indexes the per-step handler tables (`func_002C7CA0`, `func_002E8AE0`, `func_0038C100`) | game1 |
| `D_0048FDE4` | `g_game_flags` | data | 0x9A-byte bitset set, cleared and toggled by `func_003187D0`, `func_00318810`, `func_00318850` | game1 |
| `D_00441978` | `g_bit_masks` | data | Bytes 1, 2, 4 ... 0x80 indexed by `flag & 7` | game1 |
| `func_003187D0` | `flag_set` | function | `g_game_flags[flag >> 3] \|= mask` | game1 |
| `func_00318810` | `flag_clear` | function | `g_game_flags[flag >> 3] &= ~mask` | game1 |
| `func_00318850` | `flag_toggle` | function | `g_game_flags[flag >> 3] ^= mask` | game1 |
| `func_003A7320` | `script_op_jump` | function | Adds a signed 16-bit operand to the script offset | game1 |
| `D_00440CD8` | `g_value_type_sizes` | data | Size per value type, read by `func_002B4DA0`'s default case | game1 |
| `func_002B4DA0` | `value_read` | function | Reads a typed value into an int, copies the wide types whole | game1 |
| `func_002B61D0` | `anim_value_start` | function | Animates the value at arg 0 towards `*arg1` with a value type | game1 |
| `func_002B5EE0` | `anim_find_in_range` | function | Looks for an active animation whose target address is in [start, end) | game1 |
| `func_002A8D70` | `math_sin_deg` | function | `func_001DA850(deg * pi/180)`; the callee is probably sine | game1 |
| `func_002A8D90` | `math_cos_deg` | function | `func_001DA430(deg * pi/180)`; the callee is probably cosine | game1 |
| `func_002A8DB0` | `vec3_set` | function | Stores three floats and returns the vector | game1 |
| `func_002A8DE0` | `vec4_set` | function | Stores four floats and returns the vector (twin `func_002B12D0`) | game1 |
| `func_002A8AA0` | `ref_assign` | function | Smart pointer assignment: counts the new object, releases the old | game1 |
| `func_0015F5D0` | `ig_object_release` | function | Called when an Alchemy object's 23-bit reference count reaches 0 | game1 |
| `func_00160B00` | `ig_object_is_of_type` | function | `(object, meta)` test before returning the object (`func_00317430`) | game1 |
| `func_0014F420` | `operator_new` | function | Allocation before every constructor call (`func_00305A30`, `func_00305AD0`) | game1 |
| `func_002B76A0` | `next_power_of_two` | function | `p = 1; while (p < n) p <<= 1;` | game1 |
| `func_002AF930` | `entry_find_free_id` | function | First id in 0xE000..0xEFFF that no entry uses | game1 |
| `jtbl_00415500`, `jtbl_00415F00`, `jtbl_00459710` | `D_` names or step-table names | data | Handler tables the script calls through, not switch jump tables | game1 |
| `D_004870E8`, `D_004870EC`, `D_004870EE` | (none: splat made them from address loads) | data | Fields 0x10/0x14/0x16 of `D_00486FD0.slots[0]` (`func_002B1770`-`func_002B17B0`); the C reaches them as `D_00486FD0` plus an offset, which objdiff and the build accept | game1 |
| `func_00340C20` | `ssModule_register` | function | Queues the four ss* class registrations; called from `func_002A76A0` | game2 |
| `func_00340C60` | `ssModule_init` | function | Flag-guarded module init every registration calls first | game2 |
| `D_00503300`, `D_00503320`, `D_00503330`, `D_00503338` | `_Meta__15ssTimeTransform`, `_Meta__21ssExBlendFunctionAttr`, `_Meta__25ssCustomAnimationCombiner`, `_Meta__19ssBlendFunctionAttr` | data | The classes' meta objects (static members; mangled like `config/alchemy_names.txt`) | game2 |
| `D_0046E2F0`, `D_0046E380`, `D_0046E400` | `__vt__21ssExBlendFunctionAttr`, `__vt__19ssBlendFunctionAttr`, `__vt__25ssCustomAnimationCombiner` | data | Vtables (getMeta slot 0x50: `func_00340680`, `func_00340C10`, `func_00341A10`) | game2 |
| `func_00341120`, `func_003415B0` | `igBlendFunctionAttr_getMetaInline`, `igAnimationCombiner_getMetaInline` | function | Out-of-line copies of an inline accessor returning the parent class's `_Meta` (like `func_001DDF70` for `igGroup`) | game2 |
| `func_00341260` | `__dt__19igAnimationCombinerFv` | function | `igAnimationCombiner`'s destructor, the out-of-line copy this file kept | game2 |
| `func_002AF500` | `fader_update` | function | Updates the ring of fading entry copies (handbook 3.5) | game2 |
| `func_002AF9B0`, `func_002AFAA0` | `special_id_get`, `special_id_set` | function | Read and write the eight slots for ids 0xF000-0xF007 | game2 |
| `func_0015E830`, `func_0015E780` | `igMetaObject_registerClass`, `igArkCore_queueRegistration` | function | The register routine and the registration queue | game2 |
| `D_004877F8` | `g_camera` | data | Object whose state handler at 0x170 `func_0036DCC0` sets; handlers ease its position at 0x74 | game4 |
| `func_0036DCC0` | `camera_set_state` | function | Mode 0-5 at 0x148 or a state handler at 0x170 by state number | game4 |
| `func_0036E150` | `camera_debug_update` | function | Moves and turns the camera on held pad buttons `D_00486650`, wraps angles to [-pi, pi] | game4 |
| `D_00486650` | `g_pad_held` | data | Tested against PS2 pad bits (0x10 up ... 0x8000 square) by `func_0036E150` | game4 |
| `func_0036F660` | `key_store_slot` | function | Stores a key's data in slot 0-7 of its target or of `D_00503A40`, else `func_003B9450` | game4 |
| `func_00370690` | `sound_construct` | function | Constructor of the 0x10-byte sound handle: calls `func_00370A60`, returns `this` | game4 |
| `func_00370A60` | `sound_clear` | function | Zeroes the handle, kind 0xFF, handle word -1 | game4 |
| `func_00370A90` | `sound_stop` | function | Stops the playing handle through the bank of its kind, then clears it | game4 |
| `func_00370720` | `sound_play` | function | Builds a driver request from the id tables and starts kinds 0-2 | game4 |
| `func_00370B50` | `sound_start_bank01` | function | Allocates a handle in bank kind 1 (`D_005032D0`) or kind 0 (`D_004FE0D0`) and plays `id` | game4 |
| `func_00370C90` | `sound_start_bank2` | function | Allocates a handle in `D_00503A40` and plays `id` | game4 |
| `func_00371E20` | `voice_compare_priority` | function | `bsearch`/sort comparator: active first, byte 0x05 ascending | game4 |
| `func_00371EB0` | `voice_compare_order` | function | Comparator: active first, byte 0x06 descending | game4 |
| `func_003D4F40` | `particle_module_register` | function | Queues the three particle class registrations with `func_0015E780` | game3 |
| `func_003D4F70` | `particle_module_init` | function | Guarded one-time flag, called first by each registration | game3 |
| `func_003D4FA0`, `func_003D5060`, `func_003D5190`, `func_003D51E0` | `ParticleArray::instantiateVtable`, `arkRegister`, `getClassMeta`, `arkRegisterFields` (static members) | function | Role names in `config/alchemy_names.txt`; the same four for `ParticleTimer` (`3D52B0`-`3D5520`) and `ParticleInfo` (`3D5760`, `3D59F0`, `3D5B30`, `3D5B90`) | game3 |
| `func_003D55E0`, `func_003D5640`, `func_003D56A0`, `func_003D5700` | `getMetaEnum_IG_PARTICLE_TIME_TYPE`, `_ALPHA_FUNCTION`, `_ALPHA_TYPE`, `_EMITTER_TYPE` | function | `config/alchemy_names.txt` | game3 |
| `func_003D5B80` | an `igSceneInfo` meta getter (out-of-line inline copy) | function | Returns `D_00472CE8`, igSceneInfo's meta; ParticleInfo's parent getter | game3 |
| `func_003D5830` | `igSceneInfo::~igSceneInfo` (out-of-line inline copy) | function | Releases 0x3C, 0x1C, 0x18, 0x14, then the igInfo and igNamedObject parts; called by ParticleInfo's vtable probe | game3 |
| `func_003D69C0`, `func_003D69D0` | `ParticleTimer` traversal callback and its member | function | Registered with `func_0022EC60`; pushes an igTimeAttr | game3 |
| `func_003D7660`, `func_003D7700`, `func_003D7770`, `func_003D7980` | `sound_stream_init`, `_play`, `_stop`, `_update` | function | Handbook 3.6 | game3 |
| `func_003D7EB0`, `func_003D81B0`, `func_003D8200` | `sound_stream_open`, `_close`, `_read` | function | Handbook 3.6 | game3 |
| `func_003D8530`, `func_003D85A0`, `func_003D82D0`, `func_003D8720` | `dma_set_tag`, `gif_set_tag`, `gs_upload_chain`, `dma_gif_start_chain` | function | Handbook 3.6 | game3 |
| `func_00341B00`, `func_00341B60`, `func_00341C20`, `func_00341C30`, `func_00341C40`, `func_00341CB0`, `func_00341D70` | `intlist_node_delete`, `intlist_node_clear`, `intlist_node_free`, `intlist_init`, `intlist_delete`, `intlist_append`, `intlist_get` | function | Handbook 3.10 | game6 |
| `func_0030A2E0`, `func_0030A800`, `func_0030B790` | `packet_put_u16`, `packet_put_digits`, `packet_put_text` | function | Handbook 3.10 (every packet builder of `game_341B00`) | game6 |
| `func_0030C410`, `func_0030C4F0`, `func_0030EBA0` | `font_init`, `font_delete`, `font_text_width` | function | Handbook 3.10 (`func_00343AF0`, `func_00349090`) | game6 |
| `func_00349E60` | `packet_put_box` | function | Handbook 3.10: a 16-pixel-cornered box from x, y, w, h | game6 |
| `D_004FDFD0` | `g_battle_mgr` | data | Handbook 3.10 (also `func_00305A30` recreates it) | game6 |
| `func_0015E830` | igMetaObject register routine (`registerClass`-style static) | function | Every `arkRegister` calls it with the class's name, size, parent and callbacks; returns an igRef by value (docs/alchemy-classes.md) | alch1 |
| `func_0015E780` | register-and-run-dependencies entry | function | Calls the function it gets, then each function in the list that function returns (`registerClass` of every class) | alch1 |
| `func_0015D620` | `igMetaObject::createInstance(igMemoryPool*)` | function | `instantiateFromPool`: follows `_abstractProxy` of abstract classes, then creates an instance | alch1 |
| `func_0015F5D0` | `igObject::internalRelease` | function | Called by every inlined igRef destructor when the low 23 bits of the count reach 0 | alch1 |
| `func_0015E070`, `func_0015DB70`, `func_0015DB30`, `func_0015DBF0` | `igMetaObject` field setup (`getFieldCount`, `appendFields`, `getField`, `setFieldNamesAndOffsets`) | function | Field-setup callbacks: count, append from factories, fetch field k, name/slot/offset tables | alch1 |
| `func_00120590` | placeholder igMetaObject from a pool | function | `if (!X::_Meta) X::_Meta = f(arkCore->+0x34)` before a reference field's `_metaObject` | alch1 |
| `D_00470908` | `g_arkCore` (igArkCore*) | data | +0x34 meta-object pool, +0x390 vtable-pointer offset (`include/alchemy/igArkCore.h`) | alch1 |
| `func_0014CB20`, `func_001375E0`, `func_0016A420`, `func_0016E2D0`, `func_0013F9F0` | default setters of int, bool, string, unsigned short and enum meta-fields | function | Called on field k with the default (640, true, NULL, 0xFFFF, &enumDefault) | alch1 |
| `func_0015BF90` | igMetaEnum builder | function | `(name, member names, values, count)`, once per enum getter | alch1 |
| `func_0016BEE0` | counted-string release `(owner, header)` | function | Last release of an `igStringRef` (`include/alchemy/igObject.h`) | alch1 |
| `func_0015F280`, `func_00107F30` | `igObject::arkRegister`, `igObject::getStaticMeta` | function | Parent register/getter pair of every direct igObject subclass | alch1 |
| `func_0011F6F0`, `func_00103700` | `igObjectList::arkRegister`, `igObjectList::getStaticMeta` | function | Parent pair of the typed lists | alch1 |
| `func_00191EC0` | `igVisualContext::registerClass` | function | igPsx2Window's dependency | alch1 |
| `func_0018D5C0` | module init of `alchemy_18D5C0` | function | Sets the `.sbss` flag `0x46E9D0`; every `arkRegister` of the file calls it first | alch1 |
| `D_004FEA30` | `g_board_actors` | data | 32 actors of 0x240 bytes, initialised by `func_0032D1A0`, spawned by `func_0032D420` | game5 |
| `func_0032B1C0` | `actor_effect_add` | function | Fills a free effect slot (0x218) with `func_0033ADA0`'s object for an id from the actor's tables | game5 |
| `func_0032B350` | `actor_effect_remove` | function | Finds the slot holding the id, hands it to `func_0033AEB0` and clears it | game5 |
| `func_0032D1A0` | `actors_init` | function | Clears the actor block and resets all 32 actors | game5 |
| `func_0032D2F0` | `actor_reset` | function | `memset` of one actor, ids to 0xFF, its info record from `D_0048FDE0 + 0x3A0` | game5 |
| `func_0032D420` | `actor_spawn` | function | Takes slot `n` or the first free, binds it to a stage entry and side, returns the slot | game5 |
| `func_0032DE30` | `actor_remove` | function | Clears flag 1 and releases the entry, the four objects, every id and the handle | game5 |
| `func_0032DAA0` | `actor_facing_snap` | function | Returns 0, pi/2, -pi/2 or pi for the quadrant of the actor's y angle | game5 |
| `func_0032E030` | `actor_find_free` | function | First actor from `start` without flag 1, else -1 | game5 |
| `func_0032E090` | `actor_find_by_owner` | function | First active actor from `start` whose owner (0x76) matches, else -1 | game5 |
| `func_0032E310` | `actor_resolve_code` | function | Maps a script actor code to a slot (direct, by owner, or a special) | game5 |
| `func_0032E440` | `actors_update` | function | Bob/rise update, then per active actor the transform copy and the two update calls | game5 |
| `func_0032E790` | `refarray_clear` | function | Releases every element, frees the data, releases the owner | game5 |
| `func_0032E8A0` | `refarray_set` | function | Grows the array in steps of 4 and stores a counted reference | game5 |
| `func_0032F440` | `track_set_frame` | function | Time = frames x 1,000,000,000 / 60 (vtable slot 0x10 of all three track classes) | game5 |
| `func_00331920` | `track_pause` | function | Sets flag 8 (vtable 0x28 of `D_0046E270`) | game5 |
| `func_00331930` | `track_resume` | function | Rebases the time on `D_00493380`, hands it to the target, clears flag 8 | game5 |
| `func_00332E20` | `clip_tick` | function | Counts the wait at 0x28 down; at zero sets the finished flag 0x800 | game5 |
| `func_00332E60` | `clip_release` | function | Unless waiting or locked, drops every reference and deletes the array | game5 |
| `func_00336060` | `scene_unlink` | function | Takes the object out of its list at 0x124/0x128 | game5 |
| `func_003D3290`, `func_003D37F0`, `func_003D33C0`, `func_003D4D00`, `func_003D4DA0`, `func_003D4F10` | `memcard_init`, `memcard_update`, `memcard_poll_sync`, `memcard_queue`, `memcard_is_idle`, `memcard_queue_clear` | function | Handbook 3.10: module loads, `mcSync` polling, the 32-command ring | game7 |
| `func_003D4B80`, `func_003D4E10` | `memcard_sum_write`, `memcard_sum_check` | function | 16-bit halfword sum and its complement in a file's first 4 bytes (3.10) | game7 |
| `func_002B1F70` | `iop_load_module` | function | Retries `SifLoadModule(path, strlen(args), args)` until it succeeds | game7 |
| `D_00509930`, `D_0050A240`, `D_00424E60` | `g_save_image`, `g_memcard_buffer`, `g_memcard_handlers` | data | The 0x908-byte save image, the 0x7940-byte file buffer, the 13 command handlers (3.10) | game7 |
| `func_003C6EB0` | `board_square_colour` | function | 1 or -1 in a checkerboard over x 1-9, y 4-13; 0 off the board | game7 |
| `func_0028EBE8` | `padInfoMode` | function | libpad call `(port, slot, term, offset)`: term 1 gives the current id, 2 the extended id (`igPsx2Controller::update`) | alch2 |
| `func_0028E9A8` | `padInfoAct` | function | libpad call `(port, slot, -1, 0)` returning the actuator count before `padSetActAlign` (`igPsx2Controller::update`) | alch2 |
| `func_00291070` | `sceMtapInit` | function | called once before `sceMtapPortOpen(0/1)` after `mtapman.irx` loads (`igPsx2ControllerManager::init`) | alch2 |
| `func_00188C40` | (an Alchemy IRX loader) | function | `(result, "sio2man.irx", 1, 0, 0)`, returns an igResult by value compared with `D_0042B270` | alch2 |
| `func_0011A840` | `instantiateFromPool__11igStringObjFP12igMemoryPool` | function | called with NULL, result kept in an `igRef<igStringObj>` whose `_buffer` is read (`init`) | alch2 |
| `func_00191E80` | `instantiateFromPool__15igVisualContextFP12igMemoryPool` | function | registers igVisualContext (`0x191EC0`), then `0x15D620(_Meta, pool)` | alch2 |
| `func_00161B00` | (igObjectList append) | function | `(list, object)`: adds a controller to `_controllers`, a device to `_devices` | alch2 |
| `func_0014F610` | (block free) | function | frees the pad DMA buffer from `func_0014F460(0x100, 0x40)` | alch2 |
| `D_00470A60` | (the counted-string pool) | data | created on first use by `igStringRef::operator=` (`0x14D240(0x10)`, `0x14D040`), passed to `0x14D190` | alch2 |
| `D_005033A0` | `g_board` | data | the board object: recreated by `func_0035A5E0`, used by every function of `game_35A5E0` | game9 |
| `func_0035A690` | `Board_ctor` | function | the board's inline constructor (0x500 bytes, called after `func_0014F420(0x500)`) | game9 |
| `func_0035AB40` | `Board_dtor` | function | deleting destructor: `func_0035CD70(board, 1)`, the members' destructors, `func_0014F780` | game9 |
| `func_0035CD70` | `Board_clear` | function | releases the board's lists, entries, grids and references | game9 |
| `func_0035CB90` | `Board_load` | function | builds the board from a file of four blocks | game9 |
| `func_0035E3E0` | `Board_setGrid` | function | copies grid `n`'s cells and stores `n` at 0x24 | game9 |
| `func_0035E500` | `Board_setFlags` | function | set / add / clear by the sign of `mode` (also called from `game_3A63C0`) | game9 |
| `func_0035E540` | `Board_show` | function | sets flag 2 and calls `func_00338EA0` on every entry | game9 |
| `func_003618A0` | `BoardGrid_dtor` | function | the 0x58-byte grid's deleting destructor | game9 |
| `D_004869B0` | `g_stage` | data | The stage object (0x7634 bytes) that `func_002AB7A0` creates and `func_002AB860` deletes: 320 clips, 256 entries, 256 links | game8 |
| `D_004869D0` | `g_memory_files` | data | 32 slots of 0x30 bytes: name, data, file, saved `igFile` proxy, loaded bit (`func_002AC070`, `func_002AC200`, `func_002AC2E0`) | game8 |
| `func_002AB7A0` | `game_objects_create` | function | Creates the stage, the camera nodes `D_004877F0` and the object `D_004869B8`, then selects camera node 0 | game8 |
| `func_002AB860` | `game_objects_delete` | function | Deletes the three objects `func_002AB7A0` creates | game8 |
| `func_002AB8E0` | `memfile_get_meta` | function | Returns `igMemoryFile`'s meta (`D_0046FAF8`); installed as `igFile`'s abstract proxy by `func_002AC070` | game8 |
| `func_002AB8F0` | `stage_construct`; applied (rename6) as `__ct__8UnkStageFv` | function | Stage constructor: 320 clips through `__construct_array`, clears the entry and link tables, makes the renderer and its helpers | game8 |
| `func_002ABCC0` | `stage_delete` | function | Stage deleting destructor; applied (rename5) as `__dt__8UnkStageFv` | game8 |
| `func_002ABFC0` | `stage_find_entry` | function | Slot of an entry pointer in the stage, or -1 | game8 |
| `func_002AC000` | `stage_find_id` | function | First slot from `start` whose entry has the `u16` id, or -1 | game8 |
| `func_002AC070` | `memfile_add` | function | Registers a memory file (name, data, size) through `func_00151B50` and opens it | game8 |
| `func_002AC200` | `memfile_free` | function | Frees the memory file of a name | game8 |
| `func_002AC2E0` | `memfile_close` | function | Closes a memory file, restores `igFile`'s proxy | game8 |
| `func_002AC3B0` | `stage_update` | function | Per-frame stage update (clips, entries, faders, links, waiting entries) | game8 |
| `func_002AC6D0` | `stage_find_clip` | function | Clip owned by an id that is in use and free to start, or 320 | game8 |
| `func_002AC7A0` | `stage_start_clip` | function | Gets a clip for an owner and queues its load (up to 4) | game8 |
| `func_002ACCB0` | `stage_load_queued_clip` | function | Two-step load of the first queued clip | game8 |
| `func_002ACDF0` | `stage_entry_create` | function | Creates a stage entry with a clip for an owner | game8 |
| `func_002ADB90` | `stage_entry_remove` | function | Removes an entry and leaves a link that plays its clip out | game8 |
| `func_002ADCC0` | `stage_entry_stop` | function | Sets the stop flag and finishes the clip at its next wait | game8 |
| `func_002ADF00` | `stage_entry_create_parts` | function | One entry per part of a packed clip set, chained to the first | game8 |
| `func_002AE340` | `stage_entry_stop_chain` | function | Stops an entry and the entries chained after it | game8 |
| `func_002AE5A0` | `pose_follow` | function | Copies a leader entry's pose (the follow callback at 0x118) | game8 |
| `func_002AE6C0` | `stage_clips_loading` | function | 1 while a clip in use has flag 4 | game8 |
| `func_002AEBA0` | `entry_place_at_camera` | function | Puts an entry in front of the camera with byte offsets and a scale | game8 |
| `func_002AEF30` | `entry_face_camera` | function | Turns an entry to face the camera | game8 |
| `func_002AF270` | `fader_construct` | function | `UnkFader`'s constructor | game8 |
| `func_002AF2D0` | `fader_delete` | function | `UnkFader`'s deleting destructor; stops the live copies | game8 |
| `func_002AF410` | `fader_spawn` | function | Makes one fading copy of the fader's target entry | game8 |
| `func_002AD130` | `__ct__7igAABoxFv` | function | `igAABox`'s constructor (out-of-line inline copy): `igObject` constructor, `igVolume` then `igAABox` vtable | game8 |
| `D_00468B00` | `__vt__8igVolume` | data | `igVolume`'s vtable (`include/alchemy/igVolume.h`), stored first by `func_002AD130` | game8 |
| `D_00467B40` | `__vt__7igAABox` | data | `igAABox`'s vtable (`include/alchemy/igAABox.h`) | game8 |


## twins1, 2026-11-06

The twins' mangled role names (alch1 ruling) and the `_Meta__`/`__vt__`/`__ct__` names their C needs are already in `config/symbol_addrs.txt` (block "Alchemy per-class twins"). Proposed, not applied:

| Old | Proposed | Kind | Evidence | Lane |
|---|---|---|---|---|
| `__vt__` at `0x45E210` and the 60-odd like it | a template class between `igDataList` and `igObjectList` (name to rule) | data | Every typed list's inlined constructor stores it after `igDataList`'s vtable and before `igObjectList`'s | twins1 |
| `__vt__` at `0x45E0F0` and the like | a template class between `igObjectList` and each typed list (`igImageMipMapList`...) | data | Stored between `igObjectList`'s vtable and the class's own | twins1 |
| `func_001D9A20` | `makeIdentity__11igMatrix44fFv`, one shared prototype for `game_2AB7A0`, `game_36DCC0` and `igTypes.h` | function | Writes 1.0 to the diagonal and 0 elsewhere; every class with an `igMatrix44f` member calls it from its constructor | twins1 |
| `func_00125350` and the 13 like it | `<class>` instance function (role name to rule) | function | The register routine's `instanceFunction` for the core meta-field classes; builds an instance through the class's out-of-line constructor | twins1 |
| `igTDataList<T>`, `igTDataStack<T>`, `igTObjectList<T>`, `igTNonRefCountedObjectList<T>` (vtables `0x45E210`, `0x464CC0`, `0x46DBD0`, `0x46DF90`, `0x46E050`, `0x46E110`, `0x46E1D0`) | names to rule (invented by alch3; in `config/symbol_addrs.txt` as `__vt__23igTDataList<P8igObject>` and the like) | type | One class per vtable the typed lists' and stacks' constructors store; slots 0x44/0x54 (data list), 0x44 (stack: trims the capacity), 0x58 (object lists: the element meta) | alch3 |
| `func_0013A370` | `igDataList` set-capacity (role name) | function | Reallocates `_data` for `capacity` elements of `elementSize` bytes; the stacks' slot 0x44 trims to the count with it | alch3 |
| `func_0013A480` | `igDataList` grow (role name) | function | Doubles the capacity (from 4, by 0x400 past 0x400) until it holds `count`, then `0x13A370` | alch3 |
| `func_0013AA20` | `igDataList` remove-at (role name) | function | Removes element `index` (`igDataPumpInfo::removeDataPump`) | alch3 |
| `func_0015DB50`, `func_00160A90`, `func_0015DAA0`, `func_0015E060` | meta-field by name, meta-field copy, replace a field, meta by name (role names) | function | The typed stacks' `_data` retyping and `igDataPump::setDestination`/slot 0x40 | alch3 |
| `func_0015DE80` | `igMetaObject` is-of-type (role name) | function | `igDataPump::update` checks the interface's field against the destination field with it | alch3 |
| `D_0046FC30`, `D_0046F798`, `D_00472648` | the prototype fields of `igLongMetaField`, `igObjectRefMetaField`, `igMatrix44fMetaField` | data | The word after each `_Meta`, set by the class's `registerClass`; the stacks copy it into `_memType` | alch3 |
| `func_001D9F90`, `func_001D9D70`, `func_001D9B90` | `igMatrix44f` copy, multiply in place, multiply (one shared prototype with `game_2AB7A0`) | function | `igMatrixStack`'s push and multiply routines | alch3 |
| `func_001D9F90` | `copyMatrix` (`igMatrix44f`'s copy constructor and `operator=` call it) | function | Copies 16 words from the second argument to the first; `func_002AF410`, `func_0036E510` | alchfix1 |
| `igInstanceFunction` (typedef) and the 14 instance functions | `createInstance` | function | The register routine's `instanceFunction`: allocates in the pool (the default one when null) and constructs | alchfix1 |
| `D_004FE0D0` | `g_layer2d` | data | The 2D layer (`UnkLayer2D`, `include/game/layer2d.h`): units and the models they show, constructed by `func_0031D580`, run by `func_0031DAF0`; every unit function indexes `models[unit->model]`, the glyph sets and sounds put units on it (`func_00311C20`, `func_00370B50`). Not `g_unitMgr` (game10): it owns the models as well, and game11's unit file is its own module | game10, game11, game14, types2 |
| `func_0031EB70` / `func_0031EBB0` | `layer2d_create` / `layer2d_destroy` | function | `new` of 0x1904 into `D_004FE0D0` / destructor and delete (game10 proposed `unitmgr_*`) | game10, types2 |
| `func_0031E9E0` / `func_0031EAF0` | `unitmgr_find_unit_by_model_id` / `unitmgr_find_slot_by_model_id` | function | Searches the 0x500 units for the model id at model 0x04 | game10 |
| `func_0031F830` | `colornode_get_color` | function | Copies a node's RGBA scaled by its ancestors' | game10 |
| `D_00486518` | `g_scene` | data | The scene renderer object (renderer 0x94, draw lists, lights at 0x18478) | game10 |
| `func_00320640` | `scene_lights_reset` | function | Clears the light set and sets up the full-screen light 7 | game10 |
| `func_0031FF90`, `func_003200A0`, `func_00320250`, `func_00320430` | `light_set_rect`, `light_set_color`, `light_set_colors`, `light_set_alpha` | function | Set or animate light fields through `func_002B4E30` | game10 |
| `func_00322640` | `scene_add_quad` | function | Takes a draw command and four vertices, queues it on a list | game10 |
| `func_00322500` / `func_00322590` | `scene_list_append` / `scene_list_push` | function | Draw-list insertion | game10 |
| `func_00322090` | `scene_draw_light_lists` | function | Draws the commands of one light (or all, then swaps the vertex buffers) | game10 |
| `func_0031FDC0` | `scene_draw_command` | function | Applies a command's blend, texture and draws its primitives | game10 |
| `func_00322760` | `scene_new_vertex_array` | function | `igVertexArray::instantiateFromPool` with a format from four flag bits | game10 |
| `func_00322BC0` | `sprite_set_size` | function | Corners, centre and power-of-two texture size from a width and height | game10 |
| `D_004FE0B8` | `g_pool_set` | data | Four memory pools and a default; `func_003196A0` makes one current (`D_00470A98`) | game11 |
| `D_00470A98` | `g_current_mem_pool` | data | Printed as `currentMemPool` by `func_00318DD0`; set by `func_003196A0` | game11 |
| `D_00470AA0` | `g_default_mem_pool` | data | Printed as `defaultMemPool` by `func_00318DD0`; stored as the pool set's default by `func_00318E30` | game11 |
| `func_00319A60` | `image_load` | function | Dispatches on `q_`/`Q_`, `BM` and PNG magic to the loaders | game11 |
| `func_0031A830` | `image_load_bmp` | function | Called for the `BM` magic | game11 |
| `func_003182B0` | `scene_prefix_textures` | function | Its warning string `>> prefixTextures : warning : igSceneInfo is NULL` | game11 |
| `func_003189D0`, `func_003188D0` | `flag_get_number`, `flag_set_number` | function | Read and write a number in a run of game flags | game11 |
| `func_00318A60`, `func_00318C00` | `flag_inc_number`, `flag_dec_number` | function | Add or take one from such a number | game11 |
| `func_0031D7E0`, `func_0031D990` | `layer2d_unit_create`, `layer2d_unit_free` | function | Create and free a unit of the 2D layer | game11 |
| `func_0031DAF0`, `func_0031DD80` | `layer2d_update`, `layer2d_draw` | function | The layer's frame and its hand-off to the renderer's lists | game11 |

## game12, 2026-11-06

| Old | Proposed | Kind | Evidence | Lane |
|---|---|---|---|---|
| `D_004FEA30` | `g_actors` | data | 32 `UnkActor` records; every battle unit indexes it | game12 |
| `D_005097B0` | `g_battle_ai` | data | The AI state `func_003C1000` passes to every handler as the first argument | game12 |
| `D_00424BD0` | `g_ai_value_funcs` | data | 64 handlers `(ai, actor)` returning a halfword value | game12 |
| `D_00424CD0` | `g_ai_score_funcs` | data | 64 handlers `(ai, actor, rank, value)` returning a halfword score | game12 |
| `func_003C1000` | `ai_eval_criterion` | function | Calls `D_00424BD0[k]` for every actor, then `D_00424CD0[k]` with each actor's rank; `(ai, k, flags)` | game12 |
| `func_003C39D0` | `ai_reset` | function | Clears the per-actor values and scores, fills the summary halfwords at 0x2FC4-0x2FCC | game12 |
| `func_003C3C10` | `ai_weigh_criteria` | function | `func_003C1000(ai, k, w)` for criteria 0-15, then clears the scores the actors' settings rule out | game12 |
| `D_0048FD90` | `g_script_step` | data | `u16` step of the battle opcodes' multi-step handlers (`func_002F9890`, `func_002F9B30`, `func_002FA000`) | game13 |
| `D_0048FD98` | `g_script_timer` | data | `f32` set, tested and randomised by `func_002FB390`-`func_002FB520` | game13 |
| `D_004935B0` | `g_script_vars` | data | `s32 *` script variables (`func_002FAE70`) | game13 |
| `D_00493370` | `g_script_options` | data | Bit fields that skip waits and message text (handbook 3.1) | game13 |
| `func_0030A0A0` | `script_resolve_ref` | function | Turns an object-reference byte into an id, 0xF0-0xF7 through `D_0048FDB4`-`D_0048FDD0` | game13 |
| `func_002F9B00`, `func_002FA6D0`, `func_002FB070`, `func_002FB5F0`, `func_002FBB20`, `func_002FBD00` | `script_op_msg`, `script_op_side`, `script_op_timer`, `script_op_text`, `script_op_options`, `script_op_fade` | function | Sub-opcode dispatchers by `D_0048FDA1` (handbook 3.1) | game13 |
| `func_002FB390`, `func_002FB3E0`, `func_002FB520` | `script_timer_set`, `script_timer_wait`, `script_timer_random` | function | The timer handlers | game13 |
| `func_0030A220`, `func_0030A2A0`, `func_0030A2E0`, `func_0030A320` | `text_buf_init`, `text_buf_clear`, `text_buf_add_u16`, `text_buf_add_u32` | function | The 0x1210-byte text buffers of the battle manager (handbook 3.1) | game13 |
| `func_002B75F0` | `rand_n` | function | Random number below its argument (`func_002FB520`) | game13 |
| `D_0049BD90`, `D_0049BD87`, `D_0049BD8C` | `g_cmd_ring`, `g_cmd_count`, `g_cmd_read` | data | Ring of 64 queued command words (`func_002FA000`) | game13 |
| `func_0030BEF0` | `msg_get` | function | Returns message `n` of a group through its self-relative offset table, with the size to message `n + 1` | game14 |
| `func_0030F7B0` | `textline_compile` | function | Compiles message bytes (control codes 0x10-0x18, the 0x16 random choice, the 0x17 flag branch) into a 0x404-byte line, returns its length | game14 |
| `func_0030A380` | `textbuf_put_number` | function | Writes a 64-bit value in decimal glyphs (`__umoddi3`/`__udivdi3` by 10) with width and padding flags | game14 |
| `func_0030A2E0` | `textbuf_put_u16` | function | Appends two bytes, low first, at the write position 0x04 | game14 |
| `func_0030A320` | `textbuf_put_u32` | function | Appends four bytes, low first | game14 |
| `func_0030B240` | `textbuf_get_u16` | function | Reads two bytes, low first, at the read position 0x00 | game14 |
| `func_0030BB00` | `textbuf_put_end` | function | Appends the end code 0x1F | game14 |
| `UnkTextBuf`, `UnkTextWindow`, `UnkMsgTable` | `TextBuf`, `TextWindow`, `MsgTable` | type | One type each in `include/game/message.h`; the packets of game_341B00 are text buffers too, so game6's `packet_put_*` and game13's `text_buf_add_*` rows above name the same functions as the `textbuf_*` rows (keep `textbuf_*`) | msgs1 |
| `func_0030BD40` | `msgtable_window_create` | function | Deletes window `i` of the message table and makes a new 0x1A64-byte one | game14 |
| `func_0030C5D0` | `textwin_layout` | function | Resets the lines, compiles the text and lays it out (`func_0030FB00`, `func_0030C750`) | game14 |
| `func_00311C20` | `glyphset_unit_create` | function | Makes a 2D-layer unit for a glyph (`func_0031D7E0`) and adds it to the set's list | game14 |
| `func_003153E0` | `vtxwriter_lock` | function | Locks a vertex array's position, colour and uv streams (slot 0x64) and keeps pointers and strides | game14 |
| `func_003155B0` | `vtxwriter_put_quad` | function | Writes four positions, colours and uvs through the locked streams | game14 |
| `func_00315520` | `vtxwriter_unlock` | function | Unlocks the streams (slot 0x68) | game14 |
| `func_00316540` | `geomattr_create` | function | `igGeometryAttr::instantiateFromPool` plus the vertex format from four flag bits | game14 |
| `func_00316080` | `attrlist_remove_type` | function | Removes the first attribute whose `getMeta()` is the given meta | game14 |
| `func_00316140` | `attrlist_find_type` | function | Returns the first attribute whose `getMeta()` is the given meta | game14 |
| `D_0048FD94` | `g_script_wait` | data | `f32` wait timer of the timed-wait opcodes, counted down by `D_0049339C` (`func_002DFBE0`, `func_002DFDE0`, `func_002DFF50`) | game15 |
| `D_0049339C` | `g_frame_time` | data | `f32` subtracted from every timer each frame (`func_002DFDE0`, `func_002FB3E0`) | game15 |
| `D_00486810` | `g_pad` | data | Pad state pointer: buttons held at 0x100, pressed at 0x102 (`func_002DFD00`, `func_002DFD70`, `func_002DFED0`) | game15 |
| `D_0048FF2F` | `g_battle_turn` | data | Turn number: cleared by `func_002E0110`, counted up to 99 by `func_002E0230`, compared by `func_002E0310`/`func_002E0540` | game15 |
| `D_0048FF30` | `g_battle_player` | data | Current player: cleared by `func_002E0110`, incremented by `func_002E02F0`, indexes the 0x54-byte player records (`func_002E06D0`, `func_002E2230`) | game15 |
| `D_004FE0E0`, `D_004FE0E4` | `g_attacker`, `g_target` | data | Set by `func_002E1080` from two actor codes and passed to `func_0032C250`/`func_0032C290` | game15 |
| `D_004FE148` | `g_attack_flags` | data | Attack state bits (bits 1, 2, 3-4, 5-6, 7) set by `func_002E1080`, `func_002E1280`, tested by `func_002E1370`, `func_002E2710`, `func_002E2860` | game15 |
| `D_0050323B` | `g_current_actor` | data | The actor the opcodes act on: set from `D_004FE966` by `func_002E0630`, used by `func_002E0930`-`func_002E0C10` | game15 |
| `func_002E0110` | `battle_script_begin` | function | Clears the turn, the player, game flags 0x452, 0x180-0x1FF, 0x43E and the battle records | game15 |
| `func_002E0230` | `battle_script_end_turn` | function | Counts every actor's 0x1F5 down and the turn up (to 99) | game15 |
| `func_002E1080` | `battle_script_attack` | function | Sets attacker, target and attack id and starts the side states (`func_0032C250`, `func_0032C290`) | game15 |
| `D_004FE10C`, `D_004FE128` | `g_attacker_state`, `g_target_state` | data | The two `UnkSlotState` blocks `func_002E1080` passes to `func_0032C250`/`func_0032C290` with the attacker and the target (`include/game/battle.h`) | types3 |
| `D_0048FDE0` | `g_battle_state` | data | `UnkBattleState`: game flags from 0x04, the actors' card records from 0x3A0, the player records from 0x8C8, the AI settings from 0x948 | types3 |
| `UnkSlotState` | `AttackState` | type | Damage at 0x06 computed by `func_0032B620`, hit bits at 0x14 set by `func_0032C2A0` | types3 |
| `func_00305E80` | `battle_mgr_get_panel` | function | Returns the text panel (`UnkBattlePanel`, the 0x1A64-byte text window) for an object of the manager (`func_00341E40` and the other side handlers of `game_341B00`) | types3 |
| `vfunc58__6igAttr...` (slot 0x58 of igAttr and subclasses) | `apply` | function | Applies the attribute to the visual context: every override calls the matching context setter with its fields | alch5 |
| slot 0x60 of igAttr (`vfunc60(igVisualContext*)`) | `getFromContext` | function | Every override reads the context getters and stores the result through its own setters (`0x10F180`, `0x110470`...) | alch5 |
| slot 0x5C of igAttr (`vfunc5C(short)`) | `setUnitID` | function | Stores `_cachedUnitID`; the texture attributes store their `_unitID` first (`0x10F2A0`, `0x114290`) | alch5 |
| slot 0x68 of igAttr (`vfunc68()`) | `release` | function | Frees the id the attribute holds in its context (texture, light, render list) and drops `_vc` (`0x112770`, `0x113EF0`, `0x1134E0`) | alch5 |
| slot 0x74 of igAttr (`bool vfunc74(igVisualContext*)`) | `isSupported` | function | igAttr returns `true`; the texture attributes, igBlendFunctionAttr and igVertexBlendMatrixAttr return the context's answer for a capability number (`0x110000`, `0x113F80`, `0x1152F0`) | alch7 |
| slot 0x54 of igContext (`bool vfunc54(int)`) | `isCapabilitySupported` | function | The attributes' slot 0x74 asks it with capability 0x16 (texturing, blend functions) or 0xD (vertex blend matrices); empty on the PS2 (`0x139D60`, `0x1C9420`) | alch7 |
| `func_001BD1D0`, `func_001BD260`, `func_001BD2A0`, `func_001BAC20`, `func_001BB5F0` ... (the 50 in `alchemy_1027D0`'s alch7 `extern "C"` block) | igPsx2VisualContext's setters (`setAlphaTestEnabled`, `setAlphaFunction`, `setAlphaReference`, `setMaterialMode`, `setMatrix`...) | function | Each is called by one attribute's apply slot with that attribute's fields, and mostly sits in igPsx2VisualContext's vtable four bytes before the matching getter alch5 typed (0x358/0x35C, 0x360/0x364, 0x368/0x36C, 0x184/0x188; the matrix setter is 0x320, its getter 0x334); they become members once igPsx2VisualContext's slots get names | alch7 |
| slot 0x70 / 0x74 of igMultiTextureExt | `setStage` / `setStageArguments` (tentative) | function | igTextureFunctionAttr's apply passes `(_unitID, _functionType, _type)` to 0x70 and, for units above 0, `(_unitID, _functionType, _mode)` to 0x74 | alch7 |
| `func_00103AC0`, `func_00103FF0`, `func_00104280`, `func_00104510`, `func_00108CB0` | `instantiateFromPool__<class>FP12igMemoryPool` (igTimeAttr, igTextureStateAttr, igTextureMatrixStateAttr, igTextureMatrixAttr, igLightingStateAttr) | function | The classes' own instantiateFromPool; the game files call them by address (`game_2AB7A0`, `game_312140`, `game_3D4F40`), so the rename needs those files to use the class names | alch5 |
| `func_001D9A20` | `igMatrix44f_makeIdentity` | function | Stores the 4x4 identity; igMatrix44f's default constructor in the headers | alch6 |
| `func_001DA050` | `igMatrix44f_makeTranslation` | function | Identity 3x3 plus the vector in row 3 | alch6 |
| `func_001DA0B0` | `igMatrix44f_setTranslation` | function | Writes row 3's xyz from a vector | alch6 |
| `func_001DA0D0` | `igMatrix44f_getTranslation` | function | Reads row 3's xyz into a vector | alch6 |
| `func_001DA220` | `igMatrix44f_makeScale` | function | Identity, then the diagonal from a vector | alch6 |
| `func_001DAA00` | `igMatrix44f_makeOrthographic` | function | 2/(r-l), -(r+l)/(r-l) ... from six floats | alch6 |
| `func_001DAAB0` | `igMatrix44f_makeFrustum` | function | 2n/(r-l), (r+l)/(r-l), -(f+n)/(f-n), -2fn/(f-n), m[2][3] = -1 | alch6 |
| `func_001DC4E0` | `igVec3f_cross` | function | Cross product of two vectors | alch6 |
| `func_001DC5D0` | `igVec3f_lerp` | function | `a + t * (b - a)`, called five times by the Bezier point | alch6 |
| `func_001DC4A0` | `igVec2f_lerp` | function | Two-float form of the above | alch6 |
| `func_001DC7C0` | `igVec3f_bezier` | function | De Casteljau point of four control points | alch6 |
| `func_001DC520` | `igVec3f_getOctant` | function | Returns the `IG_MATH_SPATIAL_REGION` of the signs | alch6 |
| `func_001CF0C0` | `getSpatialRegionMetaEnum` | function | Builds the `IG_MATH_SPATIAL_REGION` igMetaEnum (igPlane's `_octant`) | alch6 |
| `func_001D8400` | `igVolume_createFunctionTables` | function | Creates the 12 volume function lists into `D_00472758`-`D_004727B0` | alch6 |
| `func_001D8510` | `igVolume_fillDefaultFunctions` | function | Fills every table entry with the defaults `0x1D8B40`-`0x1D8BF0` | alch6 |
| `D_00472758` | `g_igIntersectionFunctions` | data | igIntersectionFunctionList made by `0x1D8400`; read by `0x1D91E0` | alch6 |
| `D_00470AE8` | `g_igMetaFieldTypes` | data | `__internalObjectList` the meta-field instance creators append to (`0x1CFA90`...) | alch6 |
| `D_0046FF28` | `g_igFloatMetaFieldInstance` | data | igFloatMetaField's instance, used by the math fields' slot 0xC8 | alch6 |
| `D_00472648` | `g_igMatrix44fMetaFieldInstance` | data | Created by `0x1D1270`, returned by igMatrix44fMetaField's slot 0x54 (also `D_00472590`, `D_004725A0`, `D_004725B0`, `D_004725C8`, `D_004725D8` for igVec4uc, igVec4f, igVec4fArray, igVec3f, igVec2f) | alch6 |
| `func_001D9710` | `igVolume_intersect` | function | Dispatches through the intersection table by both volumes' classes | alch6 |
| `func_001D9890` | `igVolume_extendByPoints` | function | Calls the class's extend-by-point entry for each of `count` points | alch6 |
| `D_00493880` | `g_event_windows` | data | A word per event window id, tested 0 for closed (`func_002F69B0` id 0x5D, `func_002F6A70` 0x5E, `func_002F6C90`); passed to every window function | game16 |
| `func_002DE5B0` | `script_jump_table` | function | Called with an entry index and the opcode's length by every table jump (`func_002F5FA0(value - low, 7)`, `func_002F6210`, `func_002F5D50(0, 9)`, `func_002D02F0`) | game16 |
| `func_002DEC90` | `event_window_open` | function | Opens window `id` with a script text (`func_002F66A0`, `func_002F69B0`) | game16 |
| `func_002DEDC0` | `event_window_close` | function | Called on a window id the opcodes found open (`func_002F6930`, `func_002F6BF0`) | game16 |
| `func_002FE590` | `sound_queue_command` | function | Takes 32-bit sound commands whose top byte is the kind (song, volume, tempo, sound, voice; `func_002F6E00`-`func_002F82B0`) | game16 |
| `func_002FE610` | `sound_queue_free` | function | Opcodes wait until it is at least 5 before a song (four commands) and above 0 before a sound | game16 |
| `D_0049C02A` | `g_sound_channels` | data | Five `u16` sound ids, bit 15 a streamed sound (`func_002F7D60`, `func_002F7E50`, `func_002F8020`) | game16 |
| `D_0048FF40` | `g_current_song` | data | the group in the high byte and the song in the low byte, stored when a song starts (`func_002F6E00`, `func_002F82B0`) | game16 |
| `func_002F59A0` | `script_op_var_arith` | function | Adds, subtracts, multiplies, divides or masks a script variable by an operand (operation byte `D_0048FDA3`) | game16 |
| `func_002F5D50` | `script_op_var_compare` | function | Compares a script variable with an operand and jumps on a match | game16 |
| `func_002F6060` | `script_op_var_random` | function | Sets a variable to `lo + func_002B75F0(hi - lo + 1)` | game16 |
| `func_002CFE70` | `script_op_count_actors` | function | Counts the live actors of owners 0-2 and jumps when owner op[0] has at most op[1] | game16 |
| `func_00191E80` | `igVisualContext::instantiateFromPool` | function | registerClass (`func_00191EC0`) then `func_0015D620(igVisualContext::_Meta, pool)`, the twins' instantiateFromPool shape; `alchemy_18D5C0` calls it by address | alch8 |
| `func_00191EC0` | `igVisualContext::registerClass` | function | `func_0015E780(igVisualContext::arkRegister)`; listed as a dependency by five `alchemy_1027D0` classes | alch8 |
| `func_0019C990` | `igParticleArray::getStaticMeta` | function | returns `igParticleArray::_Meta`; igPsx2ParticleArray's arkRegister passes it as the parent's meta getter | alch8 |
| `func_001918D0` | module init of `alchemy_1911B0` | function | `.sbss` flag `0x46E9D8`, then the eight context extensions' registerClass | alch8 |
| `func_001A3380` | `igImage` format from component count | function | 1-4 components to `L_8`, `LA_88_16`, `RGB_888_24`, `RGBA_8888_32`, else `INVALID` | alch8 |
| `func_001A33F0` | `igImage` is-CLUT-format | function | true for `X_8`, `X_4`, `XA_88_16` | alch8 |
| `func_001A3680` | `igImage` format-has-alpha | function | bit test over the alpha formats (handbook 2.7) | alch8 |
| `func_001A4290` | file-name extension finder | function | last `.` of the name or NULL; igClut 0x54 compares the result with a string | alch8 |
| `func_001B34C0` | `igPsx2VisualContext` hardware-scissor update | function | called after the scissor box or type changes (0x2E4, 0x2EC) | alch8 |
| `D_004877F0` | `g_camera_nodes` | data | Six camera nodes and the current one's number at 0x18 (`UnkCamSlots`; `func_002AB7A0` makes it, `func_002B4AB0` returns a node) | types4 |
| `D_00492640` | `g_settings` | data | Settings bits: bit 0 the stereo bit of sound command 0x15, bit 1 the voice opcodes' switch (`func_002F80B0`, `func_002F75E0`) | types4 |
| `func_002B4960` | `camera_nodes_init` | function | Clears the six node slots and sets the current number to 0xFFFF | types4 |
| `func_002B4AB0` | `camera_nodes_get` | function | Returns node `index` of the six, NULL from 6 | types4 |
| `func_002B4B50` | `camera_nodes_find` | function | Returns the slot holding a node, or -1 | types4 |
| `func_002B7480` | `igObject_release` | function | `igRef::release` written out: drops the count at 0x04 and frees the object at zero | types4 |
| `D_00470B38` | `g_systemTimer` | data | The `igTimer*` created in `func_00135790`; igTraversal's time getter reads it | alch9 |
| `func_00200290` | `igAttrStack::reset` | function | Empties the stack and clears its flush state; called per stack by `igAttrStackManager::vfunc54` | alch9 |
| `func_001DBAC0` | `igQuaternionf::setMatrix` | function | Quaternion from a matrix, used by igTransformSource's getters | alch9 |
| `func_0013A800` | `igDataList::insert` | function | Inserts count elements from items at index | alch9 |
| `func_00222830` | `igNode::propagateFlags` | function | Merges masked flags into a node and recurses through its parents | alch9 |
| `D_005032D0` | `g_bank` (provisional) | data | 24 entries of 0xA8 bytes from 0x0C: poses, channels and a script position (`func_002B9630`, `func_002BABB0`) | game17 |
| `D_004877F8` | `g_camera` | data | The current camera every opcode of `game_2BFB00` acts on; `func_002B4B90` changes it | game17 |
| `func_002B79E0` | `heap_alloc` | function | Takes an aligned block from the table of 8-byte blocks; errors in `D_0048FD30` (draft) | game17 |
| `func_002B7E00` | `heap_free` | function | Clears a block found by address (draft) | game17 |
| `func_002BFB00` | `script_op_camera_restore` | function | Restores the saved state at 0x234, whole or by bits | game17 |
| `func_002C07A0` | `script_op_camera_set_on_node` | function | Selects a node for one call to `func_002B30C0`, then goes back | game17 |
| `func_002E2FE0` | `script_op_attack_setup` | function | Fills the attacker and target globals and the attack flags | game19 |
| `func_002E31B0` | `script_op_attack_select` | function | Sets or swaps attacker and target | game19 |
| `func_002E6470` | `script_op_ai_reset` | function | Resets every actor's AI settings and the order list | game19 |
| `func_002E6FD0` | `script_op_ai_add_order` | function | Appends an 8-byte order to `D_005097C0` | game19 |
| `func_002E7950` | `script_op_ai_list_add` | function | Adds to an actor's order lists | game19 |
| `func_002CF4B0` | `Actor_stageEntry` | function | The stage entry of an actor | game19 |
| `func_002CE010` | `script_op_board_apply_size` | function | Applies the current grid's colours and floats to the board's object | game19b |
| `func_002CD190` | `script_op_board_new_ref` | function | Makes the board's reference at 0xB8 again from an actor's attack | game19b |
| `func_002CE5B0` | `script_op_actor_add` | function | Adds an actor at a new stage entry and waits for it to load | game19b |
| `func_002CECB0` | `script_op_actor_state` | function | Sets an actor's state and pose from an operand mask | game19b |
| `func_002BB7A0` | `script_op_sound_start` | function | Starts sound object `op[0]` unless option bit 5 is set | game20 |
| `func_002BB8F0` | `script_op_sound_enable` | function | Turns a sound object on or off | game20 |
| `func_002BC100` | `script_op_sound_link` | function | Links a sound object to a unit, bank entry or other object | game20 |
| `func_002BCB40` | `script_op_sound_setdata` | function | Sets a data word of `D_00503A40` | game20 |
| `func_002BCBB0` | `script_op_sound_testdata_jump` | function | Compares a data word, jumps when true | game20 |
| `func_002BFA10` | `script_op_cam_save` | function | Saves parts of the camera pose by a bit mask | game20 |
| `func_003AE470` | `script_op_panel_call` | function | Runs the current panel item's script as a subroutine | game20 |
| `func_003AFAF0` | `script_op_cam_restore` | function | Restores the saved camera over 12 frames | game20 |
| `func_00378140` | `BattleSide_setupList` | function | Sets up a side's list: count, rows, columns, position | game21 |
| `func_00378280` | `BattleSide_clear` | function | Clears a side's 0x78-byte record | game21 |
| `func_003794F0` | `Fade_apply` | function | Copies a fade's colour and position to its node when ready | game21 |
| `func_003B8540` | `Loader_ctor` | function | Clears the 0x30-byte loader at `D_005056F0` | game21 |
| `D_005051D0` | `g_chance` | data | Two seven-bit chances with a failure bit (`func_0037D650`) | game21 |
| `D_004906D0` | `g_money` | data | The player's money, capped at 99999 (`func_003B2DF0`); part of the battle state's records | game21 |
| `func_00352EF0` | `textbuf_put_digits5` | function | Puts a value up to 99999 as five digit glyphs (9 + digit), blanks 0xF0 in front | game22 |
| `func_00357130` | `shop_put_cursor` | function | Puts the two cursor glyph pairs of a menu row, from the selections at `D_004934E5`-`D_004934E8` | game22 |
| `func_003572C0` | `shop_put_arrows` | function | Puts the up/down arrows of a number being edited, by its limits | game22 |
| `D_00424258` | `g_element_glyph` | data | Glyph per element or colour index: read per `unk136` of the actors and per player | game22 |
| `D_00421610` | `g_tile_set_first` | data | First tile number per tile set; `tileIndex` adds the low byte of a cell id (`func_0036A5B0`) | game23 |
| `D_00421630` | `g_tile_defs` | data | 4-byte tile records read by `func_0036BE80`-`func_0036C180` | game23 |
| `D_005033B0` | `g_cam_anims` | data | One animation per camera node (`func_0036D760`, `func_0036CED0`) | game23 |
| `D_004917D8` | `g_cell_bonus` | data | Per-cell values added to the tile's (`func_0036A6A0`) | game23 |
| `func_0036CED0` | `camAnim_isDone` | function | Tests position against the end for the speed's sign | game23 |
| `func_0036D760` | `camAnim_play` | function | Starts a clip with a speed and flags on the current node | game23 |
| `func_00366F30` | `board_sortCellsByHeight` | function | Bubble sort of a cell list | game23 |
| `func_002FDBD0` | `sendSoundCommand` | function | sound driver front end, IOP RPC | game24 |
| `func_002FE590` | `queueSoundCommand` | function | the 63-entry command ring | game24 |
| `func_002FE630` | `dispatchSoundCommand` | function | the 26-entry dispatch table | game24 |
| `func_00325D30` | `setLightSlot` | function | stage lights | game24 |
| `func_00326CB0` | `cellIndex` | function |  | game24 |
| `func_00326C60` | `setCell` | function |  | game24 |
| `func_002DDF90` | `script_start` | function | Starts a script of the file by number, with an empty call stack | game25 |
| `func_002DEC90` | `script_thread_new` | function | Makes a saved interpreter state in a thread slot | game25 |
| `D_00493880` | `g_script_threads` | data | The thread table | game25 |
| `D_00415178` | `g_script_var_blocks` | data | Pointer to the four variable blocks | game25 |
| `D_004934C8` | `g_actor_set` | data | 64-bit set of actors or cells used by the shop and deck opcodes | game25 |

## game26, 2026-11-08
`func_0038C420` Card_getRec31, `func_0038C470` Card_getBase, `func_0038C4C0` Card_getRec277, `func_0038D180` Actor_setCard, `func_0038D3B0` Actor_clampStats, `func_00393710` Actor_soundId, `func_00393A00` Actor_setLevel, `func_00396840` Actor_nop, `func_0039AFA0` Actor_addExp, `func_0039BAB0` Script_stepTable1, `func_003A55B0` Script_stepTable2, `D_0048FD4C` g_script_stack, `D_0048FD8C` g_script_depth.
| `D_0048FF30` | `g_turn_player` | data |  | game27 |
| `D_0048FF2F` | `g_turn_round` | data |  | game27 |
| `func_00384200` | `script_next_player` | function |  | game27 |
| `func_003B9210` | `file_queue_grow` | function |  | game27 |
| `func_003B92B0` | `file_queue_remove` | function |  | game27 |
| `func_003BAE10` | `iop_alloc_or_hang` | function |  | game27 |
| `func_003BAD20` | `movie_buffers_destroy` | function |  | game27 |
| `func_003BBC50` | `movie_read_pump` | function |  | game27 |

- `igNamedPoolTable` (alchemy_1169E0, vtable 0x460A00): an invented name (alch128). The class has no meta of its own and the image gives no name; rename it when evidence turns up.
- `igMemoryPoolArray` (alchemy_1169E0): an invented name (alch236) for the `{ igMemoryPool** _data; int _count; }` lists at `D_00470AB8` and `D_00470AB0` that igMemoryPool slot 0x68 walks. Layout from the code; likely an Alchemy typed list, so rename it when its class turns up.
- `igBufferNode` (alchemy_1169E0): an invented name (alch240) for the linked node view used by `func_0016BFD0` and `func_0014D150` (next 0x04, prev 0x08, buffer 0x10). Rename it when its class turns up.

- `setEnvMapTexture__23igEnvironmentMapShader2FP17igTextureCubeAttr` (0x8C of igEnvironmentMapShader2): inferred by sig9 from the neighbouring named setters and the field `_envMapTexture`; not a name found in the image.

- `igVolumeContainment` (enum, `include/alchemy/igContainsFunctionList.h`): an invented name (sig18, ruling after alch188) for the return of the contains functions (`igContainsFunction`): `IG_VOLUME_OUTSIDE` 0, `IG_VOLUME_OVERLAP` 1, `IG_VOLUME_INSIDE` 2. The image gives no name; the instance symbols at 0x468200 carry it in their mangled form.

- alch190 (alchemy_1169E0, all invented role names, none from the image): `func_0013FBE0` -> `igGetErrorHandler` (makes the global error handler on first use), `func_0013FB80` -> `igReleaseErrorHandler`, `func_00160BE0` -> `igObjectPoolAlloc` (allocate from an object's pool), `func_00160A90` -> `igCloneObject` (new instance of the same meta, then `func_00160A30` copies in a mode), `func_0015ECA0` -> `igFindObjectByIntField`, `func_00151C10` -> `igFindMemoryFile` (buffer and size of a named memory file).
- alch193 (alchemy_1169E0, invented role names): `func_0013AA20` -> `igDataListRemoveInt`, `func_0016C770` -> `igStringTableGetString`, `func_00163120` -> `igMetaFieldSetDefaultRef`.
- alch196 (alchemy_1169E0, invented role names): `func_0014CFB0` -> `__internalObjectList::appendUncounted` (returns the index), `func_0015C6B0` -> `igMetaFieldFinish`, `func_0015DAA0` -> `igMetaObjectSetField`, `func_0015C570` -> `igMetaFieldSetName`.
- game50 (game_2A7270, the SGI trackball scheme): `func_002A8F20` -> `cursor_trackball`, `func_002A9350` -> `cursor_project_to_sphere`, `func_002A9150` -> `cursor_axis_to_quat`; `UnkCursor.rot` (0x08) is the trackball quaternion.
- sig30 (alchemy_1169E0, invented names): class `igOsServices` for the static object at `0x470CC8` (vtable `0x45E430`, constructor `0x18AC00`), declared in `include/alchemy/igOsServices.h`; `D_00470B60` -> `g_igOsServices` (its lazily set pointer, `func_0018ACA0`), `func_0018ACA0` -> `igOsServicesInit`, `func_0018ACD0` -> `igOsServicesShutdown` (calls slot 0x0C), `func_001505C0` -> `igSystemAlloc` (slot 0x10 or `malloc`), `func_00150630` -> `igSystemFree` (slot 0x20 or `free`).
| `vfunc150__12igMemoryPoolFP14igEventTracker` (typed by alch236; and the alias, arena, malloc, stack overrides) | `setEventTracker(igEventTracker*)` | function | Arena/stack store the argument as the counted `_eventTracker` unless it lives in the pool itself; alias stores it; base releases it; 0x14C returns `_eventTracker` | alch235 |
| `vfunc148__12igMemoryPoolFPCc` (typed by alch236; and overrides) | `printStatistics(const char* title)` | function | Prints the title through func_00164010 when non-empty, then the values of slots 0xB4, 0xB8, 0xA0 | alch235 |
| `vfunc70__22igExternalIndexedEntryFv` | `vfunc70__22igExternalIndexedEntryFP9igIGBFile` (signature `vfunc70(igIGBFile* file)`) | function | Body known: `vfunc54(func_0013B320(((igDirectory**)file->_externalDirectoryList->_data)[_directoryIndex], _entryIndex)); func_0013B360(file, _index, (igObject*)_ref);` (igDirEntry 0x70 placeholder takes the file) | alch269; applied (rename6), with `vfunc70__10igDirEntryFP9igIGBFile` (0x13AF50) |
- alch252 (alchemy_1DDC30, invented): `UnkMorphNode`, a local view of the node class whose meta is `D_00472EF8` (fields 0x2C `_coef`, 0x34 `_morphSeq`; possibly igMorphInstance2 by its place in the _Meta block). igArkCore fields `_unknown15` (exiting flag), `_eventTracker` (0x54), `_failOnDllVersionMismatch` (0x75, named from the message text). `func_00138980` -> `igCharArrayMetaField::setDefault(int, char)` (a non-virtual member; rename batch). `func_00135F90` -> `igArkCore exitPre`; `func_00134EF0` -> `igArkCore version check`.
- alch254 (alchemy_1DDC30, invented): `UnkListNode`, a local view of the node class whose meta is `D_00472D58` (traversal callback `func_0020B170`; field 0x3C `_list`, an igNodeList; the class sorts between igPlanarShadowShader and igProperty in the _Meta block).
- alch255 (invented local views): `UnkStringChunk` (alchemy_1169E0, the counted strings' block chunk: the owner word of a counted string; 0x18 `_last`, 0x20 a byte flag, 0x00 its parent; `func_0016C0D0` merges a freed block, `func_0016C120` frees, `func_0016BEE0` is the release entry) and `UnkStringBlockHeader` (the u16 word counts at -4/-2 of a block); `UnkSelectNode` (alchemy_1DDC30, the child class of meta `D_00473010`'s node, `igObjectList*` at 0x74); `UnkColorNode` (alchemy_1DDC30, meta `D_00472CD8`'s node: `igVec4f` at 0x70, `igColorAttr*` at 0xCC; traversal callback `func_0020B1A0` -> `func_00225DF0`, a bool at 0x20 for "set up").
- alch257 (alchemy_1169E0, invented): `igTextParserView`, a local view of the text parser that func_0013E110/func_0013E800/func_0013E8A0/func_0013E950 share (0x2C `_line`, 0x34 `_cursor`). Retired in alch258: the object is igDriverDatabase (`_currentLine` 0x2C, `_dbIndex` 0x34, now typed `const char*`). alch258 names for a batch: func_0013E740 `igDriverDatabase::skipWhitespace`, func_0013E7A0 `trimTrailingWhitespace`, func_0013E800/func_0013E8A0 `readToken`/`readTrimmedToken` (sscanf into a 4 KB buffer, a new igStringObj), func_0013E950 `readKeyword` (index into the 3-string table `D_00429AB0`), func_0013D9E0 `igDriverDatabase::load(igFile*, const char* name)`, func_0013E110 `readEntry`. `D_0043F978` -> `_ctype_` (newlib character class table; `isspace` is bit 8 at `(_ctype_ + 1)[c]`; applied (rename3)). The igDriverDatabase method names stay proposals (invented roles). igNamedPoolTable slots 0xF8/0xFC: func_00159590 calls 0xF8(level, pool) with a pool and 0xFC(level) without one.
- alch259 (alchemy_1169E0, invented, unit-local before func_0013E110): `igDriverDatabaseEntry` (base, `_type` at 0x0, vtable at 0x4, vtable 0x00461C38, destructor func_0013DC10), `igDriverDatabaseSettings` (0x10, vtable 0x00461C18; func_0013F550 -> `__ct__24igDriverDatabaseSettingsFv`, func_0013F5B0 its deleting destructor), `igDriverDatabaseSection` (0x1C, vtable 0x00461C08; func_0013F700 -> `__ct__23igDriverDatabaseSectionFi`, func_0013F770 its deleting destructor). The two constructor renames unblock func_0013E110. Applied (rename3): the two constructors and the three deleting destructors (`__dt__21igDriverDatabaseEntryFv` 0x13DC10, `__dt__24igDriverDatabaseSettingsFv` 0x13F5B0, `__dt__23igDriverDatabaseSectionFv` 0x13F770); the class names stay invented.
- alch262 (alchemy_1169E0, invented, unit-local): `UnkStringPool` (the counted-string pool at `D_00470A60`, 0x10 bytes: `_table`, `_first`, `_blockSize`, `_pool`; constructor func_0014D040) and `UnkStringPoolTable` (0x18 bytes, constructor func_0016B680); `igBufferNode` gained `_table`, `_size` and the fields to 0x20. `UnkStringChunk` (alch255) is the same node seen from func_0016C0D0 and could merge into igBufferNode.
- rename4 (applied (rename4)): `vfunc68__10igPsx2FileFv` -> `vfunc68__6igFileFPviPFiPv_iPv` (0x146160, igFile's vtable holds it); `vfunc98__6igFileFv` -> `vfunc98__6igFileFc` (0x145F30); `vfunc5C__13igProgramFileFv` keeps its name (no parameters: `a0` is the igResult return slot, `a1` `this`). igBufferNode `_unknown18`/`_unknown1C`/`_unknown20` -> `_freeList`/`_largestFree`/`_empty` (alch263, source only).
- alch266 (alchemy_1169E0): `func_00152060` -> `vfunc90__12igMemoryFileFii` (0x152060, igMemoryFile vtable slot 0x90, seek: `int vfunc90(int offset, int whence)`; igFile's and igMediaFile's slot 0x90 declarations take the same signature). Applied (rename5), with igPsx2File's too (`vfunc90__11igMediaFileFv` -> `vfunc90__11igMediaFileFii` 0x14F1E0, `vfunc90__10igPsx2FileFv` -> `vfunc90__10igPsx2FileFii` 0x187D20: both read `a1`/`a2`, and igPsx2File stays abstract without the override).
- rename5 (applied (rename5)): the clip class is `UnkClip` (`include/game/track.h`, one definition for the stage's `UnkStageClip` and game_32E630's `UnkClip`); `func_00332A90` -> `__ct__7UnkClipFv`, `func_00332AD0` -> `__dt__7UnkClipFv`, `func_002ABCC0` -> `__dt__8UnkStageFv`. Not the same class as `UnkTrack` (0xA8+ bytes, an `UnkRefArray` base). Open: 0x2AB8F0 -> `__ct__8UnkStageFv` (then `func_002AB7A0` allocates with `new UnkStage` through a `static operator new` calling `func_0014F420`).
- rename7 (applied (rename7)): `vfunc54__13igStringTableFv` -> `vfunc54__13igStringTableFPCc` (0x16CAA0, `int vfunc54(const char*)`, only igStringTable declares slot 0x54 in its family); slot 0x74 of the igDirEntry family -> `void vfunc74(igIGBFile*)`: `vfunc74__10igDirEntryFP9igIGBFile` (0x13AF30), `vfunc74__16igMemoryDirEntryFP9igIGBFile` (0x151940, tail-calls slot 0x78 with `a1` untouched), `vfunc74__16igObjectDirEntryFP9igIGBFile` (0x161760); slot 0x164 of the igMemoryPool family -> `int vfunc164(void* block)`: `vfunc164__12igMemoryPoolFPv` (0x1526D0), `vfunc164__17igArenaMemoryPoolFPv` (0x17E140), `vfunc164__18igMallocMemoryPoolFPv` (0x183CC0); `igAliasMemoryPool::vfunc140` passes its `block` (the call keeps `a1`).
- rename7 (proposed, not applied): `func_001FEFB0` -> `__as__20igRef<16igAnimationState>FP16igAnimationState` and `func_001FEF30` -> `__as__21igRef<17igTransformSource>FP17igTransformSource` (igRef<T>::operator=(T*): alchemy_1DDC30 `func_001FECE0` and `func_001FF030` call them on `0xC`/`0x10` of an igAnimationCombinerBoneInfo with `a1 = 0`; mangling by MWCC's scheme, not probed). A mangled name can't stay an `INCLUDE_ASM` stub (`<`, `>` in a file name on Windows) and our C inlines `operator=`, so they wait until the C around them emits the copies. `func_00227E90` is the element destructor that game_31DE60 `func_00320A10`/`func_00321470` pass to `__construct_array`/`__destroy_arr` for 11 `UnkSlot4` at `UnkScene+0x9C` (T is the game's, unknown). `func_0013D960`, `func_0018D540`, `func_00221600`, `func_002225D0`, `func_00222650`: no caller and no data reference; T not provable.
- rename8 (applied (rename8)): slot 0x80 of the igMemoryPool family -> `igResult vfunc80(bool enable)`: `vfunc80__12igMemoryPoolFb` (0x153EE0), `vfunc80__17igArenaMemoryPoolFb` (0x17BF60), `vfunc80__17igAliasMemoryPoolFb` (0x133F50), `vfunc80__18igMallocMemoryPoolFb` (0x181190); all three overrides read `a2` (`andi a2, 0xFF`; `a0` is the igResult return, `a1` this). Slot 0x78 of the igDirEntry family -> `void vfunc78(igIGBFile* file)`: `vfunc78__10igDirEntryFP9igIGBFile` (0x13AF40, empty), `vfunc78__16igMemoryDirEntryFP9igIGBFile` (0x151950, reads 0xA4/0xB8 of `a1`), `vfunc78__16igObjectDirEntryFP9igIGBFile` (0x1617E0, the file's slots 0x64/0x60, 0xA4, 0xBC); `igMemoryDirEntry::vfunc74` passes its file on.
- alch277 (applied (rename9)): igQueue slot 0x64 as `igResult vfunc64(void** item, bool wait)`: `vfunc64__15igStandardQueueFv` (0x1854B0) -> `vfunc64__15igStandardQueueFPPvb` (check the override reads a2/a3); unblocks `func_00164A40` (igQueue service-thread entry, 40 words).
- alch278 (applied (rename9), except igStackMemoryPool 0xC0: its override reads `_elementSize`, not `a1`, and stays `void* vfuncC0()`): `vfunc78__13igSymbolTableFv` (0x16D730) -> `vfunc78__13igSymbolTableFi` (rehash with a capacity, as igLocationTable's; func_0016CF30 calls it with `_hashCapacity`); `vfunc68__13igSymbolTableFv` (0x16D3F0) -> 4 arguments (a1..t0: calls slot 0x60 with a2, else slot 0x6C with all four, returning slot 0x60's index when found), `vfunc6C__13igSymbolTableFv` likewise; `vfunc68__15igLocationTableFv` (0x14D840) with 5 arguments (a1..t1) the same way; `vfunc174__17igAliasMemoryPoolFv` -> takes an igMemoryPool* (counted set of `_4C`, then `_9 = pool->vfunc160(this)`); `vfuncC0__17igStackMemoryPoolFv` -> takes a size (a1).
- rename11 (applied (rename11)): igSymbolTable slot 0x74 as `bool vfunc74(unsigned int address, unsigned int size, int index)`: `vfunc74__13igSymbolTableFv` (0x16D620) -> `vfunc74__13igSymbolTableFUiUii` (vfunc6C calls it with a1..a3; the body uses a1 for vfunc70 and a3 as the stored index; a2 unused). igMedia slot 0x78 (pure) as `int vfunc78(const char* name, int length)`: `vfunc78__11igPsx2MediaFv` (0x18A750) -> `vfunc78__11igPsx2MediaFPCci` (func_0014DE20 passes the path and the length before ':'). igObject slot 0x08 as `void vfunc08(int arg)` (igObject's is empty, with no null test, so it is not the destructor): `vfunc08__8igObjectFv` (0x15EE20), `vfunc08__11igPsx2MediaFv` (0x1896C0), `vfunc08__17igArenaMemoryPoolFv` (0x17E200, passes its a1 on), `vfunc08__15igVisualContextFv` (0x1AE1B0), `vfunc08__19igPsx2VisualContextFv` (0x1B41C0) -> `...Fi`. igMemoryPoolArray: `func_0015AB70` -> `__nw__17igMemoryPoolArrayFUi`, `func_0015A980` -> `__ct__17igMemoryPoolArrayFv` (func_00153C90 is their only caller, size 12 and a null test). Later batch: `func_0015A9F0` has the deleting-destructor shape (`__dt__17igMemoryPoolArrayFv`), `func_0015AB90` is its `operator delete`.
- rename12 (applied (rename12)): igObject slots 0x10 and 0x14 take the copy source: `vfunc10__8igObjectFv` (0x15EE40) -> `vfunc10__8igObjectFP8igObject` (func_001604D0, the deep copy, calls it with its a1 after the fields), `vfunc14__8igObjectFv` (0x15EE70) -> `vfunc14__8igObjectFP8igObject` (func_001605A0, the shallow copy). Every igObject-derived vtable keeps igObject's empty bodies at both slots (no overrides). igMemoryPoolArray: `func_0015A9F0` -> `__dt__17igMemoryPoolArrayFv` (null test, frees `_data`, `flag > 0` frees the object; its one caller, func_00153D40, passes 1 = `delete`), `func_0015AB90` -> `__dl__17igMemoryPoolArrayFPv` (only the destructor calls it). Later batch: igThreadManager slot 0x5C takes the thread (`vfunc5C__15igThreadManagerFv` 0x16D9C0, `vfunc5C__19igPsx2ThreadManagerFv` 0x18BCA0 -> `...FP8igThread`; both use a1, func_0016DB50 passes vfunc54's thread); igFile slot 0x88 is `char* gets(char* buffer, int size)` (`vfunc88__11igMediaFileFv` 0x14F080 reads up to size-1 bytes to a newline and terminates; check igPsx2File 0x187BC0 and igMemoryFile 0x152040 first).
- rename14 (applied (rename14)): `vfunc5C__15igThreadManagerFv` (0x16D9C0) -> `vfunc5C__15igThreadManagerFP8igThread`, `vfunc5C__19igPsx2ThreadManagerFv` (0x18BCA0) -> `vfunc5C__19igPsx2ThreadManagerFP8igThread`; `vfunc88__11igMediaFileFv` (0x14F080), `vfunc88__10igPsx2FileFv` (0x187BC0), `vfunc88__12igMemoryFileFv` (0x152040) -> `...FPci`. Proposed, not applied: igFile 0x88 named `gets` (or `fgets`-like `readLine`); the two real bodies stop after the newline and keep it, as `fgets` does.
- rename18 (applied (rename18)): igFile slot 0x88 named `gets` (ruling rename14): `vfunc88__11igMediaFileFPci` (0x14F080), `vfunc88__10igPsx2FileFPci` (0x187BC0), `vfunc88__12igMemoryFileFPci` (0x152040) -> `gets__...FPci`; igFile's own entry is pure. Later batch: `func_00134F50` (0x134F50, returns its argument after clearing the core) may be `__ct__9igArkCoreFv` if the static-initialiser caller func_00134CD0 reads as a constructor call.
- alch288 (applied (rename22)): `vfunc68__11igMediaFileFPviPFiPv_iPv` (0x14E8F0) -> `vfunc68__11igMediaFileFPviPFPvi_iPv` (the body calls the callback with `(arg, -1)` and `(arg, vfunc64(...))`, a0 = arg); `vfunc54__8igFolderFv` (0x146630) takes a1 and a2 and stores a counted reference through a0 (an igRef returned through a hidden pointer, with `this` in a1?); check its callers before naming. Applied (rename20): `vfunc54__8igFolderFPCc`, `igRef<igStringObj> (const char* name)` (formats "%s/%s" from _folderName and name; the a0 store and `v0 = 0` are igRef's by-value return). Not applied: the 0x68 callback, because the matched `igFile::vfunc68` calls it as `(read, arg)` while igMediaFile calls `(arg, read)`; one declared type for both needs `int (*)(int, int)` with an `int arg`, or casts (ruling). `func_00201120`/`func_002014D0` (attr push/pop with a flag, called by func_0020AA80 with 0).
- alch289 (proposed): `vfunc8C__8igThreadFv` (0x18BF00) returns igResult (a0 hidden, this a1) and takes two ints (a2 tested with `& 0xF`, then stored at 0x20; a3 stored at 0x24); `vfunc9C__12igPsx2ThreadFv` (0x18B930) returns igResult and takes (a2 passed on to the object at 0x30's slot 0x7C, a3 an `int*` receiving 0x34); `vfunc58__28igInterpretedShaderProcessorFP14igSimpleShader` (0x21CD30) takes a second argument (a2, passed to both inner slot calls) and returns bool; igTransformSequence slots 0x80/0x84 (`vfunc80__19igTransformSequenceFv` 0x22B710, `vfunc84__...Fv` 0x22B880) take `(int index, igMatrix44f* matrix)` (vfunc70 at 0x22BA10 calls them so). Applied (rename20): `vfunc8C__8igThreadFPvUi` `(void* stack, unsigned int stackSize)` (the fields at 0x20/0x24 are `_stack`/`_stackSize`), `vfunc9C__12igPsx2ThreadFbPPv` `(bool wait, void** result)` (a2 goes to igSemaphore::vfunc7C(bool wait), a3 receives `_result`), igShaderProcessor/igInterpretedShaderProcessor 0x58 `(igSimpleShader*, void* arg)`, igTransformSequence/igTransformSequence1_5 0x80/0x84 `(int, igMatrix44f*)`.
- rename20 (applied (rename22)): `igSimpleShader::vfunc90` (0x2274D0) takes an argument (a1, passed as the 0x58 call's `arg`), mangled `Fv` now.
- alch290 (applied (rename22)): `vfunc58__13igStringTableFv` (igStringTable slot 0x58, placeholder) takes `(char* string, int offset)`: `func_0016C7D0` (0x16C7D0, the string-table append) calls it with the new string's address in the data and its offset when `_hashIndex` has entries (a hash insert); then `func_0016C7D0` can be written. `func_0015E2B0` (0x15E2B0) adds a run-time field to a class and its subclasses (`igMetaObjectAddField`?), `func_0015E1E0` its first half, `func_0015DF00` the class at a preorder index of the subtree.
- alch293 (applied (rename24)): `vfuncA8__7igImageFv` takes a stream (a1; its slot 0x64 is called with `(&field, 4, 1)` four times and `(_pixels, 1, _imageSize)`, then slot 0x60 closes it): a read-from-file slot; `vfuncA8__11igPsx2ImageFv` probably the same (not checked). `vfuncB0__20igVertexArray2HelperFv` takes `(int component, int index, unsigned char value)` (a1-a3; sets one byte of an igUnsignedCharList, igVec3ucList or igVec4ucList element). `vfunc128__19igPsx2VisualContextFv` takes `(IG_GFX_LIGHT_TYPE type)` and returns the light id; `vfunc15C__19igPsx2VisualContextFv` takes `(int lightId, const igVec3f& direction)` (igLightAttr::vfunc58 calls both). Data: `D_00471B20`..`D_00471B50` -> `igPsx2VertexArray1_1_k_pBlendedVertsList`, `_k_pBlendedNormsList`, `_k_pWaitSeqList`, `_k_lastArrayUsed`, `_k_lSequence`, `_k_textureCoordCompiled`, `_k_multipassCompiled` (names already in config/alchemy_names.txt; now defined in alchemy_1911B0.c under the D_ names).
- rename22 (applied (rename23)): `vfunc64__13igSymbolTableFv` (0x16D360) returns igResult (a0 hidden, this a1) and takes eight arguments: a2 an address passed to slot 0x60 (the symbol index, -1 when none: then D_0042B278 is returned), a3..t3 and the first stack word passed on unchanged to slot 0x5C as `(name, nameSize, address, size, file, fileSize)`, and a pointer at the second stack word that is zeroed first; a lookup by address, `igResult (unsigned int address, char* name, int nameSize, unsigned int* start, unsigned int* size, char* file, int fileSize, int* x)`. igMetaField 0xD8 takes a third argument: `vfuncE4__11igMetaFieldFPCcPvii` calls it as `vfuncD8(value, string, arg)` with its own fourth argument in a3 (the header has `(void* value, const char* string)`); every override needs reading.
- rename23 (applied (rename23)): `vfunc64__13igSymbolTableFv` -> `...FUiPciPUiPUiPciPi`; igMetaField 0xD8 takes a third `int arg` (`vfuncE4` passes its fourth argument), every `vfuncD8__...MetaFieldFPvPCc` (22 overrides) -> `...FPvPCci`, and `vfuncD0__11igMetaFieldFP8igObjectPCc` -> `...PCci` (its matched body leaves a3 untouched for the 0xD8 call, so it passes the same argument through); `vfunc94__14igEventTrackerFv` -> `...FUiPcPci` (igResult; looks key up through slot 0x98 into two 0xFF-byte buffers and passes the result with its three other arguments to _callStackTracer's 0x68); `vfunc68__17igCallStackTracerFv` -> `...FUiPciPciPcPci` (igResult; igPsx2CallStackTracer inherits it). `D_0042B270`/`D_0042B278` declared without `const`.
- rename23 (proposed): `D_00462520` is the vtable of a small class used as a local in the ark initialiser `func_00134CD0` (slot 0x08 `func_00134C90`, slot 0x0C `func_00134CC0`, which the initialiser calls directly on the local); it needs a class name and `__vt__` symbol before `func_00134CD0` can be written.
- alch296 (proposed): `func_0011F6F0` is `igObjectList::arkRegister` (registered through `igObjectList::registerClass`, builds `_Meta` with `igDataList` as parent). `func_0013A0B0` looks up an igContext extension's meta object by name (`_pExtList` entries' `_pName`, returns `_pMeta`). `func_0013B800` removes an info object from a directory's `_infoList` (find, release, `func_0013AA20`, clear the freed slot).
- alch296 (rename batch; applied (rename25) but func_00136720 and func_00134CD0): `vfunc60__17igCallStackTracerFv` returns igResult (a0 hidden, this a1) and takes `(unsigned int key, char* name, char* buffer, int size)` (igEventTracker 0x94's shape): it calls slot 0x64 with `(key, symbol[256], 0xFF, &line, file[256], 0xFF, &x)` and then slot 0x68 with `(key, symbol, line, file, x, name, buffer, size)`, returning slot 0x64's result. So `vfunc64__17igCallStackTracerFv` is `igResult (unsigned int key, char* symbol, int symbolSize, int* line, char* file, int fileSize, int* x)`. `vfuncA8__14igEventTrackerFv` returns igResult and takes one `const char*` (`func_00136720` calls it with `D_004299B0`); `func_00136720` is `func_00135F90`'s twin (slot 0xB4, `D_004299A0`) and waits for it.
- alch298 (rename batch; igIGBFile 0x80 return applied (rename25); putc/puts, igThread 0x94 (one argument) and igDirEntry 0x94 applied (rename27); the igRef<T> destructors open): `vfunc84__11igMediaFileFv` and `vfunc84__10igPsx2FileFv` take `int c` (putc: a byte store at the place, -1 when binary or closed); `vfunc8C__11igMediaFileFv` takes `const char*` (puts: strlen, grow, memcpy); `vfunc94__8igThreadFv` takes two arguments (an object at a1 whose slot 0x78 is called, a size at a2 masked with 0xF); `vfunc94` of igDirEntry is called by `igIGBFile::vfunc80` with the file as its argument, and `vfunc80__9igIGBFileFv` returns int 1. Out-of-line `igRef<T>` destructors (`if (this) { release; if (flag > 0) delete this; } return this;`): `func_0013D960`, `func_0018D540`, `func_00221600`, `func_002225D0`, `func_00227E90`, `func_00238590`, `func_00238610`, `func_00238690`, `func_00238710`; each needs its `__dt__` name. `func_0022BAE0` divides two unsigned 64-bit values with a one-entry cache (`D_00473FD8` dividend, `D_00473FE0` divisor, `D_00473FE8` quotient, `D_00473FF0` remainder). `func_00154050`/`func_00154220`: igNamedPoolTable get/set of a record's pool.
- alch300 (rename batch; applied (rename28)): `vfunc70__15igVisualContextFv` (0x1AFCF0, empty) takes `(int x, int y, const char* text)`: `igVisualContext::vfunc68` (0x1AFAF0, the frame-rate counter) calls slot 0x70 with a0 this, a1 0, a2 0, a3 the `sprintf` buffer `D_00471E40` when `_commandLineFrameRate` (0x3D) is clear; when it is set, it prints the same buffer through `func_00164010` only on the frame the counters were just reset. Check igPsx2VisualContext's slot 0x70 entry before the retype.
- alch302 (rename batch; ps2layer.h and func_0015D390 declarations applied (rename28), names open): `func_00247010` (alchemy_246400, defined `(int a, int b, int c, int d)`) takes the position, normal, colour and texture-coordinate pointers of a draw (`func_001B6630` passes `char*`s; declared there locally with `void*` parameters, provisional until one declaration in `ps2layer.h`); `func_00246FF0(int i, int value)` takes texture unit i's coordinate pointer (`func_001C7050` declares it locally `(int, void*)`); `func_0015D390` returns `igObjectRef` by value from `(igMetaObject* meta, igMemoryPool* pool)` (declared locally above `func_001D8EC0`; its body in alchemy_1169E0 is still asm). Names: `func_001B8FF0` makes the light list (`initLightList`-style), `func_001C2AB0` the texture list, `func_001C7050` sets the multi-pass texture coordinates, `func_001D8EC0` builds the volume prototype list, `func_001B6630` is vfunc110's draw-arrays helper.
- alch310 (rename batch; signatures applied (rename29), readBufferToImage open): `vfunc32C__19igPsx2VisualContextFv` and `vfunc330__19igPsx2VisualContextFv` take `(int index, const igMatrix44f* matrix)`: a switch over the matrix stacks (index 0, 1, 2, 0xA..0xD -> stacks at 0x3CC..0x3E8), `preMultiplyTop` (0x32C; `postMultiplyTop` in 0x330) on the selected stack, then slot 0x320 with the stack's top. `vfunc2A4__19igPsx2VisualContextFiiiiii` takes an `igImage*` second (`func_001B2DE0` reads the buffer into it). `vfunc1F0__19igPsx2VisualContextFii` returns bool (texture bind; 1 on success). `func_001B2DE0` could be named readBufferToImage.
- rename29 (rename batch): `vfunc1E0__19igPsx2VisualContextFv` (0x1C3740, placeholder `()`) takes `(int texture, int red, int green, int blue, int alpha)` and returns bool: it stores the four channel bit counts in texture entry words 0x74..0x80, classifies the layout from which counts are non-zero and their sums, and writes the entry's pixel format to word 0x70 (0..0xA), returning 0 for an unknown layout. Mangled `vfunc1E0__19igPsx2VisualContextFiiiii`; igVisualContext's slot 0x1E0 to check with `slot.py`. `D_00472558` (`long long`) could be named for the texture memory in use (freeTexture subtracts each entry's size).
- alch313 (rename batch): `vfuncA8__20igVertexArray2HelperFv` (0x1AAD90, placeholder `()`) takes `(int component, int index, float value)`: a1/a2 saved, f12 stored into the float, Vec2f, Vec3f or Vec4f list element `component` of vertex `index` for slot 5 of func_001A8930; `vfuncAC`/`vfuncB0` (rows) are its siblings and likely need the same kind of fix.
- alch313 (rename batch): `vfuncA0__11igPsx2ImageFv` (0x1B70C0, placeholder `()`, slot 0xA0 of igImage) reads a1 and a2: a1 is compared with 0, 1 and 0x10000, a2 is an igImage* whose `_pfmt` (0x2C) selects the case; it keeps a bool-like result in s0. Type the slot from igImage's and igPsx2Image's bodies before trying it.
- alch315 (names): `func_002099E0` is igBillboard's traversal callback; `func_0021E1A0` and `func_0021E2B0` are igIntersectTraversal's group and transform callbacks; `func_0021D310(igIntersectTraversal*, igNode*)` is its per-node test (non-zero skips the children); `func_00202500(igBillboard*, igMatrix44f* out, const igMatrix44f* modelView, const igMatrix44f* viewInverse)` computes the billboard matrix; `func_00224700` (alchemy_1DDC30, declared `(char*, char*)`) takes the node and the traversal (its callers cast; ruling alch315).
- alch316 (names): `func_001C25B0(igPsx2VisualContext*)` loads the context's node list (`_unknown610`) from registry sections named D_004368D0 + n; `func_0016AD80(igStringObj*, const char*, int at, int count)` inserts `count` chars at `at` (called with `at = _length` it appends); `func_00165E70(igRegistry*, const char*, int)` finds a section by name (-1 if none); `func_001C7750(context, prim, count, offset, lengthIndex)` draws from `_vertexArray2[0]`; `func_001A7940` allocates igVertexArray1_1's buffers. Rename batch: igVertexArray2 slot 0x54 is called by func_001C7750 as `(prim, igIndexArray*, igPrimLengthArray*, context)`, so the guarded draft casts the two refs to `int` until the slot is typed.
- alch318 (names): `func_002209F0(UnkMorphNode*)` rebuilds the node's active-coefficient index list (coefficients with |c| > 5e-7) and feeds the targets at 0x38's list (slots 0x58 count, 0x60 `(index, weight)`, 0x68 `(index, coef)`); `func_00222F90(igPlanarShadowShader*)` builds each light's planar shadow matrix into `_mvmList` (a candidate for an igPlanarShadowShader member, e.g. `updateShadowMatrices`).
- alch318 (names): the bss pointers `D_00473DA8`/`D_00473DB0` (igBlendFunctionAttr; the second set to ZERO/ZERO), `D_00473DB8` (igBlendStateAttr, on), `D_00473DC0` (igLightingStateAttr, off), `D_00473DC8` (igTextureStateAttr, off), `D_00473DD0` (igGeometryMaskAttr, mask 1), `D_00473DD8` (igAlphaStateAttr, off), `D_00473DE0` (igStencilFunctionAttr: ref 1, EQUAL, ops KEEP/INCR/INCR), `D_00473DE8` (igCullFaceAttr, off) are igPlanarShadowShader's shared shadow-pass attrs (static members, e.g. `_blendFunc`, `_stencilFunc`).
- alch319 (rename batch): `vfuncE0__20igVertexArray2HelperFv` (0x1ABCB0, slot 0xE0) reads a1 as `unsigned int* format` and fills it from the vertex data sets 1, 3, 2, 5, 6, 8, 7, 9 and 4 (as igVertexArray1_1::vfuncE0's format word); type the slot `(unsigned int* format)` at least. `vfuncBC__19igPsx2VisualContextFv` (0x1B27E0, slot 0xBC) reads a1 (an index stored to `_368`) and a2 (an `int*` handle, -1 = make one through `func_001C3100`); type it `(int index, int* handle)` from its callers. `func_001BF7D0(context, char** positions, char** normals, a3, int handle)`: a3 is compared `< 0` and vfunc11C passes -1, vfunc304 a packet pointer; settle its type.
- alch319 (rename batch): `vfunc438__19igPsx2VisualContextFv` (0x1B6B30, slot 0x438) reads a1 as an igVertexArray* (null-tested, slots 0x5C format, 0xA4/0x9C per-vertex copies, `_0C` count) and makes a new igVertexArray from it (`igVertexArray::instantiateFromPool(NULL)`, slot 0x58 with this context in t0): type the slot `(igVertexArray* source)` (igVisualContext's own `vfunc438__15igVisualContextFv` likely the same).
- alch320 (names): the vtables `D_00461C38` `__vt__21igDriverDatabaseEntry`, `D_00461C18` `__vt__24igDriverDatabaseSettings`, `D_00461C08` `__vt__23igDriverDatabaseSection`, and `D_00461C28` the vtable of the settings' key/value pair class (two igStringObj at 0x0/0x4, vtable at 0x8; ctor `func_0013F440`, deleting dtor `func_0013F490`), needed before that family can be C. igNamedPoolTable's tracker loops: `func_001585E0` (names the trackers), `func_001588D0`/`func_00158C30` (set event tag / class name), `func_001589D0`/`func_00158D30` (the same, saving the old buffers, at most count), `func_00158B10`/`func_00158E70` (one name each from an array), `func_00158F90` (marker); `func_0013FC50(igEventTracker*, int on)` the lock switch; `func_0014B4C0(igIGBFile*)` the load-state reset.
- alch321 (names): `func_0021C130(igObject*, const char* name)` returns `igRef<igDriverDatabase>`: a copy (func_001604D0) of the ark core's `_driverDatabase` that parses the text func_0021C2F0 reads for `name` (func_0013D9E0); `func_0021C2F0(igObject*, const char*)` returns `igRef<igStringObj>` (the file text); `func_00203220(igAABox*, igObject*)` grows a box over an igTransformSequence's key frames (slot 0x94 key count, 0x84 key matrix); `func_002194F0(owner (unused), igObject* object, igObjectList* values, igStringRefList* names, igStringRefList* keys, igStringRefList* fieldNames)` sets igObjectRefMetaField fields by name (caller func_00219A80); `func_0013AE30` is also called with an igStringRefList and an igStringRef by value (the igIntList find body serves both, 4-byte elements).
- alch322 (rename batch): `func_002603E0(Ps2VramBlock*, value)` stores `value` into `Ps2VramBlock::_30`, which alchemy_25BE10 also sets from an int argument (func_0025F9xx's setter, the `t->_30 = arg0` store); its caller passes `entry->_34->_pImage`: retype `_30` and both setters in the PS2 layer together. `func_001BF7D0`'s fourth parameter: tested `slti < 0` and passed to `func_00244690(short*)` unchanged; vfunc304 passes `packets()[0]`, vfunc11C -1.
- alch322 (names): igVertexArray2Helper::vfuncE0 could be `getVertexFormat`; vfuncA8 `setFloatComponent`; igPsx2VisualContext::vfunc1E0 `setTextureChannelBits`; slot 0x438 `copyVertexArray`; igImage slot 0xA0 `convert`.
- alch327 (names): `func_0015FBB0` could be `igObjectWriteToIGB` and `func_0015FD50` `igObjectReadFromIGB` (object record writer and reader; their first parameter is an `igObject*`, typed `void*` in the declaration beside igObjectDirEntry); `func_0015DCC0` `igMetaObjectLayoutFields`; `D_00470940`, `D_00470948`, `D_00470950` the location lookup counters of igEventTracker::vfunc98 (all lookups, call-stack tracer lookups, table answers).
- alch327 (rename batch, signatures): igMemoryPoolInfo slots 0x5C/0x60/0x64 and igMemoryPoolContextInfo slots 0x5C/0x60 return an igResult and take `(igRegistry* registry, int section)` (0x60 reads the info's name and fields from the registry with func_00166360/func_00166100), but their symbols are `...Fv`; igNamedPoolTable's placeholder slot 0x5C takes `(int index, igMemoryPool* pool)` (func_00155C00 calls it with 0 and 3). These block those six functions.
- alch328 (names): `D_00473C60` the current geometry draw node (written by `func_00204D80`, read by its geometry callback `func_00204560(igCommonTraversal*, igGeometry*)`; unit view `UnkGeometryDrawNode`, slot 0x9C `(igGeometry*, igModelViewMatrixAttr*)`, bit mask at 0xB8); `func_00202A00` is igBitMask's append-one-bit.
- alch328 (names): `func_0022B1E0(UnkTimedSwitch*, double time)` returns the child shown at a time (a sequence/switch class's `getChildAtTime`; its class has no header yet: igGroup with igDoubleList at 0x20, double at 0x28, int mode at 0x30); `func_0022B3D0` its `findTimeIndex`.
- alch328 (rename batch): `igTraversal::vfunc54` takes one argument (igCompileTraversal::vfunc54 keeps its a1 in s1 and passes it to `vfunc54__11igTraversalFv`): retype the slot (likely `(igNode*)`, as slot 0x58) and the overrides together; igCompileTraversal::vfunc54 can be written then. igCompileTraversal::vfunc74 could be `reset`; its three clears look like one inline `removeAll`-style member of the object list.
- alch329 (names): igPsx2VisualContext slot 0x110 `drawPrimitives(int prim, unsigned int count, unsigned int offset)`; igPsx2Image/igImage slot 0xA0 `convertInPlace` (or Alchemy's `convert`); `func_001D43A0` `igAABox_transform`; the PS2 layer's `func_00247040`/`func_002473E0`/`func_00247B40`/`func_002490C0`/`func_00249860`/`func_00249C60` the point, line, triangle (plain, indexed) and sprite (plain, indexed) draw functions, declared locally `(int count)` / `(int count, unsigned short* indices)` above vfunc110.
- alch331 (rename batch): `func_0015FBB0`/`func_0015FD50` to `igObject*` needs `(igObject*)_ref` at igObjectDirEntry::vfunc90 and vfunc74 (alch330's range) in the same batch; igMemoryPoolInfo::vfunc64 takes no arguments (keep `()`). Names: `D_003F0360` the registry's default section name; `D_003F0368`..`D_003F03E0` igMemoryPoolInfo's registry value names (stride 8).
- alch332 (names): igCompileTraversal::vfunc54 starts a compile (clears the context, pushes the root model-view matrix and compiled-transform record); igTraversal slot 0x54 could be `begin(igNode*)` or `preApply`: run by apply before the node's functions.
- alch332 (rename batch): `func_0011A840` is `instantiateFromPool__11igStringObjFP12igMemoryPool` (registerClass, then func_0015D620 on igStringObj::_Meta; it sits before instantiateVtable__11igStringObj as every class's does); `func_0021CA90(const char*)` needs it for `result.instantiate(NULL)` and returns `igRef<igStringObj>`: D_00473D98 (an object with slot 0x54 returning an `igRef<igStringObj>` for a name, unit view needed) resolves the name, an igFile opens it with "r" and the result is set from the file's `_fileName`.
- alch332 (names): `D_00473EA0`/`D_00473EA8` are igTraversalFunctionLists built by `func_00225B90` from copies of D_00473CB0 (the compile traversal's table); `func_00225DF0` swaps D_00473EA0 into D_00473CB0.
- alch332 (names): `func_001FF840(igAnimationDatabase*, igObject* list, igIGBFile*, igObject*)` saves an object that the list holds and that is an igNamedObject through `func_00145B40` under its name; its list parameter could be `igObjectList*` (every caller passes one of the database's object lists).
- alch336 (names): `func_002143F0(igGroup*, int)` returns `igRef<igNode>` and removes child index (likely `igGroup::removeChild(int)`); `func_00214650(igGroup*, int flags)` updates the group after a child with those flags leaves (counterpart of `func_00222830` in vfunc84); `func_00201A90(igAttrStackManager*, igAttr*)` pushes an attribute (likely `igAttrStackManager::pushAttr`); igCommonTraversal slot 0x54 is the traversal start (clear and projection defaults on `_vc`, view matrix, user time, default time attribute).
- alch336 (names): `func_00214590(igGroup*, igNode* child)` removes a child by pointer through func_002143F0 and returns its index or -1 (likely `igGroup::removeChild(igNode*)`).
- alch337 (signature): `igVertexArray2Helper::vfuncD8` (`vfuncD8__20igVertexArray2HelperFv`) takes `(int dstIndex, igVertexArray* source, int srcIndex, unsigned int* format)`: it tests format bits 1, 2, 0x400000, 0x800000 and 4 and the weight and index counts (bits 4-7, 8-11), and per set component copies `source` slot 0x74/0x80/0x8C/0x98/0xA4, then the weights (0xB0) and indices (0xBC) at srcIndex into its own setters (0x68/0x74/0x80/0x8C/0x98, weights 0xA8) at dstIndex (likely the per-vertex copy; compare `func_001A7020`). Needs the mangled name changed before it can match.
- alch337 (type): the file-local `struct igVertexFormat { unsigned int _value; }` in alchemy_1911B0 could move to a header as the type of `igVertexArray1_1::_vertexFormat` and of slot 0x5C's return in a later batch.
