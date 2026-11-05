# Proposed names

Names that workers propose while matching wait here for a batch rename pass by the orchestrator. Renaming per lane causes merge conflicts everywhere.

Rules:
- One row per symbol. The evidence is what the function does or what the data holds (calls, strings, the fields it uses), not a guess from its neighbours.
- Use the project's naming style: `unit_verb_object` for functions (for example `map_unit_move`), `g_` for globals, types in PascalCase.
- A batch rename updates the symbol files, sources, headers and docs in one commit. Then the done rows move to `docs/renamed-symbols.md`, so old names in the logs stay searchable.

| Old | Proposed | Kind | Evidence | Lane |
|---|---|---|---|---|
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
