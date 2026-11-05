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
