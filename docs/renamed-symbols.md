# Renamed symbols

Written by `tools/rename.py` from the applied rows of `config/renames.tsv` (do not edit).
Logs (`docs/matching-log.md`, `docs/hard-functions-done.md`, `handoff/`) keep the old names; search this table for them. Why is the first sentence of the row's evidence column, cut to 120 characters; the row in `config/renames.tsv` has the rest.

| Old | New | Kind | Unit | Lane | Why |
|---|---|---|---|---|---|
| `func_003D3290` | `card_init` | function | game/game_3D3290 | read1 | loads MCMAN/MCSERV.IRX, mcInit, resets the manager; proposed memcard_init, card_ per the Naming system list |
| `func_003D3340` | `card_buffer_alloc` | function | game/game_3D3290 | read1 | allocates the 0x7940-byte file buffer D_0050A240 once |
| `func_003D3380` | `card_buffer_free` | function | game/game_3D3290 | read1 | frees D_0050A240 and clears it |
| `func_003D33C0` | `card_poll_sync` | function | game/game_3D3290 | read1 | mcSync(1) poll, maps libmc results to error codes; proposed memcard_poll_sync |
| `func_003D37F0` | `card_update` | function | game/game_3D3290 | read1 | runs one step of the head command per call; proposed memcard_update |
| `func_003D3A30` | `card_cmd_select_port` | function | game/game_3D3290 | read1 | command 0: port = argument |
| `func_003D3A70` | `card_cmd_clear_port` | function | game/game_3D3290 | read1 | command 1: port = -1 |
| `func_003D3A90` | `card_cmd_get_info` | function | game/game_3D3290 | read1 | command 2: mcGetInfo type/free/format |
| `func_003D3B40` | `card_cmd_format` | function | game/game_3D3290 | read1 | command 3: mcFormat |
| `func_003D3BD0` | `card_cmd_unformat` | function | game/game_3D3290 | read1 | command 4: mcUnformat |
| `func_003D3C80` | `card_cmd_write_save` | function | game/game_3D3290 | read1 | command 5: writes D_00509930 to /BASLUS-20940/BASLUS-20940 |
| `func_003D3E00` | `card_cmd_read_save` | function | game/game_3D3290 | read1 | command 6: reads and sum-checks /BASLUS-20940/BASLUS-20940 |
| `func_003D3FC0` | `card_cmd_create` | function | game/game_3D3290 | read1 | command 7: mkdir /BASLUS-20940, writes icon.sys and the three icon files |
| `func_003D4410` | `card_cmd_read_file` | function | game/game_3D3290 | read1 | command 8: reads and sum-checks file<arg/3> into D_0050A240 |
| `func_003D4610` | `card_cmd_write_file` | function | game/game_3D3290 | read1 | command 9: writes D_0050A240 to file<arg/3> |
| `func_003D4790` | `card_cmd_read_named` | function | game/game_3D3290 | read1 | command 10: reads the file named at manager 0x3C3 |
| `func_003D48A0` | `card_cmd_write_named` | function | game/game_3D3290 | read1 | command 11: writes the file named at manager 0x3C3 |
| `func_003D49B0` | `card_cmd_delete_file` | function | game/game_3D3290 | read1 | command 12: mcDelete file<arg/3> |
| `func_003D4AC0` | `card_save_reset` | function | game/game_3D3290 | read1 | resets the 27 save entries of D_00509930 and re-sums it |
| `func_003D4B70` | `card_save_time` | function | game/game_3D3290 | read1 | returns the clock D_00493380; func_002F3180 stores it at D_0048FF38 before saving |
| `func_003D4B80` | `card_sum_write` | function | game/game_3D3290 | read1 | writes the halfword sum and its complement; proposed memcard_sum_write |
| `func_003D4C70` | `card_play_time_reset` | function | game/game_3D3290 | read1 | zeroes battle state 0x182-0x185, the play-time clock func_002B6C80 advances |
| `func_003D4CA0` | `card_play_time_start` | function | game/game_3D3290 | read1 | 0x182 = 1 (running) unless 2 (full) |
| `func_003D4CD0` | `card_play_time_stop` | function | game/game_3D3290 | read1 | 0x182 = 0 unless 2 (full) |
| `func_003D4CF0` | `card_record_status` | function | game/game_3D3290 | read1 | stored in save entry byte 0x06 per record; always returns 1 |
| `func_003D4D00` | `card_queue` | function | game/game_3D3290 | read1 | appends (cmd, arg) to the 32-entry ring; proposed memcard_queue |
| `func_003D4DA0` | `card_is_idle` | function | game/game_3D3290 | read1 | queue empty or manager stopped; proposed memcard_is_idle |
| `func_003D4DD0` | `card_reset` | function | game/game_3D3290 | read1 | clears the queue, error and both retry counters |
| `func_003D4E10` | `card_sum_check` | function | game/game_3D3290 | read1 | 1 when the sum header matches; proposed memcard_sum_check |
| `func_003D4F10` | `card_queue_clear` | function | game/game_3D3290 | read1 | count, step, tail, head = 0; proposed memcard_queue_clear |
| `D_0050A250` | `g_card_manager` | data | data_46E620 | read1 | UnkCardManager: port, slot, state, error, command ring (handbook 3.13) |
| `D_0050A240` | `g_card_buffer` | data | data_46E620 | read1 | the 0x7940-byte UnkCardFile buffer of commands 8 and 9 |
| `D_00509930` | `g_save_image` | data | data_46E620 | read1 | UnkSave, the 0x908-byte BASLUS-20940 file of commands 5 and 6 |
| `D_00424E60` | `g_card_commands` | data | data_416C18 | read1 | the 13 command handlers func_003D37F0 calls by code |
| `D_00424E50` | `g_card_icon_names` | data | data_416C18 | read1 | the three icon file names copied into icon.sys and written by command 7 |
| `D_0050A480` | `g_card_icon_sys` | data | data_46E620 | read1 | the 0x3C4-byte sceMcIconSys ("PS2D") command 7 builds |
| `D_0050A8D0` | `g_card_icon_index` | data | data_46E620 | read1 | which of the three icon files command 7 is writing |
| `D_0050A8D8` | `g_card_icon_pack` | data | data_46E620 | read1 | the icon pack entry command 7 writes next |
| `D_00424E10` | `g_card_icon_bg_colors` | data | data_416C18 | read1 | copied to icon.sys bgCol (0x10, 16 words) |
| `D_0050A410` | `g_card_icon_light_dirs` | data | data_46E620 | read1 | copied to icon.sys lightDir (0x50, 12 floats) |
| `D_0050A440` | `g_card_icon_light_colors` | data | data_46E620 | read1 | copied to icon.sys lightCol (0x80, 12 floats) |
| `D_0050A470` | `g_card_icon_ambient` | data | data_46E620 | read1 | copied to icon.sys ambient (0xB0, 4 floats) |
| `UnkCardManager` | `CardManager` | type | - | read1 | include/game/cardman.h; the manager object at D_0050A250 |
| `UnkCardFile` | `CardFile` | type | - | read1 | include/game/cardman.h; checksum header and three battle-state records |
| `UnkSave` | `SaveImage` | type | - | read1 | include/game/cardman.h; the save file of commands 5 and 6 |
| `UnkSaveEntry` | `SaveEntry` | type | - | read1 | include/game/cardman.h; one 0x50-byte entry per card record |
| `UnkSaveSum` | `SaveChecksum` | type | - | read1 | include/game/cardman.h; halfword sum and complement |
| `func_003D4F40` | `particle_module_register` | function | game/game_3D4F40 | read1 | queues the three class registrations; proposed by game3 |
| `func_003D4F70` | `particle_module_init` | function | game/game_3D4F40 | read1 | one-time flag run by each registration; proposed by game3 |
| `func_003D4FA0` | `instantiateVtable__13ParticleArrayFv` | function | game/game_3D4F40 | read1 | new, delete, returns the vtable; Alchemy's own form (instantiateVtable__15igParticleArrayFv) |
| `func_003D5050` | `registerClass__13ParticleArrayFv` | function | game/game_3D4F40 | read1 | func_0015E780(func_003D5060), as registerClass__11igSceneInfoFv |
| `func_003D5060` | `arkRegister__13ParticleArrayFv` | function | game/game_3D4F40 | read1 | func_0015E830 with ParticleArray's meta, size and callbacks |
| `func_003D5190` | `getClassMeta__13ParticleArrayFv` | function | game/game_3D4F40 | read1 | returns _Meta, registering first |
| `func_003D51E0` | `arkRegisterFields__13ParticleArrayFv` | function | game/game_3D4F40 | read1 | field defaults _xImageCount, _yImageCount, _loopTime |
| `func_003D52B0` | `instantiateVtable__13ParticleTimerFv` | function | game/game_3D4F40 | read1 | vtable probe, passed to func_0015E830 |
| `func_003D5390` | `registerClass__13ParticleTimerFv` | function | game/game_3D4F40 | read1 | func_0015E780(func_003D53A0) |
| `func_003D53A0` | `arkRegister__13ParticleTimerFv` | function | game/game_3D4F40 | read1 | func_0015E830 with ParticleTimer's meta |
| `func_003D54D0` | `getClassMeta__13ParticleTimerFv` | function | game/game_3D4F40 | read1 | returns _Meta, registering first |
| `func_003D5520` | `arkRegisterFields__13ParticleTimerFv` | function | game/game_3D4F40 | read1 | field defaults _timeRunning, _timeBias, _time |
| `func_003D5760` | `instantiateVtable__12ParticleInfoFv` | function | game/game_3D4F40 | read1 | vtable probe, passed to func_0015E830 |
| `func_003D59E0` | `registerClass__12ParticleInfoFv` | function | game/game_3D4F40 | read1 | func_0015E780(func_003D59F0) |
| `func_003D59F0` | `arkRegister__12ParticleInfoFv` | function | game/game_3D4F40 | read1 | func_0015E830 with ParticleInfo's meta |
| `func_003D5B30` | `getClassMeta__12ParticleInfoFv` | function | game/game_3D4F40 | read1 | returns _Meta, registering first |
| `func_003D5B90` | `arkRegisterFields__12ParticleInfoFv` | function | game/game_3D4F40 | read1 | field defaults of the 17 ParticleInfo fields |
| `func_003D55E0` | `getMetaEnum_IG_PARTICLE_TIME_TYPE` | function | game/game_3D4F40 | read1 | config/alchemy_names.txt; the enum of ParticleInfo::_timeType |
| `func_003D5640` | `getMetaEnum_IG_PARTICLE_ALPHA_FUNCTION` | function | game/game_3D4F40 | read1 | config/alchemy_names.txt; ParticleInfo::_alphaFunction |
| `func_003D56A0` | `getMetaEnum_IG_PARTICLE_ALPHA_TYPE` | function | game/game_3D4F40 | read1 | config/alchemy_names.txt; ParticleInfo::_alphaType |
| `func_003D5700` | `getMetaEnum_IG_PARTICLE_EMITTER_TYPE` | function | game/game_3D4F40 | read1 | config/alchemy_names.txt; ParticleInfo::_shape |
| `func_003D6B00` | `actor_mask_cells` | function | game/game_3D6B00 | read1 | sets or clears the mask bits of actors on the listed board cells |
| `func_003D6D90` | `actor_mask_rect` | function | game/game_3D6B00 | read1 | sets or clears the mask bits of actors inside a cell rectangle (m2c draft) |
| `func_003D6FC0` | `actor_mask_sides` | function | game/game_3D6B00 | read1 | sets or clears the mask bits of actors whose side bit is given |
| `func_003D7090` | `sort_alloc` | function | game/game_3D6B00 | read1 | allocates D_0050AAD0's entry and order tables |
| `func_003D70F0` | `sort_add` | function | game/game_3D6B00 | read1 | appends (id, three keys) to D_0050AAD0 |
| `func_003D71A0` | `sort_run` | function | game/game_3D6B00 | read1 | exchange-sorts the order table by the three keys |
| `func_003D7310` | `sort_read_u8` | function | game/game_3D6B00 | read1 | writes the sorted ids as bytes |
| `func_003D7370` | `sort_read_u16` | function | game/game_3D6B00 | read1 | writes the sorted ids as halfwords |
| `func_003D73D0` | `sort_free` | function | game/game_3D6B00 | read1 | frees both tables |
| `func_003D7420` | `vec3_plane_distance` | function | game/game_3D6B00 | read1 | dot(n, a - b), handbook (game47) |
| `func_003D7660` | `snd_stream_init` | function | game/game_3D6B00 | read1 | proposed sound_stream_init, snd per the Naming system list |
| `func_003D7700` | `snd_stream_play` | function | game/game_3D6B00 | read1 | starts the transfer, sceSdRemote(1, 0x80E0, ...), input volume 0x7FFF; proposed sound_stream_play |
| `func_003D7770` | `snd_stream_stop` | function | game/game_3D6B00 | read1 | input volume 0, reads the play position back, resets; proposed sound_stream_stop |
| `func_003D7810` | `snd_stream_get_space` | function | game/game_3D6B00 | read1 | the free space to write next, up to two pieces |
| `func_003D78D0` | `snd_stream_commit` | function | game/game_3D6B00 | read1 | accounts for n bytes written |
| `func_003D7960` | `snd_stream_is_primed` | function | game/game_3D6B00 | read1 | 1 once the whole IOP buffer has been sent (iopSent >= iopSize) |
| `func_003D7980` | `snd_stream_update` | function | game/game_3D6B00 | read1 | sends the ring in 1 KB blocks; proposed sound_stream_update |
| `func_003D7B40` | `snd_stream_free_blocks` | function | game/game_3D6B00 | read1 | free 1 KB blocks behind the play position |
| `func_003D7C20` | `snd_stream_copy` | function | game/game_3D6B00 | read1 | copies the ring's two pieces to the IOP buffer's two pieces |
| `func_003D7D70` | `mem_copy_to_iop` | function | game/game_3D6B00 | read1 | sceSifSetDma one transfer and wait |
| `func_003D7DF0` | `snd_set_master_volume` | function | game/game_3D6B00 | read1 | sceSdRemote SetParam 0x0980/0x0A80 (MVOLL/MVOLR) on both cores |
| `func_003D7E60` | `snd_set_input_volume` | function | game/game_3D6B00 | read1 | sceSdRemote SetParam 0x0F80/0x1080 (BVOLL/BVOLR, sound data input) |
| `func_003D7EB0` | `stream_file_open` | function | game/game_3D6B00 | read1 | opens a cdrom0: stream or a host file; used by the movie opcode func_002BACC0; proposed sound_stream_open |
| `func_003D81B0` | `stream_file_close` | function | game/game_3D6B00 | read1 | closes it; proposed sound_stream_close |
| `func_003D8200` | `stream_file_read` | function | game/game_3D6B00 | read1 | reads from it; proposed sound_stream_read |
| `func_003D82B0` | `gfx_build_macroblock_upload` | function | game/game_3D6B00 | read1 | func_003D82D0 with 0x400 bytes (16 x 16 x 4) per block; the movie player calls it |
| `func_003D82D0` | `gfx_build_block_upload` | function | game/game_3D6B00 | read1 | DMA chain uploading 16 x 16 blocks to the GS |
| `func_003D8530` | `gfx_write_dma_tag` | function | game/game_3D6B00 | read1 | packs a DMA tag |
| `func_003D85A0` | `gfx_write_gif_tag` | function | game/game_3D6B00 | read1 | packs a GIF tag |
| `func_003D85F0` | `gfx_write_bitbltbuf` | function | game/game_3D6B00 | read1 | GS register 0x50 |
| `func_003D8650` | `gfx_write_trxpos` | function | game/game_3D6B00 | read1 | GS register 0x51 |
| `func_003D86B0` | `gfx_write_trxreg` | function | game/game_3D6B00 | read1 | GS register 0x52 |
| `func_003D8700` | `gfx_write_trxdir` | function | game/game_3D6B00 | read1 | GS register 0x53 |
| `func_003D8720` | `gfx_dma_start_gif` | function | game/game_3D6B00 | read1 | DMA channel 2 (GIF), chain mode |
| `D_0050AAD0` | `g_sort_table` | data | data_46E620 | read1 | the table func_003D7090-func_003D73D0 use |
| `D_0050AAE0` | `g_stream_file` | data | data_46E620 | read1 | the source func_003D7EB0 opens |
| `UnkSortEntry` | `SortEntry` | type | - | read1 | game_3D6B00.c; three keys and an id |
| `UnkSortTable` | `SortTable` | type | - | read1 | game_3D6B00.c; entries, order, count, capacity |
| `UnkSoundStream` | `SoundStream` | type | - | read1 | game_3D6B00.c; the 0x60-byte stream record |
| `UnkStreamSource` | `StreamFile` | type | - | read1 | game_3D6B00.c; disc stream or file |
| `UnkGsRegWrite` | `GsRegWrite` | type | - | read1 | game_3D6B00.c |
| `UnkGifTag` | `GifTag` | type | - | read1 | game_3D6B00.c |
| `UnkQword` | `Qword` | type | - | read1 | game_3D6B00.c |
| `UnkCdFile` | `CdFile` | type | - | read1 | game_3D6B00.c; sceCdlFILE layout |
| `UnkCdReadMode` | `CdReadMode` | type | - | read1 | game_3D6B00.c; sceCdRMode layout |
| `UnkSifDmaData` | `SifDmaData` | type | - | read1 | game_3D6B00.c; sceSifDmaData layout |
| `func_0030A050` | `battle_find_free_obj` | function | game/game_30A050 | read2 | first empty manager object slot 0x30-0x3E, 0xFF when none; game_2F8650 stores the id in a script variable |
| `func_0030A0A0` | `script_resolve_ref` | function | game/game_30A050 | read2 | game13's proposal: maps an object-reference byte, 0xF0-0xF7 through the script variables |
| `func_0030A170` | `script_set_ref` | function | game/game_30A050 | read2 | stores an object id 0x30-0x3F in script variable 0xF0-0xF7 |
| `func_0030A220` | `msg_buf_init` | function | game/game_30A050 | read2 | constructor of the 0x1210-byte byte stream (clears it); game13 text_buf_init with the msg prefix |
| `func_0030A250` | `msg_buf_delete` | function | game/game_30A050 | read2 | deleting destructor of the byte stream |
| `func_0030A2A0` | `msg_buf_clear` | function | game/game_30A050 | read2 | zeroes the data and both positions |
| `func_0030A2E0` | `msg_buf_put_u16` | function | game/game_30A050 | read2 | appends two bytes low first; game14 textbuf_put_u16 with the msg prefix |
| `func_0030A320` | `msg_buf_put_u32` | function | game/game_30A050 | read2 | appends four bytes low first; game14 textbuf_put_u32 with the msg prefix |
| `func_0030A380` | `msg_buf_put_number` | function | game/game_30A050 | read2 | decimal digits as glyphs base + digit, width and padding in flags; game14 textbuf_put_number |
| `func_0030A570` | `msg_buf_put_number_marked` | function | game/game_30A050 | read2 | func_0030A380 with a 16-bit code after the first digit |
| `func_0030A800` | `msg_buf_put_digits` | function | game/game_30A050 | read2 | func_0030A380 with digit bytes 1-10 (no 0 byte); game6 packet_put_digits with the msg prefix |
| `func_0030A9E0` | `msg_buf_put_digits_marked` | function | game/game_30A050 | read2 | func_0030A570 with digit bytes 1-10 |
| `func_0030B240` | `msg_buf_get_u16` | function | game/game_30A050 | read2 | reads two bytes low first at the read position; game14 textbuf_get_u16 |
| `func_0030B790` | `msg_buf_put_text` | function | game/game_30A050 | read2 | compiles message bytes and appends the line; game6 packet_put_text with the msg prefix |
| `func_0030B830` | `msg_buf_put_msg` | function | game/game_30A050 | read2 | appends message n of a group (func_0030BEF0), compiled |
| `func_0030B8F0` | `msg_buf_put_pos` | function | game/game_30A050 | read2 | appends code 0x11 with two s16 coordinates |
| `func_0030B980` | `msg_buf_put_style` | function | game/game_30A050 | read2 | appends code 0x18, a mask of the fields set and their values |
| `func_0030BB00` | `msg_buf_put_end` | function | game/game_30A050 | read2 | appends the end code 0x1F; game14 textbuf_put_end |
| `func_0030BB20` | `msg_buf_skip_msg` | function | game/game_30A050 | read2 | steps the read position over one compiled message, returns where it started |
| `func_0030BBE0` | `msg_table_init` | function | game/game_30A050 | read2 | constructor of the battle manager's 0x430C-byte message table |
| `func_0030BC60` | `msg_table_delete` | function | game/game_30A050 | read2 | deleting destructor: frees the groups, the windows and the work buffer |
| `func_0030BD40` | `msg_window_create` | function | game/game_30A050 | read2 | replaces window i of the message table with a new one; game14 msgtable_window_create |
| `func_0030BDC0` | `msg_window_remove` | function | game/game_30A050 | read2 | deletes window i of the message table and clears its slot |
| `func_0030BE00` | `msg_group_load` | function | game/game_30A050 | read2 | copies a message group into pool memory, returns whether it got some |
| `func_0030BEA0` | `msg_group_free` | function | game/game_30A050 | read2 | frees a message group and clears its slot |
| `func_0030BEF0` | `msg_get` | function | game/game_30A050 | read2 | game14's proposal: message n of a group through its offset table, size to n + 1 |
| `func_0030C3B0` | `msg_windows_update` | function | game/game_30A050 | read2 | calls func_0030CC60 on every window of the table |
| `func_0030C410` | `msg_window_init` | function | game/game_30A050 | read2 | constructor of the 0x1A64-byte text window; game6 font_init disagrees: it builds a whole window (two lines, stream ... |
| `func_0030C4F0` | `msg_window_delete` | function | game/game_30A050 | read2 | deleting destructor of the text window; game6 font_delete |
| `func_0030C580` | `msg_window_reset` | function | game/game_30A050 | read2 | clears both lines, the drawing position and the glyphs |
| `func_0030C5D0` | `msg_window_set_text` | function | game/game_30A050 | read2 | compiles a text (NULL keeps the current one) and lays it out; game14 textwin_layout |
| `func_0030C740` | `msg_is_end` | function | game/game_30A050 | read2 | byte is the end code 0x1F |
| `func_0030CC60` | `msg_window_update` | function | game/game_30A050 | read2 | per-frame window step, called for every window by func_0030C3B0 |
| `func_0030E880` | `msg_window_at_line_end` | function | game/game_30A050 | read2 | next laid-out code is 0x1F or 0x1E |
| `func_0030E8B0` | `msg_window_wait_page` | function | game/game_30A050 | read2 | returns 1 when the player leaves the finished page (buttons 0x800/0x4000, skip options) |
| `func_0030EBA0` | `msg_line_width` | function | game/game_30A050 | read2 | width of one line of text, returns the end through a pointer; game6 font_text_width |
| `func_0030EFB0` | `msg_text_width` | function | game/game_30A050 | read2 | widest of the lines up to 0, 0x1E or 0x1F (func_0030EBA0 each) |
| `func_0030F440` | `msg_line_length` | function | game/game_30A050 | read2 | byte length of a laid-out line up to its end code |
| `func_0030F5A0` | `msg_window_center_x` | function | game/game_30A050 | read2 | ((size - extent) >> 1 << 8) / scale on the x axis |
| `func_0030F600` | `msg_window_center_y` | function | game/game_30A050 | read2 | the same on y; func_0030C5D0 uses it with window flag 8 |
| `func_0030F660` | `msg_window_resize` | function | game/game_30A050 | read2 | stores the size, builds a glyph set twice as wide, lays the text out again |
| `func_0030F6E0` | `msg_line_init` | function | game/game_30A050 | read2 | constructor of the 0x404-byte line (clears it) |
| `func_0030F720` | `msg_line_delete` | function | game/game_30A050 | read2 | deleting destructor of the line |
| `func_0030F770` | `msg_line_clear` | function | game/game_30A050 | read2 | zeroes the data, start and end |
| `func_0030F7B0` | `msg_line_compile` | function | game/game_30A050 | read2 | compiles message bytes into a line, returns the length; game14 textline_compile |
| `func_0030FB00` | `msg_line_layout` | function | game/game_30A050 | read2 | writes the laid-out form of a compiled line into a window's second line |
| `func_00310DB0` | `msg_glyphs_init` | function | game/game_30A050 | read2 | constructor of the 0x4C-byte glyph set: a q_ image of glyph records in pool memory |
| `func_00311340` | `msg_glyphs_delete` | function | game/game_30A050 | read2 | deleting destructor of the glyph set |
| `func_00311C20` | `msg_glyphs_add_unit` | function | game/game_30A050 | read2 | makes a 2D-layer unit for a glyph and adds it to the set's list; game14 glyphset_unit_create |
| `func_00311D40` | `msg_glyphs_clear` | function | game/game_30A050 | read2 | clears the records and frees the units |
| `func_00311E40` | `msg_glyphs_show` | function | game/game_30A050 | read2 | shows or hides every unit of the set |
| `func_00311EB0` | `msg_glyph_place` | function | game/game_30A050 | read2 | sets a glyph unit's position animation from x, y |
| `func_003120B0` | `msg_window_place_glyphs` | function | game/game_30A050 | read2 | places every glyph unit of the window's set at its x - 12, y - 13 |
| `UnkTextLine` | `MsgLine` | type | - | read2 | a compiled or laid-out message line, 0x404 bytes |
| `UnkTextBuf` | `MsgBuf` | type | - | read2 | the message byte stream with read and write positions; also carries game_341B00's packets |
| `UnkTextWindow` | `MsgWindow` | type | - | read2 | a text window of the message table, 0x1A64 bytes |
| `UnkGlyphSet` | `GlyphSet` | type | - | read2 | the glyph image and layer units of a text window |
| `UnkGlyphList` | `GlyphUnitList` | type | - | read2 | list of the 2D-layer unit indexes of a glyph set |
| `UnkGlyphNode` | `GlyphUnitNode` | type | - | read2 | node of GlyphUnitList: a unit index |
| `UnkMsgTable` | `MsgTable` | type | - | read2 | the battle manager's 64 message groups and 64 windows |
| `UnkMsgInfo` | `MsgGroupInfo` | type | - | read2 | the 4-byte value kept per message group |
| `func_0030C750` | `msg_window_draw_glyphs` | function | game/game_30A050 | read2 | one func_003113E0 call per glyph code of the laid-out line, width from the glyph width table |
| `func_003113E0` | `msg_glyphs_add_glyph` | function | game/game_30A050 | read2 | unpacks one 24x26 2-bit glyph of the font buffer into the next record of the set |
| `D_00416780` | `g_font_pixel_unpack` | data | data_3FE1E4 | read2 | func_003113E0 indexes it by each font byte; its four nibbles give four 2-bit pixels |
| `func_0030BFD0` | `msg_table_scale_glyphs` | function | game/game_30A050 | read2 | fills the two glyph size tables at 0x30C from base tables times the window scale >> 8 |
| `func_0030F040` | `msg_text_height` | function | game/game_30A050 | read2 | sums the height of entry 0x1D times each line's largest glyph scale; func_0030F600 centres with it |
| `D_0046EA80` | `g_use_scratchpad_for_traversal` | data | data_46E620 | tagref1 | registry flag "useScratchPadForTraversal" (0x22E9B0 registers it); apply__11igTraversalFP6igNode switches $sp to the ... |
| `D_00474000` | `g_traversal_depth` | data | data_46E620 | tagref1 | apply increments it around the traversal; the scratchpad stack is entered at 0 and left when it returns to 0 |
| `D_00474008` | `g_traversal_saved_sp` | data | data_46E620 | tagref1 | apply stores $sp there (sd) before moving it to 0x70003FE0 and reloads it (ld) after the outermost traversal |
| `D_00474010` | `g_traversal_node` | data | data_46E620 | tagref1 | apply stores its node there and passes it to vfunc54, func_0022EA60 and vfunc58 on the scratchpad path |
| `D_0048FD40` | `g_script_data` | data | data_46E620 | game1 | Script bytecode pointer: every opcode reads `D_0048FD40[D_0048FD9C]` (`func_0038B460`, `func_003A7320`) |
| `D_0048FD9C` | `g_script_pos` | data | data_46E620 | game1 | Script read offset, advanced by every opcode handler |
| `D_0048FDE4` | `g_game_flags` | data | data_46E620 | game1 | 0x9A-byte bitset set, cleared and toggled by `func_003187D0`, `func_00318810`, `func_00318850` |
| `D_00441978` | `g_bit_masks` | data | data_43DB24 | game1 | Bytes 1, 2, 4 ... 0x80 indexed by `flag & 7` |
| `func_003187D0` | `flag_set` | function | game/game_317E20 | game1 | `g_game_flags[flag >> 3] \|= mask` |
| `func_00318810` | `flag_clear` | function | game/game_317E20 | game1 | `g_game_flags[flag >> 3] &= ~mask` |
| `func_00318850` | `flag_toggle` | function | game/game_317E20 | game1 | `g_game_flags[flag >> 3] ^= mask` |
| `func_003A7320` | `script_op_jump` | function | game/game_3A63C0 | game1 | Adds a signed 16-bit operand to the script offset |
| `D_00440CD8` | `g_value_type_sizes` | data | data_43DB24 | game1 | Size per value type, read by `func_002B4DA0`'s default case |
| `func_002B4DA0` | `value_read` | function | game/game_2B2C00 | game1 | Reads a typed value into an int, copies the wide types whole |
| `func_002B61D0` | `anim_value_start` | function | game/game_2B2C00 | game1 | Animates the value at arg 0 towards `*arg1` with a value type |
| `func_002B5EE0` | `anim_find_in_range` | function | game/game_2B2C00 | game1 | Looks for an active animation whose target address is in [start, end) |
| `func_002A8D70` | `math_sin_deg` | function | game/game_2A7270 | game1 | `func_001DA850(deg * pi/180)`; the callee is probably sine |
| `func_002A8D90` | `math_cos_deg` | function | game/game_2A7270 | game1 | `func_001DA430(deg * pi/180)`; the callee is probably cosine |
| `func_002A8DB0` | `vec3_set` | function | game/game_2A7270 | game1 | Stores three floats and returns the vector |
| `func_002A8DE0` | `vec4_set` | function | game/game_2A7270 | game1 | Stores four floats and returns the vector (twin `func_002B12D0`) |
| `func_002A8AA0` | `ref_assign` | function | game/game_2A7270 | game1 | Smart pointer assignment: counts the new object, releases the old |
| `func_0015F5D0` | `ig_object_release` | function | alchemy/alchemy_1169E0 | game1 | Called when an Alchemy object's 23-bit reference count reaches 0 |
| `func_00160B00` | `ig_object_is_of_type` | function | alchemy/alchemy_1169E0 | game1 | `(object, meta)` test before returning the object (`func_00317430`) |
| `func_0014F420` | `operator_new` | function | alchemy/alchemy_1169E0 | game1 | Allocation before every constructor call (`func_00305A30`, `func_00305AD0`) |
| `func_002B76A0` | `next_power_of_two` | function | game/game_2B2C00 | game1 | `p = 1; while (p < n) p <<= 1;` |
| `func_002AF930` | `entry_find_free_id` | function | game/game_2AB7A0 | game1 | First id in 0xE000..0xEFFF that no entry uses |
| `func_002AF500` | `fader_update` | function | game/game_2AB7A0 | game2 | Updates the ring of fading entry copies (handbook 3.5) |
| `D_004877F8` | `g_camera` | data | data_46E620 | game4 | Object whose state handler at 0x170 `func_0036DCC0` sets; handlers ease its position at 0x74 |
| `func_0036DCC0` | `camera_set_state` | function | game/game_36DCC0 | game4 | Mode 0-5 at 0x148 or a state handler at 0x170 by state number |
| `func_0036E150` | `camera_debug_update` | function | game/game_36DCC0 | game4 | Moves and turns the camera on held pad buttons `D_00486650`, wraps angles to [-pi, pi] |
| `D_00486650` | `g_pad_held` | data | data_46E620 | game4 | Tested against PS2 pad bits (0x10 up ... 0x8000 square) by `func_0036E150` |
| `func_0036F660` | `key_store_slot` | function | game/game_36EB00 | game4 | Stores a key's data in slot 0-7 of its target or of `D_00503A40`, else `func_003B9450` |
| `func_003D4F40` | `particle_module_register` | function | game/game_3D4F40 | game3 | Queues the three particle class registrations with `func_0015E780` |
| `func_003D4F70` | `particle_module_init` | function | game/game_3D4F40 | game3 | Guarded one-time flag, called first by each registration |
| `func_00349E60` | `packet_put_box` | function | game/game_341B00 | game6 | Handbook 3.10: a 16-pixel-cornered box from x, y, w, h |
| `D_004FDFD0` | `g_battle_mgr` | data | data_46E620 | game6 | Handbook 3.10 (also `func_00305A30` recreates it) |
| `D_004FEA30` | `g_board_actors` | data | data_46E620 | game5 | 32 actors of 0x240 bytes, initialised by `func_0032D1A0`, spawned by `func_0032D420` |
| `func_0032B1C0` | `actor_effect_add` | function | game/game_32B1C0 | game5 | Fills a free effect slot (0x218) with `func_0033ADA0`'s object for an id from the actor's tables |
| `func_0032B350` | `actor_effect_remove` | function | game/game_32B1C0 | game5 | Finds the slot holding the id, hands it to `func_0033AEB0` and clears it |
| `func_0032D1A0` | `actors_init` | function | game/game_32B1C0 | game5 | Clears the actor block and resets all 32 actors |
| `func_0032D2F0` | `actor_reset` | function | game/game_32B1C0 | game5 | `memset` of one actor, ids to 0xFF, its info record from `D_0048FDE0 + 0x3A0` |
| `func_0032D420` | `actor_spawn` | function | game/game_32B1C0 | game5 | Takes slot `n` or the first free, binds it to a stage entry and side, returns the slot |
| `func_0032DE30` | `actor_remove` | function | game/game_32B1C0 | game5 | Clears flag 1 and releases the entry, the four objects, every id and the handle |
| `func_0032DAA0` | `actor_facing_snap` | function | game/game_32B1C0 | game5 | Returns 0, pi/2, -pi/2 or pi for the quadrant of the actor's y angle |
| `func_0032E030` | `actor_find_free` | function | game/game_32B1C0 | game5 | First actor from `start` without flag 1, else -1 |
| `func_0032E090` | `actor_find_by_owner` | function | game/game_32B1C0 | game5 | First active actor from `start` whose owner (0x76) matches, else -1 |
| `func_0032E310` | `actor_resolve_code` | function | game/game_32B1C0 | game5 | Maps a script actor code to a slot (direct, by owner, or a special) |
| `func_0032E440` | `actors_update` | function | game/game_32B1C0 | game5 | Bob/rise update, then per active actor the transform copy and the two update calls |
| `func_0032E790` | `refarray_clear` | function | game/game_32E630 | game5 | Releases every element, frees the data, releases the owner |
| `func_0032E8A0` | `refarray_set` | function | game/game_32E630 | game5 | Grows the array in steps of 4 and stores a counted reference |
| `func_0032F440` | `track_set_frame` | function | game/game_32E630 | game5 | Time = frames x 1,000,000,000 / 60 (vtable slot 0x10 of all three track classes) |
| `func_00331920` | `track_pause` | function | game/game_32E630 | game5 | Sets flag 8 (vtable 0x28 of `D_0046E270`) |
| `func_00331930` | `track_resume` | function | game/game_32E630 | game5 | Rebases the time on `D_00493380`, hands it to the target, clears flag 8 |
| `func_00332E20` | `clip_tick` | function | game/game_32E630 | game5 | Counts the wait at 0x28 down; at zero sets the finished flag 0x800 |
| `func_00332E60` | `clip_release` | function | game/game_32E630 | game5 | Unless waiting or locked, drops every reference and deletes the array |
| `func_00336060` | `scene_unlink` | function | game/game_32E630 | game5 | Takes the object out of its list at 0x124/0x128 |
| `func_002B1F70` | `iop_load_module` | function | game/game_2AFC10 | game7 | Retries `SifLoadModule(path, strlen(args), args)` until it succeeds |
| `func_003C6EB0` | `board_square_colour` | function | game/game_3BC880 | game7 | 1 or -1 in a checkerboard over x 1-9, y 4-13; 0 off the board |
| `D_005033A0` | `g_board` | data | data_46E620 | game9 | the board object: recreated by `func_0035A5E0`, used by every function of `game_35A5E0` |
| `D_004869B0` | `g_stage` | data | data_46E620 | game8 | The stage object (0x7634 bytes) that `func_002AB7A0` creates and `func_002AB860` deletes: 320 clips, 256 entries, 256 ... |
| `D_004869D0` | `g_memory_files` | data | data_46E620 | game8 | 32 slots of 0x30 bytes: name, data, file, saved `igFile` proxy, loaded bit (`func_002AC070`, `func_002AC200` ... |
| `func_002AB7A0` | `game_objects_create` | function | game/game_2AB7A0 | game8 | Creates the stage, the camera nodes `D_004877F0` and the object `D_004869B8`, then selects camera node 0 |
| `func_002AB860` | `game_objects_delete` | function | game/game_2AB7A0 | game8 | Deletes the three objects `func_002AB7A0` creates |
| `func_002AB8E0` | `memfile_get_meta` | function | game/game_2AB7A0 | game8 | Returns `igMemoryFile`'s meta (`D_0046FAF8`); installed as `igFile`'s abstract proxy by `func_002AC070` |
| `func_002ABFC0` | `stage_find_entry` | function | game/game_2AB7A0 | game8 | Slot of an entry pointer in the stage, or -1 |
| `func_002AC000` | `stage_find_id` | function | game/game_2AB7A0 | game8 | First slot from `start` whose entry has the `u16` id, or -1 |
| `func_002AC070` | `memfile_add` | function | game/game_2AB7A0 | game8 | Registers a memory file (name, data, size) through `func_00151B50` and opens it |
| `func_002AC200` | `memfile_free` | function | game/game_2AB7A0 | game8 | Frees the memory file of a name |
| `func_002AC2E0` | `memfile_close` | function | game/game_2AB7A0 | game8 | Closes a memory file, restores `igFile`'s proxy |
| `func_002AC3B0` | `stage_update` | function | game/game_2AB7A0 | game8 | Per-frame stage update (clips, entries, faders, links, waiting entries) |
| `func_002AC6D0` | `stage_find_clip` | function | game/game_2AB7A0 | game8 | Clip owned by an id that is in use and free to start, or 320 |
| `func_002AC7A0` | `stage_start_clip` | function | game/game_2AB7A0 | game8 | Gets a clip for an owner and queues its load (up to 4) |
| `func_002ACCB0` | `stage_load_queued_clip` | function | game/game_2AB7A0 | game8 | Two-step load of the first queued clip |
| `func_002ACDF0` | `stage_entry_create` | function | game/game_2AB7A0 | game8 | Creates a stage entry with a clip for an owner |
| `func_002ADB90` | `stage_entry_remove` | function | game/game_2AB7A0 | game8 | Removes an entry and leaves a link that plays its clip out |
| `func_002ADCC0` | `stage_entry_stop` | function | game/game_2AB7A0 | game8 | Sets the stop flag and finishes the clip at its next wait |
| `func_002ADF00` | `stage_entry_create_parts` | function | game/game_2AB7A0 | game8 | One entry per part of a packed clip set, chained to the first |
| `func_002AE340` | `stage_entry_stop_chain` | function | game/game_2AB7A0 | game8 | Stops an entry and the entries chained after it |
| `func_002AE5A0` | `pose_follow` | function | game/game_2AB7A0 | game8 | Copies a leader entry's pose (the follow callback at 0x118) |
| `func_002AE6C0` | `stage_clips_loading` | function | game/game_2AB7A0 | game8 | 1 while a clip in use has flag 4 |
| `func_002AEBA0` | `entry_place_at_camera` | function | game/game_2AB7A0 | game8 | Puts an entry in front of the camera with byte offsets and a scale |
| `func_002AEF30` | `entry_face_camera` | function | game/game_2AB7A0 | game8 | Turns an entry to face the camera |
| `func_002AF270` | `fader_construct` | function | game/game_2AB7A0 | game8 | `UnkFader`'s constructor |
| `func_002AF2D0` | `fader_delete` | function | game/game_2AB7A0 | game8 | `UnkFader`'s deleting destructor; stops the live copies |
| `func_002AF410` | `fader_spawn` | function | game/game_2AB7A0 | game8 | Makes one fading copy of the fader's target entry |
| `func_0031F830` | `colornode_get_color` | function | game/game_31DE60 | game10 | Copies a node's RGBA scaled by its ancestors' |
| `D_00486518` | `g_scene` | data | data_46E620 | game10 | The scene renderer object (renderer 0x94, draw lists, lights at 0x18478) |
| `func_00320640` | `scene_lights_reset` | function | game/game_31DE60 | game10 | Clears the light set and sets up the full-screen light 7 |
| `func_00322640` | `scene_add_quad` | function | game/game_31DE60 | game10 | Takes a draw command and four vertices, queues it on a list |
| `func_00322090` | `scene_draw_light_lists` | function | game/game_31DE60 | game10 | Draws the commands of one light (or all, then swaps the vertex buffers) |
| `func_0031FDC0` | `scene_draw_command` | function | game/game_31DE60 | game10 | Applies a command's blend, texture and draws its primitives |
| `func_00322760` | `scene_new_vertex_array` | function | game/game_31DE60 | game10 | `igVertexArray::instantiateFromPool` with a format from four flag bits |
| `func_00322BC0` | `sprite_set_size` | function | game/game_31DE60 | game10 | Corners, centre and power-of-two texture size from a width and height |
| `D_004FE0B8` | `g_pool_set` | data | data_46E620 | game11 | Four memory pools and a default; `func_003196A0` makes one current (`D_00470A98`) |
| `D_00470A98` | `g_current_mem_pool` | data | data_46E620 | game11 | Printed as `currentMemPool` by `func_00318DD0`; set by `func_003196A0` |
| `D_00470AA0` | `g_default_mem_pool` | data | data_46E620 | game11 | Printed as `defaultMemPool` by `func_00318DD0`; stored as the pool set's default by `func_00318E30` |
| `func_00319A60` | `image_load` | function | game/game_317E20 | game11 | Dispatches on `q_`/`Q_`, `BM` and PNG magic to the loaders |
| `func_0031A830` | `image_load_bmp` | function | game/game_317E20 | game11 | Called for the `BM` magic |
| `func_003182B0` | `scene_prefix_textures` | function | game/game_317E20 | game11 | Its warning string `>> prefixTextures : warning : igSceneInfo is NULL` |
| `D_005097B0` | `g_battle_ai` | data | data_46E620 | game12 | The AI state `func_003C1000` passes to every handler as the first argument |
| `D_00424BD0` | `g_ai_value_funcs` | data | data_416C18 | game12 | 64 handlers `(ai, actor)` returning a halfword value |
| `D_00424CD0` | `g_ai_score_funcs` | data | data_416C18 | game12 | 64 handlers `(ai, actor, rank, value)` returning a halfword score |
| `func_003C1000` | `ai_eval_criterion` | function | game/game_3BC880 | game12 | Calls `D_00424BD0[k]` for every actor, then `D_00424CD0[k]` with each actor's rank; `(ai, k, flags)` |
| `func_003C39D0` | `ai_reset` | function | game/game_3BC880 | game12 | Clears the per-actor values and scores, fills the summary halfwords at 0x2FC4-0x2FCC |
| `func_003C3C10` | `ai_weigh_criteria` | function | game/game_3BC880 | game12 | `func_003C1000(ai, k, w)` for criteria 0-15, then clears the scores the actors' settings rule out |
| `D_0048FD98` | `g_script_timer` | data | data_46E620 | game13 | `f32` set, tested and randomised by `func_002FB390`-`func_002FB520` |
| `D_004935B0` | `g_script_vars` | data | data_46E620 | game13 | `s32 *` script variables (`func_002FAE70`) |
| `D_00493370` | `g_script_options` | data | data_46E620 | game13 | Bit fields that skip waits and message text (handbook 3.1) |
| `func_002B75F0` | `rand_n` | function | game/game_2B2C00 | game13 | Random number below its argument (`func_002FB520`) |
| `func_003153E0` | `vtxwriter_lock` | function | game/game_312140 | game14 | Locks a vertex array's position, colour and uv streams (slot 0x64) and keeps pointers and strides |
| `func_003155B0` | `vtxwriter_put_quad` | function | game/game_312140 | game14 | Writes four positions, colours and uvs through the locked streams |
| `func_00315520` | `vtxwriter_unlock` | function | game/game_312140 | game14 | Unlocks the streams (slot 0x68) |
| `func_00316540` | `geomattr_create` | function | game/game_312140 | game14 | `igGeometryAttr::instantiateFromPool` plus the vertex format from four flag bits |
| `func_00316080` | `attrlist_remove_type` | function | game/game_312140 | game14 | Removes the first attribute whose `getMeta()` is the given meta |
| `func_00316140` | `attrlist_find_type` | function | game/game_312140 | game14 | Returns the first attribute whose `getMeta()` is the given meta |
| `D_0048FD94` | `g_script_wait` | data | data_46E620 | game15 | `f32` wait timer of the timed-wait opcodes, counted down by `D_0049339C` (`func_002DFBE0`, `func_002DFDE0` ... |
| `D_0049339C` | `g_frame_time` | data | data_46E620 | game15 | `f32` subtracted from every timer each frame (`func_002DFDE0`, `func_002FB3E0`) |
| `D_00486810` | `g_pad` | data | data_46E620 | game15 | Pad state pointer: buttons held at 0x100, pressed at 0x102 (`func_002DFD00`, `func_002DFD70`, `func_002DFED0`) |
| `D_0048FF2F` | `g_battle_turn` | data | data_46E620 | game15 | Turn number: cleared by `func_002E0110`, counted up to 99 by `func_002E0230`, compared by ... |
| `D_0048FF30` | `g_battle_player` | data | data_46E620 | game15 | Current player: cleared by `func_002E0110`, incremented by `func_002E02F0`, indexes the 0x54-byte player records ... |
| `D_004FE148` | `g_attack_flags` | data | data_46E620 | game15 | Attack state bits (bits 1, 2, 3-4, 5-6, 7) set by `func_002E1080`, `func_002E1280`, tested by `func_002E1370` ... |
| `D_0050323B` | `g_current_actor` | data | data_46E620 | game15 | The actor the opcodes act on: set from `D_004FE966` by `func_002E0630`, used by `func_002E0930`-`func_002E0C10` |
| `func_002E0110` | `battle_script_begin` | function | game/game_2DF9B0 | game15 | Clears the turn, the player, game flags 0x452, 0x180-0x1FF, 0x43E and the battle records |
| `func_002E0230` | `battle_script_end_turn` | function | game/game_2DF9B0 | game15 | Counts every actor's 0x1F5 down and the turn up (to 99) |
| `func_002E1080` | `battle_script_attack` | function | game/game_2DF9B0 | game15 | Sets attacker, target and attack id and starts the side states (`func_0032C250`, `func_0032C290`) |
| `D_0048FDE0` | `g_battle_state` | data | data_46E620 | types3 | `UnkBattleState`: game flags from 0x04, the actors' card records from 0x3A0, the player records from 0x8C8, the AI ... |
| `func_00305E80` | `battle_mgr_get_panel` | function | game/game_300F70 | types3 | Returns the text panel (`UnkBattlePanel`, the 0x1A64-byte text window) for an object of the manager (`func_00341E40` ... |
| `func_002DE5B0` | `script_jump_table` | function | game/game_2D9980 | game16 | Called with an entry index and the opcode's length by every table jump (`func_002F5FA0(value - low, 7)` ... |
| `D_0049C02A` | `g_sound_channels` | data | data_46E620 | game16 | Five `u16` sound ids, bit 15 a streamed sound (`func_002F7D60`, `func_002F7E50`, `func_002F8020`) |
| `D_0048FF40` | `g_current_song` | data | data_46E620 | game16 | the group in the high byte and the song in the low byte, stored when a song starts (`func_002F6E00`, `func_002F82B0`) |
| `func_002F59A0` | `script_op_var_arith` | function | game/game_2F5850 | game16 | Adds, subtracts, multiplies, divides or masks a script variable by an operand (operation byte `D_0048FDA3`) |
| `func_002F5D50` | `script_op_var_compare` | function | game/game_2F5850 | game16 | Compares a script variable with an operand and jumps on a match |
| `func_002F6060` | `script_op_var_random` | function | game/game_2F5850 | game16 | Sets a variable to `lo + func_002B75F0(hi - lo + 1)` |
| `func_002CFE70` | `script_op_count_actors` | function | game/game_2CF6A0 | game16 | Counts the live actors of owners 0-2 and jumps when owner op[0] has at most op[1] |
| `D_004877F0` | `g_camera_nodes` | data | data_46E620 | types4 | Six camera nodes and the current one's number at 0x18 (`UnkCamSlots`; `func_002AB7A0` makes it, `func_002B4AB0` returns ... |
| `D_00492640` | `g_settings` | data | data_46E620 | types4 | Settings bits: bit 0 the stereo bit of sound command 0x15, bit 1 the voice opcodes' switch (`func_002F80B0` ... |
| `func_002B4960` | `camera_nodes_init` | function | game/game_2B2C00 | types4 | Clears the six node slots and sets the current number to 0xFFFF |
| `func_002B4AB0` | `camera_nodes_get` | function | game/game_2B2C00 | types4 | Returns node `index` of the six, NULL from 6 |
| `func_002B4B50` | `camera_nodes_find` | function | game/game_2B2C00 | types4 | Returns the slot holding a node, or -1 |
| `func_002B79E0` | `heap_alloc` | function | game/game_2B7750 | game17 | Takes an aligned block from the table of 8-byte blocks; errors in `D_0048FD30` (draft) |
| `func_002B7E00` | `heap_free` | function | game/game_2B7750 | game17 | Clears a block found by address (draft) |
| `func_002BFB00` | `script_op_camera_restore` | function | game/game_2BFB00 | game17 | Restores the saved state at 0x234, whole or by bits |
| `func_002C07A0` | `script_op_camera_set_on_node` | function | game/game_2BFB00 | game17 | Selects a node for one call to `func_002B30C0`, then goes back |
| `func_002E2FE0` | `script_op_attack_setup` | function | game/game_2E2C60 | game19 | Fills the attacker and target globals and the attack flags |
| `func_002E31B0` | `script_op_attack_select` | function | game/game_2E2C60 | game19 | Sets or swaps attacker and target |
| `func_002E6470` | `script_op_ai_reset` | function | game/game_2E2C60 | game19 | Resets every actor's AI settings and the order list |
| `func_002E6FD0` | `script_op_ai_add_order` | function | game/game_2E2C60 | game19 | Appends an 8-byte order to `D_005097C0` |
| `func_002E7950` | `script_op_ai_list_add` | function | game/game_2E2C60 | game19 | Adds to an actor's order lists |
| `func_002CE010` | `script_op_board_apply_size` | function | game/game_2CB350 | game19b | Applies the current grid's colours and floats to the board's object |
| `func_002CD190` | `script_op_board_new_ref` | function | game/game_2CB350 | game19b | Makes the board's reference at 0xB8 again from an actor's attack |
| `func_002CE5B0` | `script_op_actor_add` | function | game/game_2CB350 | game19b | Adds an actor at a new stage entry and waits for it to load |
| `func_002CECB0` | `script_op_actor_state` | function | game/game_2CB350 | game19b | Sets an actor's state and pose from an operand mask |
| `func_002BFA10` | `script_op_cam_save` | function | game/game_2BB7A0 | game20 | Saves parts of the camera pose by a bit mask |
| `func_003AE470` | `script_op_panel_call` | function | game/game_3AC190 | game20 | Runs the current panel item's script as a subroutine |
| `func_003AFAF0` | `script_op_cam_restore` | function | game/game_3AC190 | game20 | Restores the saved camera over 12 frames |
| `D_005051D0` | `g_chance` | data | data_46E620 | game21 | Two seven-bit chances with a failure bit (`func_0037D650`) |
| `D_004906D0` | `g_money` | data | data_46E620 | game21 | The player's money, capped at 99999 (`func_003B2DF0`); part of the battle state's records |
| `func_00352EF0` | `textbuf_put_digits5` | function | game/game_34A070 | game22 | Puts a value up to 99999 as five digit glyphs (9 + digit), blanks 0xF0 in front |
| `func_00357130` | `shop_put_cursor` | function | game/game_353BD0 | game22 | Puts the two cursor glyph pairs of a menu row, from the selections at `D_004934E5`-`D_004934E8` |
| `func_003572C0` | `shop_put_arrows` | function | game/game_353BD0 | game22 | Puts the up/down arrows of a number being edited, by its limits |
| `D_00424258` | `g_element_glyph` | data | data_416C18 | game22 | Glyph per element or colour index: read per `unk136` of the actors and per player |
| `D_00421610` | `g_tile_set_first` | data | data_416C18 | game23 | First tile number per tile set; `tileIndex` adds the low byte of a cell id (`func_0036A5B0`) |
| `D_00421630` | `g_tile_defs` | data | data_416C18 | game23 | 4-byte tile records read by `func_0036BE80`-`func_0036C180` |
| `D_005033B0` | `g_cam_anims` | data | data_46E620 | game23 | One animation per camera node (`func_0036D760`, `func_0036CED0`) |
| `D_004917D8` | `g_cell_bonus` | data | data_46E620 | game23 | Per-cell values added to the tile's (`func_0036A6A0`) |
| `func_002DDF90` | `script_start` | function | game/game_2D9980 | game25 | Starts a script of the file by number, with an empty call stack |
| `D_00415178` | `g_script_var_blocks` | data | data_3FE1E4 | game25 | Pointer to the four variable blocks |
| `D_004934C8` | `g_actor_set` | data | data_46E620 | game25 | 64-bit set of actors or cells used by the shop and deck opcodes |
| `func_00384200` | `script_next_player` | function | game/game_37E970 | game27 | - |
| `func_003B9210` | `file_queue_grow` | function | game/game_3B8680 | game27 | - |
| `func_003B92B0` | `file_queue_remove` | function | game/game_3B8680 | game27 | - |
| `func_003BAE10` | `iop_alloc_or_hang` | function | game/game_3B8680 | game27 | - |
| `func_003BAD20` | `movie_buffers_destroy` | function | game/game_3B8680 | game27 | - |
| `func_003BBC50` | `movie_read_pump` | function | game/game_3B8680 | game27 | - |
| `func_002A76A0` | `app_register_modules` | function | game/game_2A7270 | read3 | main calls it first: queues the ss* class registrations (func_00340C20) and the particle module |
| `func_002A76D0` | `app_init` | function | game/game_2A7270 | read3 | main calls it once: makes the igWindow, igDefaultInterfaceManager, igControllerManager, visual context and installs the ... |
| `func_002A7270` | `app_on_reshape` | function | game/game_2A7270 | read3 | window callback stored by app_init: keeps width and height in D_004864D0 0x00/0x04 and the trackball size |
| `func_002A7290` | `app_on_key_down` | function | game/game_2A7270 | read3 | key callback: key 27 (Esc) sets the quit flag D_004864C0, then func_002AA8E0 |
| `func_002A72C0` | `app_on_key_up` | function | game/game_2A7270 | read3 | key callback: func_002AA950 only |
| `func_002A72D0` | `app_on_mouse_press` | function | game/game_2A7270 | read3 | handbook 3.4: press handler; button 0 starts a trackball drag, button 1 a vertical drag |
| `func_002A7340` | `app_on_mouse_release` | function | game/game_2A7270 | read3 | handbook 3.4: release handler |
| `func_002A73B0` | `app_on_mouse_move` | function | game/game_2A7270 | read3 | handbook 3.4: pointer-move handler (gamefresh28) |
| `func_002A7560` | `app_on_stick` | function | game/game_2A7270 | read3 | handbook 3.4: stick handler (gamefree2), 0.25 dead zone |
| `func_002A8E00` | `app_get_window` | function | game/game_2A7270 | read3 | returns D_004864D8, the igWindow app_init instantiates |
| `func_002A8E20` | `app_quit_requested` | function | game/game_2A7270 | read3 | main's loop condition: returns D_004864C0 |
| `func_002A8E30` | `app_request_quit` | function | game/game_2A7270 | read3 | sets D_004864C0; main calls it when the interface manager stops |
| `D_004864C0` | `g_app_quit` | data | data_46E620 | read3 | set by Esc (func_002A7290) and func_002A8E30; main leaves its loop when set |
| `D_004864D8` | `g_window` | data | data_46E620 | read3 | app_init stores igWindow::instantiateFromPool's result; exit() when null |
| `D_004864C8` | `g_interface_mgr` | data | data_46E620 | read3 | app_init stores igDefaultInterfaceManager::instantiateFromPool's result; holds the input callbacks |
| `D_004864E8` | `g_controller_mgr` | data | data_46E620 | read3 | app_init stores igControllerManager::instantiateFromPool's result; func_002AA850 holds it in the pads |
| `D_004864D0` | `g_view_input` | data | data_46E620 | read3 | 0x70-byte object app_init allocates: window size, trackball, mouse drag modes, stick values |
| `UnkMgr` | `ViewInput` | type | - | read3 | game_2A7270.c; D_004864D0: window size, trackball, mouse drag state, stick values |
| `UnkCursor` | `Trackball` | type | - | read3 | game_2A7270.c; SGI trackball.c state (handbook 3.4, game50) |
| `func_002A8E60` | `trackball_init` | function | game/game_2A7270 | read3 | clears the press state, stores the size, starts rot at the identity (func_002A8F20 with zero points) |
| `func_002A8EC0` | `trackball_set_size` | function | game/game_2A7270 | read3 | stores width and height at 0x00/0x04 (app_on_reshape) |
| `func_002A8ED0` | `trackball_press` | function | game/game_2A7270 | read3 | handbook 3.4: press position and pressed flag |
| `func_002A8EF0` | `trackball_move` | function | game/game_2A7270 | read3 | handbook 3.4: current position while dragging |
| `func_002A8F00` | `trackball_release` | function | game/game_2A7270 | read3 | handbook 3.4: clears the pressed flag |
| `func_002A8F20` | `trackball_rotation` | function | game/game_2A7270 | read3 | SGI trackball(): rotation quaternion between two points, radius 0.8 (game50) |
| `func_002A9150` | `trackball_axis_to_quat` | function | game/game_2A7270 | read3 | SGI axis_to_quat (game50) |
| `func_002A9350` | `trackball_project_to_sphere` | function | game/game_2A7270 | read3 | SGI tb_project_to_sphere (game50) |
| `func_002A93F0` | `trackball_add_quats` | function | game/game_2A7270 | read3 | SGI add_quats: quaternion product, renormalised every 98th call (game47) |
| `func_002A94E0` | `trackball_normalize_quat` | function | game/game_2A7270 | read3 | SGI normalize_quat: divides by the squared length (game47) |
| `func_002A9560` | `trackball_update` | function | game/game_2A7270 | read3 | per-frame step: composes the drag rotation into rot and copies it out (gamefree9) |
| `UnkView` | `DebugFont` | type | - | read3 | game_2A7270.c; a font texture (func_002A8160, "couldn't create font texture") and 80 character quads of 8x16 ... |
| `func_002A8160` | `debugfont_create_texture` | function | game/game_2A7270 | read3 | builds an igImage for the font; prints "couldn't create font texture." on failure |
| `func_002A83A0` | `debugfont_create_quads` | function | game/game_2A7270 | read3 | 80 quads of 8x16 along x in the vertex array at 0x1004 (one text line) |
| `func_002A8120` | `debugfont_set_projection` | function | game/game_2A7270 | read3 | 640x448 orthographic projection at 0x100C (handbook 3.4) |
| `func_002A96B0` | `game_systems_create` | function | game/game_2A7270 | read3 | makes g_scene, layer2d, the battle manager, game_objects_create's objects, the fog set and D_00486520 (func_002B6B30) |
| `func_002A97E0` | `scene_objects_delete` | function | game/game_2A7270 | read3 | deletes the scene, game_objects_delete's objects, the fog set and D_00486520; twin of func_002A9900 |
| `func_002A9900` | `scene_objects_create` | function | game/game_2A7270 | read3 | makes the scene, the stage objects, the fog set and D_00486520 again (the subset of func_002A96B0 that func_002A97E0 ... |
| `func_002A9BB0` | `game_systems_update` | function | game/game_2A7270 | read3 | per-frame update of each system that exists (stage_update, camera nodes, battle manager, layer2d, fog set...) |
| `D_005040E8` | `g_fog_set` | data | data_46E620 | read3 | func_002A96B0 stores the new UnkFogSet (__ct__9UnkFogSetFv); func_002A97E0 deletes it |
| `D_00486550` | `g_pads` | data | data_46E620 | read3 | two 0x158-byte pad records (the second at D_004866A8), flags at 0x2B4, controller manager ref at 0x2B8; g_pad_held is ... |
| `func_002AA8E0` | `pad_key_down` | function | game/game_2A7270 | read3 | sets the pad bits of every D_00415130 entry equal to a keyboard key (keyboard stands in for pad buttons) |
| `func_002AA950` | `pad_key_up` | function | game/game_2A7270 | read3 | clears them again |
| `func_002AABC0` | `pad_on_button_down` | function | game/game_2A7270 | read3 | interface callback 0x28: sets the button bit in the device's pad record (handbook 3.4, game67) |
| `func_002AAC30` | `pad_on_button_up` | function | game/game_2A7270 | read3 | interface callback 0x2C: clears it |
| `func_002AA7D0` | `pad_vibrate` | function | game/game_2A7270 | read3 | stores clock + duration and strength in motor slot `index` (0x138) when the vibration setting (g_settings bit 2) is on ... |
| `func_002AACA0` | `pads_update` | function | game/game_2A7270 | read3 | per-frame (func_002B6C80): reads each igPsx2Controller (analog and lock state), drives the motors with setActuator |
| `func_002AB2F0` | `pads_set_flags` | function | game/game_2A7270 | read3 | sets, ORs or clears the pads' flags at 0x2B4, returns the old flags |
| `func_002AA850` | `pads_hold_controllers` | function | game/game_2A7270 | read3 | holds g_controller_mgr at 0x2B8 (D_00486808) and sets flags 6 |
| `UnkStage` | `Stage` | type | - | read3 | include/game/stage.h; g_stage |
| `UnkStageEntry` | `StageEntry` | type | - | read3 | include/game/stage.h; the 0x188-byte entries of g_stage |
| `UnkStageLink` | `StageLink` | type | - | read3 | include/game/stage.h; the 0x18-byte links that play a removed entry's clip out |
| `UnkFader` | `Fader` | type | - | read3 | include/game/stage.h; fader_update's ring of fading copies |
| `UnkFadeSlot` | `FadeSlot` | type | - | read3 | include/game/stage.h; one fading copy (entry slot, alpha) |
| `UnkMemFile` | `MemFile` | type | - | read3 | include/game/stage.h; a g_memory_files slot |
| `UnkStageRenderer` | `StageRenderer` | type | - | read3 | include/game/stage.h; the stage's renderer at 0x7610 (func_0011DC00) |
| `func_002AF3E0` | `fader_set_target` | function | game/game_2AB7A0 | read3 | stores the target entry slot at 0x40 (handbook 3.12) |
| `func_002AF3F0` | `fader_start` | function | game/game_2AB7A0 | read3 | sets the on bit and clears the timer (handbook 3.12) |
| `func_002AC910` | `stage_start_clip_data` | function | game/game_2AB7A0 | read3 | stage_start_clip with clip data and size (func_002AD3D0) |
| `func_002ACA80` | `stage_start_clip_list` | function | game/game_2AB7A0 | read3 | stage_start_clip with an object list (func_002AD630, func_002AD940) |
| `func_002AD190` | `stage_entry_create_short` | function | game/game_2AB7A0 | read3 | stage_entry_create's body without its three unused arguments |
| `func_002AD3D0` | `stage_entry_create_data` | function | game/game_2AB7A0 | read3 | creates an entry whose clip comes from data and size (handbook 3.12) |
| `func_002AD940` | `stage_entry_create_list` | function | game/game_2AB7A0 | read3 | creates an entry from an object list (handbook 3.12; fader_spawn) |
| `func_002AD630` | `stage_entry_create_clip_list` | function | game/game_2AB7A0 | read3 | as func_002AD940 with the list of clip `source` |
| `func_002AE180` | `stage_entry_create_part` | function | game/game_2AB7A0 | read3 | one part of a packed clip set (stage_entry_create_parts), advances the index |
| `func_002AE720` | `entry_set_object_matrix` | function | game/game_2AB7A0 | read3 | makes the entry's node and object on first use and passes the matrix to the object (virtual 0x8C) |
| `func_002AE8D0` | `entry_place_in_frame` | function | game/game_2AB7A0 | read3 | puts an entry in the frame of another entry (handbook 3.12) |
| `func_002AEA30` | `entry_place_between` | function | game/game_2AB7A0 | read3 | puts an entry between two entries, facing from the first to the second |
| `func_002AEFE0` | `entry_take_camera_heading` | function | game/game_2AB7A0 | read3 | gives an entry the camera's heading plus pi (handbook 3.12) |
| `func_002AF070` | `entry_copy_node_matrix` | function | game/game_2AB7A0 | read3 | copies another entry's node matrix whole (func_0033A910) |
| `func_002AF0F0` | `entry_copy_node_position` | function | game/game_2AB7A0 | read3 | the same, position only |
| `func_002AF190` | `entry_copy_node_position_heading` | function | game/game_2AB7A0 | read3 | the position, with the source entry's heading |
| `func_002AF9B0` | `special_id_get` | function | game/game_2AB7A0 | read3 | proposed (game2), agrees: reads the eight slots for ids 0xF000-0xF007 |
| `func_002AFAA0` | `special_id_set` | function | game/game_2AB7A0 | read3 | proposed (game2), agrees: stores an id of 0xE000-0xEFFF in one of the slots |
| `func_002AE550` | `stage_get_clip` | function | game/game_2AB7A0 | read3 | returns &stage->clips[index] |
| `func_002AE570` | `stage_entry_clip` | function | game/game_2AB7A0 | read3 | returns the entry's clip number (0xF8) |
| `func_002AE580` | `stage_entry_next` | function | game/game_2AB7A0 | read3 | returns the entry chained after it (0x128) |
| `func_002AE530` | `clip_set_flags` | function | game/game_2AB7A0 | read3 | ORs flags into a clip's flags (stage_entry_stop_chain sets 0x400) |
| `func_0035A5E0` | `board_recreate` | function | game/game_35A5E0 | read4 | deletes g_board if present and makes a new one (operator_new 0x500, func_0035A690) |
| `func_0035A640` | `board_destroy` | function | game/game_35A5E0 | read4 | deletes g_board and the object at D_005055C0, clearing both pointers |
| `func_0035A690` | `board_init` | function | game/game_35A5E0 | read4 | clears every member of a new board (proposed Board_ctor; read2 ruling: <type>_init while extern "C") |
| `func_0035AB40` | `board_delete` | function | game/game_35A5E0 | read4 | deleting destructor of the board: board_clear body, member destructors, free (proposed Board_dtor) |
| `func_0035CD70` | `board_clear` | function | game/game_35A5E0 | read4 | frees the cell lists, entries, grids and references of the board (proposed Board_clear) |
| `func_0035CB90` | `board_load` | function | game/game_35A5E0 | read4 | builds the board from a board file of four blocks (proposed Board_load) |
| `func_0035D580` | `board_name_number` | function | game/game_35A5E0 | read4 | parses the number after the first '_' of a node name, -1 when none; used by func_0035D610 only |
| `func_0035DFA0` | `board_entry_link` | function | game/game_35A5E0 | read4 | links stage entry `index` after the board's own entry (0x124/0x128) and stores `id` |
| `func_0035E0B0` | `board_entry_unlink` | function | game/game_35A5E0 | read4 | unlinks the stage entry found by name (stage_find_id) from the board's entry list |
| `func_0035E140` | `board_cell_pos` | function | game/game_35A5E0 | read4 | world position of cell (x, y): x * 10 + 5, height * 1.25, y * 10 + 5 |
| `func_0035E1D0` | `board_build_grids` | function | game/game_35A5E0 | read4 | builds one grid per offset of the board file's grid block, makes grid 0 current |
| `func_0035E3E0` | `board_set_grid` | function | game/game_35A5E0 | read4 | makes grid `index` current, copying its cells (proposed Board_setGrid) |
| `func_0035E490` | `board_grid_create` | function | game/game_35A5E0 | read4 | operator_new + func_003613E0 for grid `index` from its data |
| `func_0035E500` | `board_set_flags` | function | game/game_35A5E0 | read4 | sets (mode < 0), adds (> 0) or clears (0) bits of the flags at 0x00 (proposed Board_setFlags) |
| `func_0035E540` | `board_show` | function | game/game_35A5E0 | read4 | func_00338EA0 on the board's entry and every entry it made (proposed Board_show) |
| `func_0035E650` | `board_show_part` | function | game/game_35A5E0 | read4 | func_00339030 (show part, as script opcode func_002C46E0) on every board entry |
| `func_0035E730` | `board_hide_part` | function | game/game_35A5E0 | read4 | func_003391A0 (hide part, as script opcode func_002C46E0) on every board entry |
| `func_0035E810` | `board_set_color` | function | game/game_35A5E0 | read4 | func_00339E10 on the board's entry and every entry it made |
| `func_0035E910` | `board_set_alpha` | function | game/game_35A5E0 | read4 | func_0033A190 on the board's entry and every entry it made |
| `func_0035EB20` | `board_entry_set_color` | function | game/game_35A5E0 | read4 | func_00339E10 on the entry the board made at `i` |
| `func_0035EBB0` | `board_entry_set_alpha` | function | game/game_35A5E0 | read4 | func_0033A190 on the entry the board made at `i` |
| `func_0035EC40` | `board_cells_set_flags` | function | game/game_35A5E0 | read4 | ORs bits into the flags of every cell of the current grid |
| `func_0035ECB0` | `board_cells_keep_flags` | function | game/game_35A5E0 | read4 | ANDs the flags of every cell of the current grid with `mask` |
| `func_0035ED20` | `board_highlight_rebuild` | function | game/game_35A5E0 | read4 | releases and remakes the highlights at 0x60 and 0x58 through func_003674E0 and g_scene |
| `func_0035EFE0` | `board_highlight_clear` | function | game/game_35A5E0 | read4 | clears cell flag bits 0, 4, 6 and releases the highlights at 0xB8 and 0x60 |
| `func_0035F250` | `board_highlight_show` | function | game/game_35A5E0 | read4 | remakes (show) or releases the highlights at 0x58 and 0x64 |
| `func_0035F770` | `board_add_terrain_bonus` | function | game/game_35A5E0 | read4 | adds the terrain record's bonus to cell value 0x06 for special terrain ids in four stages |
| `func_00360D70` | `board_save_colors` | function | game/game_35A5E0 | read4 | copies every board entry's track colour (0x40) into savedColors |
| `func_00360DF0` | `board_restore_colors` | function | game/game_35A5E0 | read4 | func_00339E10 on every board entry with its saved colour |
| `func_00361900` | `board_grid_set_light` | function | game/game_35A5E0 | read4 | func_00325D30(D_004869B8, slot, grid 0x0C, grid 0x08): the stage light slot from the grid |
| `func_00361920` | `board_grid_resize` | function | game/game_35A5E0 | read4 | reallocates a grid's cells to w x h, copying the cells that still fit |
| `func_00361A70` | `board_set_grid_color` | function | game/game_35A5E0 | read4 | stores the current grid's colour (0x50) and sets it on every board entry |
| `func_003618A0` | `board_grid_delete` | function | game/game_35A5E0 | read4 | deleting destructor of the 0x58-byte grid (proposed BoardGrid_dtor) |
| `func_0036DF60` | `camera_state_follow_marker` | function | game/game_36DCC0 | read4 | camera state 11/12 handler: eases the position to D_004FE940, the board marker's world position (D_004FE910 + 0x30) |
| `func_0036E0C0` | `camera_state_wait_11` | function | game/game_36DCC0 | read4 | camera state 14 handler: camera_set_state(11) once the float at 0x2C0 is 0 |
| `func_0036E100` | `camera_state_wait_12` | function | game/game_36DCC0 | read4 | camera state 15 handler: camera_set_state(12) once the float at 0x2C0 is 0 |
| `func_0036E500` | `camera_search_found` | function | game/game_36DCC0 | read4 | func_003170D0 callback: stores the object it is given in *out |
| `func_0036E510` | `cam_anim_get_view` | function | game/game_36DCC0 | read4 | position, target and angles of slot `slot` of the current g_cam_anims entry (".Target"/"_aim" nodes) |
| `func_0036EA00` | `cam_anim_find_camera` | function | game/game_36DCC0 | read4 | the igCamera under the stage record of slot `index` of the current g_cam_anims entry, or NULL |
| `func_0036EAF0` | `cam_anim_init` | function | game/game_36DCC0 | read4 | g_cam_anims element constructor of the static initialiser; returns its argument |
| `UnkBoard` | `Board` | type | - | read4 | the board at g_board (0x500 bytes); every local copy describes the same object |
| `UnkSize` | `BoardGrid` | type | - | read4 | the 0x58-byte grids at board 0x04 (sizes[8]); every local copy is that grid |
| `UnkBoardSize` | `BoardGrid` | type | - | read4 | board.h's view of the same grid (no file has both names) |
| `UnkCell` | `BoardCell` | type | - | read4 | the 16-byte cells at board 0x30; every local copy is that cell |
| `UnkBoardCell` | `BoardCell` | type | - | read4 | board.h's view of the same cell (no file has both names) |
| `UnkCellBits` | `BoardCellBits` | type | - | read4 | the cell's bit byte at 0x0E |
| `UnkBoardEntry` | `BoardTimer` | type | - | read4 | the 128 eight-byte timers at board 0xFE (handbook 3.15, gamefree13) |
| `UnkTileDef` | `TileDef` | type | - | read4 | g_tile_defs records, indexed through g_tile_set_first by cell id |
| `UnkCamEntry` | `CamAnim` | type | - | read4 | the 0x118-byte entries of g_cam_anims (game_36DCC0, game_2BFB00) |
| `func_0021CA90` | `ig_resolve_opened_file_name` | function | alchemy/alchemy_1DDC30 | tagref2 | free function (extern "C"): resolves name through the path resolver at D_00473D98 (vfunc54), opens it with an igFile in ... |
| `func_002BAAE0` | `script_op_4151F0_12` | function | game/game_2B7750 | namefill1 | only reference: entry 12 of jtbl_004151F0, indexed by g_script_step in func_002BA080 |
| `func_002BAB00` | `script_op_4151F0_13` | function | game/game_2B7750 | namefill1 | only reference: entry 13 of jtbl_004151F0, indexed by g_script_step in func_002BA080 |
| `func_002BD3E0` | `script_op_4152E0_0` | function | game/game_2BB7A0 | namefill1 | only reference: entry 0 of jtbl_004152E0, indexed by g_script_step in func_002BD3B0 |
| `func_002BD980` | `script_op_4152E0_2` | function | game/game_2BB7A0 | namefill1 | only reference: entry 2 of jtbl_004152E0, indexed by g_script_step in func_002BD3B0 |
| `func_002BDCB0` | `script_op_4152E0_3` | function | game/game_2BB7A0 | namefill1 | only reference: entry 3 of jtbl_004152E0, indexed by g_script_step in func_002BD3B0 |
| `func_002BE5A0` | `script_op_415300_5` | function | game/game_2BB7A0 | namefill1 | only reference: entry 5 of jtbl_00415300, indexed by g_script_step in func_002BE200 |
| `func_002BF730` | `script_op_415300_13` | function | game/game_2BB7A0 | namefill1 | only reference: entry 13 of jtbl_00415300, indexed by g_script_step in func_002BE200 |
| `func_002BF900` | `script_op_415300_16` | function | game/game_2BB7A0 | namefill1 | only reference: entry 16 of jtbl_00415300, indexed by g_script_step in func_002BE200 |
| `func_002C0880` | `script_op_415300_31` | function | game/game_2BFB00 | namefill1 | only reference: entry 31 of jtbl_00415300, indexed by g_script_step in func_002BE200 |
| `func_002C1340` | `script_op_415300_40` | function | game/game_2BFB00 | namefill1 | only reference: entry 40 of jtbl_00415300, indexed by g_script_step in func_002BE200 |
| `func_002C1410` | `script_op_415300_41` | function | game/game_2BFB00 | namefill1 | only reference: entry 41 of jtbl_00415300, indexed by g_script_step in func_002BE200 |
| `func_002C2A30` | `script_op_4153F0_4` | function | game/game_2BFB00 | namefill1 | only reference: entry 4 of jtbl_004153F0, indexed by g_script_step in func_002C26E0 |
| `func_002C80D0` | `script_op_415500_1` | function | game/game_2C3500 | namefill1 | only reference: entry 1 of jtbl_00415500, indexed by g_script_step in func_002C7CA0 |
| `func_002CB310` | `script_op_415500_11` | function | game/game_2C3500 | namefill1 | only reference: entry 11 of jtbl_00415500, indexed by g_script_step in func_002C7CA0 |
| `func_002CCEE0` | `script_op_415540_9` | function | game/game_2CB350 | namefill1 | only reference: entry 9 of jtbl_00415540, indexed by g_script_step in func_002CB610 |
| `func_002CCF20` | `script_op_415540_10` | function | game/game_2CB350 | namefill1 | only reference: entry 10 of jtbl_00415540, indexed by g_script_step in func_002CB610 |
| `func_002CCF70` | `script_op_415540_11` | function | game/game_2CB350 | namefill1 | only reference: entry 11 of jtbl_00415540, indexed by g_script_step in func_002CB610 |
| `func_002CE2A0` | `script_op_415540_41` | function | game/game_2CB350 | namefill1 | only reference: entry 41 of jtbl_00415540, indexed by g_script_step in func_002CB610 |
| `func_002CF4D0` | `script_op_4155F0_9` | function | game/game_2CB350 | namefill1 | only reference: entry 9 of jtbl_004155F0, indexed by g_script_step in func_002CE580 |
| `func_002D0D00` | `script_op_4155F0_35` | function | game/game_2CF6A0 | namefill1 | only reference: entry 35 of jtbl_004155F0, indexed by g_script_step in func_002CE580 |
| `func_002D1430` | `script_op_4155F0_46` | function | game/game_2CF6A0 | namefill1 | only reference: entry 46 of jtbl_004155F0, indexed by g_script_step in func_002CE580 |
| `func_002D1710` | `script_op_4155F0_55` | function | game/game_2CF6A0 | namefill1 | only reference: entry 55 of jtbl_004155F0, indexed by g_script_step in func_002CE580 |
| `func_002D1770` | `script_op_4155F0_57` | function | game/game_2CF6A0 | namefill1 | only reference: entry 57 of jtbl_004155F0, indexed by g_script_step in func_002CE580 |
| `func_002D18F0` | `script_op_4155F0_62` | function | game/game_2CF6A0 | namefill1 | only reference: entry 62 of jtbl_004155F0, indexed by g_script_step in func_002CE580 |
| `func_002D1C60` | `script_op_4155F0_72` | function | game/game_2CF6A0 | namefill1 | only reference: entry 72 of jtbl_004155F0, indexed by g_script_step in func_002CE580 |
| `func_002D2D90` | `script_op_415750_2` | function | game/game_2D2310 | namefill1 | only reference: entry 2 of jtbl_00415750, indexed by g_script_step in func_002D2A80 |
| `func_002DA8E0` | `script_op_4157B0_32` | function | game/game_2D9980 | namefill1 | only reference: entry 32 of jtbl_004157B0, indexed by g_script_step in func_002D57C0 |
| `func_002DAF30` | `script_op_4157B0_35` | function | game/game_2D9980 | namefill1 | only reference: entry 35 of jtbl_004157B0, indexed by g_script_step in func_002D57C0 |
| `func_002DB9F0` | `script_op_4157B0_39` | function | game/game_2D9980 | namefill1 | only reference: entry 39 of jtbl_004157B0, indexed by g_script_step in func_002D57C0 |
| `func_002DBAB0` | `script_op_4157B0_40` | function | game/game_2D9980 | namefill1 | only reference: entry 40 of jtbl_004157B0, indexed by g_script_step in func_002D57C0 |
| `func_002DBCD0` | `script_op_4157B0_42` | function | game/game_2D9980 | namefill1 | only reference: entry 42 of jtbl_004157B0, indexed by g_script_step in func_002D57C0 |
| `func_002DD1C0` | `script_op_4157B0_53` | function | game/game_2D9980 | namefill1 | only reference: entry 53 of jtbl_004157B0, indexed by g_script_step in func_002D57C0 |
| `func_002DDF10` | `script_op_4158D8_2` | function | game/game_2D9980 | namefill1 | only reference: entry 2 of jtbl_004158D8, indexed by g_script_step in func_002DDAA0 |
| `func_002DF9E0` | `script_op_415DF0_0` | function | game/game_2DF9B0 | namefill1 | only reference: entry 0 of jtbl_00415DF0, indexed by g_script_step in func_002DF9B0 |
| `func_002DFA20` | `script_op_415DF0_1` | function | game/game_2DF9B0 | namefill1 | only reference: entry 1 of jtbl_00415DF0, indexed by g_script_step in func_002DF9B0 |
| `func_002E0930` | `script_op_4410D0_9` | function | game/game_2DF9B0 | namefill1 | only reference: entry 9 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E09D0` | `script_op_4410D0_10` | function | game/game_2DF9B0 | namefill1 | only reference: entry 10 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E0A20` | `script_op_4410D0_11` | function | game/game_2DF9B0 | namefill1 | only reference: entry 11 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E0C10` | `script_op_4410D0_15` | function | game/game_2DF9B0 | namefill1 | only reference: entry 15 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E0CD0` | `script_op_4410D0_20` | function | game/game_2DF9B0 | namefill1 | only reference: entry 20 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E0FE0` | `script_op_4410D0_24` | function | game/game_2DF9B0 | namefill1 | only reference: entry 24 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E1050` | `script_op_4410D0_25` | function | game/game_2DF9B0 | namefill1 | only reference: entry 25 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E1280` | `script_op_4410D0_27` | function | game/game_2DF9B0 | namefill1 | only reference: entry 27 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E1330` | `script_op_4410D0_31` | function | game/game_2DF9B0 | namefill1 | only reference: entry 31 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E1480` | `script_op_4410D0_34` | function | game/game_2DF9B0 | namefill1 | only reference: entry 34 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E14F0` | `script_op_4410D0_35` | function | game/game_2DF9B0 | namefill1 | only reference: entry 35 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E1A70` | `script_op_4410D0_57` | function | game/game_2E1850 | namefill1 | only reference: entry 57 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E1C20` | `script_op_4410D0_59` | function | game/game_2E1850 | namefill1 | only reference: entry 59 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E1E30` | `script_op_4410D0_74` | function | game/game_2E1850 | namefill1 | only reference: entry 74 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E2230` | `script_op_4410D0_85` | function | game/game_2E1850 | namefill1 | only reference: entry 85 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E2440` | `script_op_4410D0_94` | function | game/game_2E1850 | namefill1 | only reference: entry 94 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E26F0` | `script_op_4410D0_102` | function | game/game_2E1850 | namefill1 | only reference: entry 102 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E2710` | `script_op_4410D0_103` | function | game/game_2E1850 | namefill1 | only reference: entry 103 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E27F0` | `script_op_4410D0_104` | function | game/game_2E1850 | namefill1 | only reference: entry 104 of jtbl_004410D0, indexed by g_script_step in func_002E00E0 |
| `func_002E44B0` | `script_op_415E10_14` | function | game/game_2E2C60 | namefill1 | only reference: entry 14 of jtbl_00415E10, indexed by g_script_step in func_002E2FB0 |
| `func_002E6330` | `script_op_415E80_4` | function | game/game_2E2C60 | namefill1 | only reference: entry 4 of jtbl_00415E80, indexed by g_script_step in func_002E4CE0 |
| `func_002E6560` | `script_op_415E80_7` | function | game/game_2E2C60 | namefill1 | only reference: entry 7 of jtbl_00415E80, indexed by g_script_step in func_002E4CE0 |
| `func_002E7DA0` | `script_op_415ED0_0` | function | game/game_2E7D50 | namefill1 | only reference: entry 0 of D_00415ED0, indexed by g_script_step in func_002E7D50 |
| `func_002F5190` | `script_op_415F80_21` | function | game/game_2E7D50 | namefill1 | only reference: entry 21 of jtbl_00415F80, indexed by g_script_step in func_002F2AA0 |
| `func_002F5770` | `script_op_415F80_30` | function | game/game_2E7D50 | namefill1 | only reference: entry 30 of jtbl_00415F80, indexed by g_script_step in func_002F2AA0 |
| `func_002F7050` | `script_op_416070_2` | function | game/game_2F5850 | namefill1 | only reference: entry 2 of jtbl_00416070, indexed by g_script_step in func_002F6DD0 |
| `func_002F7A70` | `script_op_416070_17` | function | game/game_2F5850 | namefill1 | only reference: entry 17 of jtbl_00416070, indexed by g_script_step in func_002F6DD0 |
| `func_002F8270` | `script_op_416070_30` | function | game/game_2F5850 | namefill1 | only reference: entry 30 of jtbl_00416070, indexed by g_script_step in func_002F6DD0 |
| `func_002F8870` | `script_op_416100_2` | function | game/game_2F8650 | namefill1 | only reference: entry 2 of jtbl_00416100, indexed by g_script_step in func_002F8620 |
| `func_002F8950` | `script_op_416100_4` | function | game/game_2F8650 | namefill1 | only reference: entry 4 of jtbl_00416100, indexed by g_script_step in func_002F8620 |
| `func_002F8B20` | `script_op_416100_6` | function | game/game_2F8650 | namefill1 | only reference: entry 6 of jtbl_00416100, indexed by g_script_step in func_002F8620 |
| `func_002FB000` | `script_op_416240_7` | function | game/game_2F9AF0 | namefill1 | only reference: entry 7 of D_00416240, indexed by g_script_step in func_002FA6D0 |
| `func_002FB710` | `script_op_416280_1` | function | game/game_2F9AF0 | namefill1 | only reference: entry 1 of jtbl_00416280, indexed by g_script_step in func_002FB5F0 |
| `func_002FB770` | `script_op_416280_2` | function | game/game_2F9AF0 | namefill1 | only reference: entry 2 of jtbl_00416280, indexed by g_script_step in func_002FB5F0 |
| `func_002FB7D0` | `script_op_416280_3` | function | game/game_2F9AF0 | namefill1 | only reference: entry 3 of jtbl_00416280, indexed by g_script_step in func_002FB5F0 |
| `func_002FBB50` | `script_op_4162C0_0` | function | game/game_2F9AF0 | namefill1 | only reference: entry 0 of jtbl_004162C0, indexed by g_script_step in func_002FBB20 |
| `func_002FBC00` | `script_op_4162C0_1` | function | game/game_2F9AF0 | namefill1 | only reference: entry 1 of jtbl_004162C0, indexed by g_script_step in func_002FBB20 |
| `func_002FBC70` | `script_op_4162C0_2` | function | game/game_2F9AF0 | namefill1 | only reference: entry 2 of jtbl_004162C0, indexed by g_script_step in func_002FBB20 |
| `func_002FBF30` | `script_op_4162D0_6` | function | game/game_2F9AF0 | namefill1 | only reference: entry 6 of jtbl_004162D0, indexed by g_script_step in func_002FBD00 |
| `func_003796D0` | `script_op_4171B0_3` | function | game/game_378090 | namefill1 | only reference: entry 3 of jtbl_004171B0, indexed by g_script_step in func_003795D0 |
| `func_00379990` | `script_op_4171B0_5` | function | game/game_378090 | namefill1 | only reference: entry 5 of jtbl_004171B0, indexed by g_script_step in func_003795D0 |
| `func_00379A70` | `script_op_4171B0_6` | function | game/game_378090 | namefill1 | only reference: entry 6 of jtbl_004171B0, indexed by g_script_step in func_003795D0 |
| `func_00379AD0` | `script_op_4171B0_7` | function | game/game_378090 | namefill1 | only reference: entry 7 of jtbl_004171B0, indexed by g_script_step in func_003795D0 |
| `func_0037AE80` | `script_op_4171B0_14` | function | game/game_378090 | namefill1 | only reference: entry 14 of jtbl_004171B0, indexed by g_script_step in func_003795D0 |
| `func_0037AEF0` | `script_op_4171B0_15` | function | game/game_378090 | namefill1 | only reference: entry 15 of jtbl_004171B0, indexed by g_script_step in func_003795D0 |
| `func_00388900` | `script_op_4594B0_62` | function | game/game_385700 | namefill1 | only reference: entry 62 of jtbl_004594B0, indexed by g_script_step in func_00381930 |
| `func_0038A0B0` | `script_op_4594B0_72` | function | game/game_385700 | namefill1 | only reference: entry 72 of jtbl_004594B0, indexed by g_script_step in func_00381930 |
| `func_0038A720` | `script_op_4594B0_76` | function | game/game_385700 | namefill1 | only reference: entry 76 of jtbl_004594B0, indexed by g_script_step in func_00381930 |
| `func_0039D8A0` | `script_op_424320_21` | function | game/game_39B9F0 | namefill1 | only reference: entry 21 of jtbl_00424320, indexed by g_script_step in func_0039BAB0 |
| `func_003A6A50` | `script_op_4243C0_10` | function | game/game_3A63C0 | namefill1 | only reference: entry 10 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003A71E0` | `script_op_4243C0_13` | function | game/game_3A63C0 | namefill1 | only reference: entry 13 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003A7200` | `script_op_4243C0_14` | function | game/game_3A63C0 | namefill1 | only reference: entry 14 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003A7290` | `script_op_4243C0_16` | function | game/game_3A63C0 | namefill1 | only reference: entry 16 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003A7310` | `script_op_4243C0_18` | function | game/game_3A63C0 | namefill1 | only reference: entry 18 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003A7360` | `script_op_4243C0_20` | function | game/game_3A63C0 | namefill1 | only reference: entry 20 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003A7460` | `script_op_4243C0_22` | function | game/game_3A63C0 | namefill1 | only reference: entry 22 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003A9250` | `script_op_4243C0_35` | function | game/game_3A63C0 | namefill1 | only reference: entry 35 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003A9260` | `script_op_4243C0_36` | function | game/game_3A63C0 | namefill1 | only reference: entry 36 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003AB200` | `script_op_4243C0_59` | function | game/game_3A63C0 | namefill1 | only reference: entry 59 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003AB270` | `script_op_4243C0_60` | function | game/game_3A63C0 | namefill1 | only reference: entry 60 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003AB870` | `script_op_4243C0_61` | function | game/game_3A63C0 | namefill1 | only reference: entry 61 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003AC170` | `script_op_4243C0_67` | function | game/game_3A63C0 | namefill1 | only reference: entry 67 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003AC180` | `script_op_4243C0_68` | function | game/game_3A63C0 | namefill1 | only reference: entry 68 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003AC1C0` | `script_op_4243C0_72` | function | game/game_3AC190 | namefill1 | only reference: entry 72 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003AC240` | `script_op_4243C0_73` | function | game/game_3AC190 | namefill1 | only reference: entry 73 of jtbl_004243C0, indexed by g_script_step in func_003A55B0 |
| `func_003AE6C0` | `script_op_424610_9` | function | game/game_3AC190 | namefill1 | only reference: entry 9 of jtbl_00424610, indexed by g_script_step in func_003ADFA0 |
| `func_003B4550` | `script_op_424660_28` | function | game/game_3B1960 | namefill1 | only reference: entry 28 of jtbl_00424660, indexed by g_script_step in func_003B1040 |
| `func_003B6E90` | `script_op_424660_44` | function | game/game_3B1960 | namefill1 | only reference: entry 44 of jtbl_00424660, indexed by g_script_step in func_003B1040 |
| `D_00415CF0` | `g_script_op_sizes` | data | data_3FE1E4 | read6 | header length per opcode, copied with the instruction by func_002DE070 |
| `func_00377A30` | `cell_snap` | function | game/game_373860 | read6 | snaps a position to the centre of its board cell |
| `func_0032D660` | `actor_show` | function | game/game_32B1C0 | read6 | shows or hides an actor (flag 2 and its stage entry) |
| `g_script_step` | `g_script_subop` | data | data_46E620 | read6 | g_script_data.args[0], the instruction's first operand byte: copied once when func_002DE070 decodes the instruction and ... |
| `UnkScriptState` | `ScriptState` | type | - | read6 | the interpreter's state object at g_script_data (include/game/script.h) |
| `UnkScriptReg` | `ScriptReg` | type | - | read6 | one of the eight script registers g_script_data.regs, read whole or by byte or halfword |
| `UnkColorWord` | `ColorWord` | type | - | read6 | a colour seen as the word func_00326870 takes (game_2CB350) |
| `script_op_415500_12` | `script_op_jump_if_selected` | function | game/game_2CB350 | read6 | jumps by a signed 16-bit offset when actor code op[0] resolves to g_selected_actor (D_004FE966) |
| `script_op_415500_13` | `script_op_jump_on_cursor` | function | game/game_2CB350 | read6 | three-way jump on the cursor hit test func_00328830 (1 or 4, 2, anything else) |
| `script_op_415500_14` | `script_op_markers_release` | function | game/game_2CB350 | read6 | stops the four board-marker entries D_004FE910 and clears D_004FE96A |
| `script_op_415500_15` | `script_op_select_actor` | function | game/game_2CB350 | read6 | D_004FE966 = actor_resolve_code(op[0], 0) |
| `func_002CB610` | `script_op_board` | function | game/game_2CB350 | read6 | board opcode: calls entry g_script_data.args[0] (the sub-opcode) of jtbl_00415540 |
| `script_op_415540_1` | `script_op_board_show` | function | game/game_2CB350 | read6 | board_show(g_board, op[0] != 0) |
| `script_op_415540_2` | `script_op_board_slot_show` | function | game/game_2CB350 | read6 | func_00338EA0 (show or hide) on the stage entry of board slot op[0] |
| `script_op_415540_4` | `script_op_board_load` | function | game/game_2CB350 | read6 | multi-step: requests an archive file (func_002B17D0), waits for it, board_load, waits for the entry and shows the board |
| `script_op_415540_5` | `script_op_board_parts_load` | function | game/game_2CB350 | read6 | loads each piece of a packed archive table as a stage entry into the board's list at 0xCC; op[0] zero drops the list |
| `script_op_415540_7` | `script_op_board_slots_link` | function | game/game_2CB350 | read6 | gives the entry of each listed board slot an id list of the other slots' entries (0x16C) |
| `script_op_415540_12` | `script_op_board_fill_cells` | function | game/game_2CB350 | read6 | writes one cell id over a rectangle of board cells and recomputes cell flag 0x20 |
| `script_op_415540_17` | `script_op_board_highlight_clear` | function | game/game_2CB350 | read6 | board_highlight_clear(g_board) |
| `script_op_415540_19` | `script_op_board_slot_wait` | function | game/game_2CB350 | read6 | returns 0x80 until the track of board slot op[0]'s entry is done (func_0032F510) |
| `script_op_415540_20` | `script_op_board_clear` | function | game/game_2CB350 | read6 | board_clear(g_board, 0) and flag_clear(0x4A5) |
| `script_op_415540_23` | `script_op_fog_off` | function | game/game_2CB350 | read6 | sets the fog range to 10000, clears g_fog_set flag 1 and disables its state |
| `script_op_415540_25` | `script_op_board_cell_effect` | function | game/game_2CB350 | read6 | multi-step: func_0036C1C0 at a board cell or the marker position D_004FE940, then waits for g_camera (func_002B13B0) |
| `script_op_415540_26` | `script_op_board_set_color` | function | game/game_2CB350 | read6 | board_set_color(g_board, colour op[0..3], two 16-bit operands) |
| `script_op_415540_27` | `script_op_board_set_alpha` | function | game/game_2CB350 | read6 | board_set_alpha(g_board, op[0], two 16-bit operands) |
| `script_op_415540_29` | `script_op_board_flagged_alpha` | function | game/game_2CB350 | read6 | func_0033A190 (alpha) on every board stage entry with flag 0x80000 |
| `script_op_415540_30` | `script_op_board_show_part` | function | game/game_2CB350 | read6 | board_show_part or board_hide_part by op[1] |
| `script_op_415540_31` | `script_op_board_slots_show_part` | function | game/game_2CB350 | read6 | func_00339030 or func_003391A0 with part op[2] on board slots op[0]..op[1] |
| `script_op_415540_32` | `script_op_board_slots_move` | function | game/game_2CB350 | read6 | func_002B03F0 moves the entries of board slots op[0]..op[1] to a position in hundredths |
| `script_op_415540_33` | `script_op_board_slots_set_color` | function | game/game_2CB350 | read6 | board_entry_set_color on board slots op[0]..op[1] |
| `script_op_415540_34` | `script_op_board_slots_set_alpha` | function | game/game_2CB350 | read6 | board_entry_set_alpha on board slots op[0]..op[1] |
| `script_op_415540_39` | `script_op_board_highlight` | function | game/game_2CB350 | read6 | sets or clears g_settings bit 5 and calls board_highlight_show with bit 4 AND bit 5 |
| `script_op_415540_40` | `script_op_board_set_grid` | function | game/game_2CB350 | read6 | board_set_grid(g_board, op[0]) |
| `script_op_415540_42` | `script_op_board_slot_clip` | function | game/game_2CB350 | read6 | func_00339460 (sets the clip) on the entry of board slot op[0] with op[1] |
| `script_op_415540_43` | `script_op_board_slot_add_cells` | function | game/game_2CB350 | read6 | op[0] bit 7 gives the slot's entry a new id list (0x170), else adds the ids of a rectangle of cells to it |
| `func_002CE580` | `script_op_actor` | function | game/game_2CB350 | read6 | actor opcode: calls entry g_script_data.args[0] (the sub-opcode) of jtbl_004155F0 |
| `script_op_4155F0_1` | `script_op_actor_place` | function | game/game_2CB350 | read6 | func_0032D640 places actor op[2] at a position and angle (degrees) read from the script start |
| `script_op_4155F0_2` | `script_op_actor_show` | function | game/game_2CB350 | read6 | func_0032D660 (actor flag 2 and entry visibility) on the actors of code op[0] |
| `script_op_4155F0_5` | `script_op_actor_wait` | function | game/game_2CB350 | read6 | returns 0x80 until the track of actor op[0]'s entry is done (func_0032F510) |
| `script_op_4155F0_6` | `script_op_actor_set_flags` | function | game/game_2CB350 | read6 | func_003777B0 sets, ORs or clears a 32-bit flag mask on the actors of code op[0] |
| `script_op_4155F0_7` | `script_op_actor_remove` | function | game/game_2CB350 | read6 | actor_remove(actor_resolve_code(op[0], 0)) |
| `script_op_4155F0_8` | `script_op_actor_track_run` | function | game/game_2CB350 | read6 | resumes (func_002C58A0) or pauses (func_002C5BD0) the tracks of the actors of code op[0] |
| `func_002CF4B0` | `actor_stage_entry` | function | game/game_2CB350 | read6 | returns g_stage->entries[actor->entry]; proposed-names' Actor_stageEntry in the snake-case style of extern "C" functions |
| `script_op_4155F0_12` | `script_op_actor_set_alpha` | function | game/game_2CB350 | read6 | func_00377C00 (alpha and two 16-bit operands) on the actors of code op[0] |
| `script_op_415540_3` | `script_op_board_entry_load` | function | game/game_2CB350 | read6 | m2c draft: creates a stage entry for board entry op[0] & 0x7F and links it (board_entry_link id 0x64 + n); bit 7 ... |
| `script_op_4155F0_3` | `script_op_actor_snap_to_cell` | function | game/game_2CB350 | read6 | moves the actors of code op[0] to func_00377A30's result (their cell's centre) on the cell's height |
| `func_00395A00` | `actor_cell_marker_update` | function | game/game_38C400 | worldh2 | game_38C400 draft: reads the kind (1-4) of the cell under a board actor (func_0036C130 on the cell id), hops the actor ... |
| `func_00317E20` | `scene_geometry_select` | function | game/game_317E20 | read5 | func_00317E90's traversal callback: appends each igGeometry with node flag 4 to D_004FE0B0 |
| `func_00317E90` | `scene_geometry_collect` | function | game/game_317E20 | read5 | makes an igTraversal and a new igGeometryList at D_004FE0B0 and collects the flagged geometry under a root |
| `func_00317FB0` | `scene_build_render_lists` | function | game/game_317E20 | read5 | walks D_004FE0B0's geometry and builds each render list; strings ">> buildRenderList error!!", ">> render list has been ... |
| `func_00318350` | `scene_node_set_depth_off` | function | game/game_317E20 | read5 | adds a disabled igDepthStateAttr to an igAttrSet when its flag is set, else removes every igDepthStateAttr |
| `func_00318560` | `scene_node_clear_bound` | function | game/game_317E20 | read5 | node callback: sets igNode::_bound to NULL and returns the node |
| `func_003185C0` | `scene_node_grow_box` | function | game/game_317E20 | read5 | node callback: grows an igAABox by the node's igAABox bound moved by a matrix's translation |
| `func_00318730` | `scene_node_set_found` | function | game/game_317E20 | read5 | node callback: stores 1 in its flag byte and returns 0 |
| `func_00318740` | `scene_node_count` | function | game/game_317E20 | read5 | node callback: adds one to its counter (func_0033C090 counts shaders with it) |
| `func_00318760` | `scene_shader_collect` | function | game/game_317E20 | read5 | node callback: hands each igSimpleShader to func_0033C190 (a track's shader buffers) |
| `func_00318890` | `flag_test` | function | game/game_317E20 | read5 | returns whether g_game_flags bit `flag` is set (g_bit_masks); the read beside flag_set/flag_clear/flag_toggle |
| `func_003188D0` | `flag_set_number` | function | game/game_317E20 | read5 | game11's proposal kept: stores a number low bit first in a run of game flags |
| `func_003189D0` | `flag_get_number` | function | game/game_317E20 | read5 | game11's proposal kept: reads a run of game flags as a number |
| `func_00318A60` | `flag_inc_number` | function | game/game_317E20 | read5 | game11's proposal kept: adds one to such a number below its maximum |
| `func_00318C00` | `flag_dec_number` | function | game/game_317E20 | read5 | game11's proposal kept: takes one from such a number above 0 |
| `func_00318DA0` | `bitset_test` | function | game/game_317E20 | read5 | flag_test's body on a caller's byte array: (g_bit_masks[bit & 7] & bits[bit >> 3]) != 0 |
| `func_00318DD0` | `mem_print_pools` | function | game/game_317E20 | read5 | prints "currentMemPool", "defaultMemPool" and the allocated size |
| `func_00318E30` | `mem_pools_init` | function | game/game_317E20 | read5 | called once from main: makes the arena pools of g_pool_set and gives them to Alchemy's pool table and igResource |
| `func_00319510` | `pool_set_init` | function | game/game_317E20 | read5 | g_pool_set's constructor (read2 ruling: <type>_init while extern "C") |
| `func_00319570` | `pool_slot_init` | function | game/game_317E20 | read5 | constructor of the pool set's counted slot: clears its object |
| `func_00319580` | `pool_slot_delete` | function | game/game_317E20 | read5 | the slot's deleting destructor: releases its object |
| `func_003196A0` | `pool_set_make_current` | function | game/game_317E20 | read5 | stores pool `index` of the set (or its default) in g_current_mem_pool |
| `func_00319600` | `pool_set_get` | function | game/game_317E20 | read5 | returns pool `index` (0-3) of the set, or its default when that slot is empty |
| `func_00319640` | `mem_alloc_zeroed` | function | game/game_317E20 | read5 | allocates through the pool at 0x40 (the set's default) and clears the block; message and board units call it with ... |
| `func_003196E0` | `mem_can_alloc` | function | game/game_317E20 | read5 | allocates, clears and frees `size` bytes to check they fit; image_load_bmp calls it first |
| `func_00319760` | `mem_set_resource_pool` | function | game/game_317E20 | read5 | gives a pool to igResource's _dataMemoryPool and _objectMemoryPool (D_00470910), slot 2 while flag 0x4D2 is set |
| `func_00319910` | `image_copy_rect4` | function | game/game_317E20 | read5 | copies a width x height block of 4-bit pixels into a page |
| `func_00319980` | `image_copy_rect8` | function | game/game_317E20 | read5 | copies a width x height block of 8-bit pixels into a page |
| `func_00319B00` | `image_load_q` | function | game/game_317E20 | read5 | image_load's loader for the "q_"/"Q_" magic (the game's own image format; calls image_copy_rect4/8) |
| `func_0031B3A0` | `image_loader_free` | function | game/game_317E20 | read5 | releases a loader's two references and frees its buffer; called after image_load by func_0033ED40 |
| `func_0031B470` | `sprite_record_init` | function | game/game_317E20 | read5 | fills a sprite record's corners, uv rectangle, pivot, id and value index from a pixel rectangle of a page |
| `func_0031B560` | `sprite_record_get_corners` | function | game/game_317E20 | read5 | writes the record's corners moved by an alignment per axis |
| `func_0031B730` | `layer2d_model_init` | function | game/game_317E20 | read5 | the model's constructor: loads a file's images, CLUTs and sprite records (read2 ruling) |
| `func_0031BCC0` | `layer2d_model_delete` | function | game/game_317E20 | read5 | the model's deleting destructor |
| `func_0031BF50` | `layer2d_model_prefix_textures` | function | game/game_317E20 | read5 | passes each texture of a model to the visual context's slot 0x214, as scene_prefix_textures does for a scene |
| `func_0031BFF0` | `layer2d_unit_init` | function | game/game_317E20 | read5 | the unit's constructor on a model |
| `func_0031C120` | `layer2d_unit_copy` | function | game/game_317E20 | read5 | the unit's copy constructor |
| `func_0031C370` | `layer2d_unit_delete` | function | game/game_317E20 | read5 | the unit's deleting destructor |
| `func_0031C3F0` | `layer2d_unit_set_model` | function | game/game_317E20 | read5 | releases the unit's model (func_0031D720) and takes a reference to another |
| `func_0031C470` | `layer2d_unit_get_texture` | function | game/game_317E20 | read5 | returns the texture handle (model 0x30) of the unit's record's value index |
| `func_0031C4C0` | `layer2d_unit_set_flags` | function | game/game_317E20 | read5 | sets, clears or keeps flag bits 16-30 by mode and applies the mirror bits (func_002B02D0/func_002B0360) |
| `func_0031C5A0` | `layer2d_unit_update` | function | game/game_317E20 | read5 | the unit's frame in func_0031DAF0: -1 while waiting on anim_find_in_range, 0 hidden, else rebuilt |
| `func_0031C6E0` | `layer2d_unit_rebuild` | function | game/game_317E20 | read5 | recomputes the unit's corners from its record, alignment and matrices when it or a parent changed |
| `func_0031C830` | `layer2d_matrix_mul` | function | game/game_317E20 | read5 | m = m * other through func_001D9B90 (igMatrix44f multiply) |
| `func_0031C840` | `layer2d_unit_world_matrix` | function | game/game_317E20 | read5 | the unit's matrix times its parent's world matrix (parent's z dropped) |
| `func_0031C9C0` | `layer2d_unit_changed` | function | game/game_317E20 | read5 | whether the unit or one of its parents changed |
| `func_0031CBB0` | `layer2d_unit_changed_self` | function | game/game_317E20 | read5 | returns the unit's own change bits (0, 1 and 3) |
| `func_0031CBC0` | `layer2d_unit_setup` | function | game/game_317E20 | read5 | sets layer, record, position, scale and flags in one call (script ops 415180_5/_20, glyphs, sounds) |
| `func_0031CD10` | `layer2d_unit_set_scale` | function | game/game_317E20 | read5 | sets the scale in 1/256ths and the mirror bits |
| `func_0031CDB0` | `layer2d_unit_set_color` | function | game/game_317E20 | read5 | sets one colour channel (func_0031F700) or all four (func_0031FA20) |
| `func_0031CE10` | `layer2d_unit_set_alpha` | function | game/game_317E20 | read5 | sets the alpha of one channel or of all four |
| `func_0031CEE0` | `layer2d_unit_set_sprite_id` | function | game/game_317E20 | read5 | stores a value at 0xC2, the record's id at 0x58 when negative; sorting and batching compare it |
| `func_0031CF30` | `layer2d_unit_scroll_u` | function | game/game_317E20 | read5 | animates scrollU (0xC4) towards a target with func_0031D510 as clamp |
| `func_0031CFF0` | `layer2d_unit_scroll_v` | function | game/game_317E20 | read5 | animates scrollV (0xC8) towards a target with func_0031D510 as clamp |
| `func_0031D0B0` | `layer2d_unit_move_offset` | function | game/game_317E20 | read5 | sets the offset (0xCC) at once or animates it over frames |
| `func_0031D190` | `layer2d_unit_move_offset_x` | function | game/game_317E20 | read5 | animates offset.x towards a target |
| `func_0031D1C0` | `layer2d_unit_move_offset_y` | function | game/game_317E20 | read5 | animates offset.y towards a target |
| `func_0031D1F0` | `layer2d_unit_get_corners` | function | game/game_317E20 | read5 | rebuilds the unit and copies out its four corners |
| `func_0031D2A0` | `layer2d_unit_record_corners` | function | game/game_317E20 | read5 | the record's corners through the unit's matrix, less half a pixel |
| `func_0031D3A0` | `layer2d_unit_get_alpha` | function | game/game_317E20 | read5 | mean alpha of one channel or of all four |
| `func_0031D490` | `layer2d_unit_show` | function | game/game_317E20 | read5 | sets or clears flag 0x8 (shown) |
| `func_0031D4C0` | `layer2d_unit_attach_obj` | function | game/game_317E20 | read5 | sets flag bits 4-6 to 0x20, stores the type at 0xD8 and makes g_battle_mgr->objs[type]'s unit the parent |
| `func_0031D510` | `layer2d_scroll_clamp` | function | game/game_317E20 | read5 | the scroll animations' callback: keeps the value in [0, 1] |
| `func_0031D580` | `layer2d_init` | function | game/game_317E20 | read5 | the layer's constructor (read2 ruling) |
| `func_0031D610` | `layer2d_delete` | function | game/game_317E20 | read5 | the layer's deleting destructor: frees every unit and model |
| `func_0031D6D0` | `layer2d_model_release_pending` | function | game/game_317E20 | read5 | whether any model is in release state 0x2000 (scene_objects_delete waits on it) |
| `func_0031D720` | `layer2d_model_release` | function | game/game_317E20 | read5 | drops a reference to model `index`, marking or freeing it |
| `func_0031D7E0` | `layer2d_unit_create` | function | game/game_317E20 | read5 | game11's proposal kept: creates unit `index`, loading its model when no slot has the key |
| `func_0031D990` | `layer2d_unit_free` | function | game/game_317E20 | read5 | game11's proposal kept: frees unit `index` and releases its model |
| `func_0031DAF0` | `layer2d_update` | function | game/game_317E20 | read5 | game11's proposal kept: the layer's frame, from game_systems_update |
| `func_0031DC70` | `layer2d_sort_units` | function | game/game_317E20 | read5 | bubble-sorts a unit array by model, key and sprite id |
| `func_0031DD80` | `layer2d_draw` | function | game/game_317E20 | read5 | game11's proposal kept: hands the shown units to the renderer's layer list (from func_002A9E20) |
| `D_004FE0D0` | `g_layer2d` | data | data_46E620 | read5 | game10/game11's proposal kept: the 2D layer every unit function indexes |
| `D_004FE0B0` | `g_scene_geometry_list` | data | data_46E620 | read5 | the igGeometryList scene_geometry_collect fills and scene_build_render_lists walks |
| `UnkLayer2D` | `Layer2D` | type | - | read5 | the 2D layer (0x1904): unit and model pointers |
| `UnkUnit` | `Layer2DUnit` | type | - | read5 | a unit of the 2D layer (0xE0): pose, sprite of a model, flags, channels |
| `UnkModel` | `Layer2DModel` | type | - | read5 | a model of the 2D layer (0x58): images, CLUTs and sprite records of one file |
| `UnkModelRecord` | `SpriteRecord` | type | - | read5 | a model's 0x60-byte sprite: corners, uv rectangle, pivot, id |
| `UnkChannel` | `ColorChannel` | type | - | read5 | one of a unit's four colour channels (colour, dirty bits, parent channel) |
| `UnkSlotSet` | `PoolSet` | type | - | read5 | g_pool_set: default pool at 0x40, arena pools, four pool slots at 0x50 |
| `vfunc124__19igPsx2VisualContextFv` | `getLightingEnabled__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lbu $v0, 0x53C($a0)` gets igPsx2VisualContext::_bLightingEnabled (bool, 0x53C); C++ body |
| `vfunc170__17igAliasMemoryPoolFv` | `getAliasedMemoryPool__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill2 | whole body `jr $ra ; lw $v0, 0x4C($a0)` gets igAliasMemoryPool::_aliasedMemoryPool (igRef<igMemoryPool>, 0x4C); C++ body |
| `vfunc170__17igArenaMemoryPoolFv` | `getAllocedBytesHigh__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill2 | whole body `jr $ra ; ld $v0, 0x78($a0)` gets igArenaMemoryPool::_allocedBytesHigh (unsigned long, 0x78); C++ body |
| `vfunc170__18igMallocMemoryPoolFv` | `getAllocedBytesHigh__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill2 | whole body `jr $ra ; ld $v0, 0x58($a0)` gets igMallocMemoryPool::_allocedBytesHigh (unsigned long, 0x58); C++ body |
| `vfunc1B0__19igPsx2VisualContextFv` | `getMaterialSpecularState__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lbu $v0, 0x5AA($a0)` gets igPsx2VisualContext::_materialSpecularState (bool, 0x5AA); C++ body |
| `vfunc1BC__19igPsx2VisualContextFv` | `getNormalizeNormalsState__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lbu $v0, 0x55C($a0)` gets igPsx2VisualContext::_bNormalizeNormalsState (bool, 0x55C); C++ body |
| `vfunc1F8__19igPsx2VisualContextFv` | `getCurrentTex__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x150($a0)` gets igPsx2VisualContext::_currentTex (int, 0x150); C++ body |
| `vfunc238__15igVisualContextFb` | `setDitherState__15igVisualContextFb` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; sb $a1, 0x138($a0)` sets igVisualContext::_ditherState (bool, 0x138); C++ body |
| `vfunc238__19igPsx2VisualContextFb` | `setDitherState__19igPsx2VisualContextFb` | function | alchemy/alchemy_1911B0 | namefill2 | overrides vfunc238__15igVisualContextFb (slot 0x238): whole body `jr $ra ; sb $a1, 0x138($a0)` sets ... |
| `vfunc258__19igPsx2VisualContextFv` | `getBlendingEnabled__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lbu $v0, 0x408($a0)` gets igPsx2VisualContext::_bBlendingEnabled (bool, 0x408); C++ body |
| `vfunc27C__19igPsx2VisualContextFv` | `getStencilRefVal__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x4F0($a0)` gets igPsx2VisualContext::_stencilRefVal (int, 0x4F0); C++ body |
| `vfunc284__19igPsx2VisualContextFv` | `getStencilFunc__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x508($a0)` gets igPsx2VisualContext::_stencilFunc (IG_GFX_STENCIL_FUNCTION, 0x508); C++ ... |
| `vfunc2CC__19igPsx2VisualContextFv` | `getClearDepth__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lwc1 $f0, 0x37C($a0)` gets igPsx2VisualContext::_clearDepth (float, 0x37C); C++ body |
| `vfunc2D0__19igPsx2VisualContextFUi` | `setClearStencil__19igPsx2VisualContextFUi` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; sw $a1, 0x388($a0)` sets igPsx2VisualContext::_clearStencil (unsigned int, 0x388); C++ body |
| `vfunc2D4__19igPsx2VisualContextFv` | `getClearStencil__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x388($a0)` gets igPsx2VisualContext::_clearStencil (unsigned int, 0x388); C++ body |
| `vfunc2F0__15igVisualContextFv` | `getScissorType__15igVisualContextFv` | function | alchemy/alchemy_1027D0 | namefill2 | whole body `jr $ra ; lw $v0, 0x68($a0)` gets igVisualContext::_scissorType (IG_GFX_SCISSOR_TYPE, 0x68); C++ body |
| `vfunc30C__15igVisualContextFv` | `getBlendMatricesCount__15igVisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x48($a0)` gets igVisualContext::_blendMatricesCount (int, 0x48); C++ body |
| `vfunc344__19igPsx2VisualContextFv` | `getVertexBlendingEnabled__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lbu $v0, 0x3FC($a0)` gets igPsx2VisualContext::_bVertexBlendingEnabled (bool, 0x3FC); C++ body |
| `vfunc35C__19igPsx2VisualContextFv` | `getAlphaEnable__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lbu $v0, 0x3FE($a0)` gets igPsx2VisualContext::_alphaEnable (bool, 0x3FE); C++ body |
| `vfunc364__19igPsx2VisualContextFv` | `getAlphaFunc__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x400($a0)` gets igPsx2VisualContext::_alphaFunc (IG_GFX_ALPHA_FUNCTION, 0x400); C++ body |
| `vfunc36C__19igPsx2VisualContextFv` | `getAlphaVal__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lwc1 $f0, 0x404($a0)` gets igPsx2VisualContext::_alphaVal (float, 0x404); C++ body |
| `vfunc374__19igPsx2VisualContextFv` | `getClippingEnable__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lbu $v0, 0x4CC($a0)` gets igPsx2VisualContext::_clippingEnable (bool, 0x4CC); C++ body |
| `vfunc384__19igPsx2VisualContextFv` | `getShadingMode__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x4E8($a0)` gets igPsx2VisualContext::_shadingMode (IG_GFX_SHADING_MODE, 0x4E8); C++ body |
| `vfunc38C__19igPsx2VisualContextFv` | `getCullFaceEnable__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lbu $v0, 0x4F4($a0)` gets igPsx2VisualContext::_cullFaceEnable (bool, 0x4F4); C++ body |
| `vfunc394__19igPsx2VisualContextFv` | `getCullFaceMode__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x4F8($a0)` gets igPsx2VisualContext::_cullFaceMode (IG_GFX_CULL_FACE_MODE, 0x4F8); C++ ... |
| `vfunc39C__19igPsx2VisualContextFv` | `getDepthTestEnable__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lbu $v0, 0x4FD($a0)` gets igPsx2VisualContext::_depthTestEnable (bool, 0x4FD); C++ body |
| `vfunc3A4__19igPsx2VisualContextFv` | `getDepthTestFunc__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x500($a0)` gets igPsx2VisualContext::_depthTestFunc (int, 0x500); C++ body |
| `vfunc3AC__19igPsx2VisualContextFv` | `getDepthWrite__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lbu $v0, 0x4FC($a0)` gets igPsx2VisualContext::_bDepthWrite (bool, 0x4FC); C++ body |
| `vfunc3B4__19igPsx2VisualContextFv` | `getRenderMode__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x50C($a0)` gets igPsx2VisualContext::_renderMode (int, 0x50C); C++ body |
| `vfunc3BC__19igPsx2VisualContextFv` | `getFogEnable__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lbu $v0, 0x514($a0)` gets igPsx2VisualContext::_fogEnable (bool, 0x514); C++ body |
| `vfunc3C4__19igPsx2VisualContextFv` | `getFogDensity__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lwc1 $f0, 0x518($a0)` gets igPsx2VisualContext::_fogDensity (float, 0x518); C++ body |
| `vfunc3CC__19igPsx2VisualContextFv` | `getFogMode__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x51C($a0)` gets igPsx2VisualContext::_fogMode (IG_GFX_FOG_MODE, 0x51C); C++ body |
| `vfunc3DC__19igPsx2VisualContextFv` | `getFogNear__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lwc1 $f0, 0x530($a0)` gets igPsx2VisualContext::_fogNear (float, 0x530); C++ body |
| `vfunc3E4__19igPsx2VisualContextFv` | `getFogFar__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lwc1 $f0, 0x534($a0)` gets igPsx2VisualContext::_fogFar (float, 0x534); C++ body |
| `vfunc80__13igTextureAttrF19IG_GFX_TEXTURE_WRAP` | `setWrapS__13igTextureAttrF19IG_GFX_TEXTURE_WRAP` | function | alchemy/alchemy_1027D0 | namefill2 | whole body `jr $ra ; sw $a1, 0x1C($a0)` sets igTextureAttr::_wrapS (IG_GFX_TEXTURE_WRAP, 0x1C); C++ body |
| `vfunc80__15igParticleArrayFf` | `setParticleLifeStart__15igParticleArrayFf` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; swc1 $f12, 0x14($a0)` sets igParticleArray::_particleLifeStart (float, 0x14); C++ body |
| `vfunc80__16igPointSpriteExtF24IG_GFX_SPRITE_SIZE_SPACE` | `setSpriteSizeSpace__16igPointSpriteExtF24IG_GFX_SPRITE_SIZE_SPACE` | function | alchemy/alchemy_1027D0 | namefill2 | whole body `jr $ra ; sw $a1, 0x24($a0)` sets igPointSpriteExt::_spriteSizeSpace (IG_GFX_SPRITE_SIZE_SPACE, 0x24); C++ ... |
| `vfunc80__21igTextureFunctionAttrFQ221igTextureFunctionAttr21TEXTURE_FUNCTION_TYPE` | `setFunctionType__21igTextureFunctionAttrFQ221igTextureFunctionAttr21TEXTURE_FUNCTION_TYPE` | function | alchemy/alchemy_1027D0 | namefill2 | whole body `jr $ra ; sw $a1, 0x24($a0)` sets igTextureFunctionAttr::_functionType (TEXTURE_FUNCTION_TYPE, 0x24); C++ ... |
| `vfunc80__8igThreadFv` | `getFunction__8igThreadFv` | function | alchemy/alchemy_1169E0 | namefill2 | whole body `jr $ra ; lw $v0, 0x28($a0)` gets igThread::_function (void*, 0x28); C++ body |
| `vfunc88__11igLongTimerFv` | `getIsStopped__11igLongTimerFv` | function | alchemy/alchemy_1169E0 | namefill2 | whole body `jr $ra ; lbu $v0, 0x20($a0)` gets igLongTimer::_isStopped (bool, 0x20); C++ body |
| `vfunc88__15igParticleArrayFv` | `getParticleLifeStart__15igParticleArrayFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lwc1 $f0, 0x14($a0)` gets igParticleArray::_particleLifeStart (float, 0x14); C++ body |
| `vfunc88__8igThreadFv` | `getArg__8igThreadFv` | function | alchemy/alchemy_1169E0 | namefill2 | whole body `jr $ra ; lw $v0, 0x1C($a0)` gets igThread::_arg (void*, 0x1C); C++ body |
| `vfunc8C__15igParticleArrayFv` | `getParticleLifeEnd__15igParticleArrayFv` | function | alchemy/alchemy_1027D0 | namefill2 | whole body `jr $ra ; lwc1 $f0, 0x18($a0)` gets igParticleArray::_particleLifeEnd (float, 0x18); C++ body |
| `vfunc8C__18igTimeTransform1_5Ff` | `setScaleFloat__18igTimeTransform1_5Ff` | function | alchemy/alchemy_1DDC30 | namefill2 | whole body `jr $ra ; swc1 $f12, 0x30($a0)` sets igTimeTransform1_5::_scaleFloat (float, 0x30); C++ body |
| `vfunc8C__21igStencilFunctionAttrFUi` | `setReadMask__21igStencilFunctionAttrFUi` | function | alchemy/alchemy_1027D0 | namefill2 | whole body `jr $ra ; sw $a1, 0x18($a0)` sets igStencilFunctionAttr::_readMask (unsigned int, 0x18); C++ body |
| `vfunc90__17igAliasMemoryPoolFv` | `getAlignment__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill2 | slot 0x90 pure in igMemoryPool; all 4 overrides are the same accessor (as vfunc90__17igAliasMemoryPoolFv: whole body ... |
| `vfunc90__17igArenaMemoryPoolFv` | `getAlignment__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill2 | slot 0x90 pure in igMemoryPool; all 4 overrides are the same accessor (as vfunc90__17igAliasMemoryPoolFv: whole body ... |
| `vfunc90__17igStackMemoryPoolFv` | `getAlignment__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill2 | slot 0x90 pure in igMemoryPool; all 4 overrides are the same accessor (as vfunc90__17igAliasMemoryPoolFv: whole body ... |
| `vfunc90__18igMallocMemoryPoolFv` | `getAlignment__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill2 | slot 0x90 pure in igMemoryPool; all 4 overrides are the same accessor (as vfunc90__17igAliasMemoryPoolFv: whole body ... |
| `vfunc90__18igTimeTransform1_5Fv` | `getScaleFloat__18igTimeTransform1_5Fv` | function | alchemy/alchemy_1DDC30 | namefill2 | whole body `jr $ra ; lwc1 $f0, 0x30($a0)` gets igTimeTransform1_5::_scaleFloat (float, 0x30); C++ body |
| `vfunc90__21igStencilFunctionAttrFUi` | `setWriteMask__21igStencilFunctionAttrFUi` | function | alchemy/alchemy_1027D0 | namefill2 | whole body `jr $ra ; sw $a1, 0x14($a0)` sets igStencilFunctionAttr::_writeMask (unsigned int, 0x14); C++ body |
| `vfunc90__8igThreadFv` | `getStack__8igThreadFv` | function | alchemy/alchemy_1169E0 | namefill2 | whole body `jr $ra ; lw $v0, 0x20($a0)` gets igThread::_stack (void*, 0x20); C++ body |
| `vfuncB0__19igTransformSequenceFv` | `getQuatList__19igTransformSequenceFv` | function | alchemy/alchemy_1DDC30 | namefill2 | whole body `jr $ra ; lw $v0, 0xC($a0)` gets igTransformSequence::_quatList (igRef<igQuaternionfList>, 0xC); C++ body |
| `vfuncE8__22igTransformSequence1_5Fv` | `getDrivenChannels__22igTransformSequence1_5Fv` | function | alchemy/alchemy_1DDC30 | namefill2 | whole body `jr $ra ; lbu $v0, 0x48($a0)` gets igTransformSequence1_5::_drivenChannels (unsigned char, 0x48); C++ body |
| `vfuncEC__19igPsx2VisualContextFv` | `getVertexArray__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x3AC($a0)` gets igPsx2VisualContext::_pVertexArray (igRef<igPsx2VertexArray1_1>, 0x3AC) ... |
| `vfuncF0__19igPsx2VisualContextFv` | `getIndexArray__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | namefill2 | whole body `jr $ra ; lw $v0, 0x3B0($a0)` gets igPsx2VisualContext::_pIndexArray (igRef<igIndexArray>, 0x3B0); C++ body |
| `vfuncF0__22igTransformSequence1_5Fl` | `setKeyframeTimeOffset__22igTransformSequence1_5Fl` | function | alchemy/alchemy_1DDC30 | namefill2 | whole body `jr $ra ; sd $a1, 0x50($a0)` sets igTransformSequence1_5::_keyframeTimeOffset (long, 0x50); C++ body |
| `vfuncF8__22igTransformSequence1_5Fl` | `setAnimationDuration__22igTransformSequence1_5Fl` | function | alchemy/alchemy_1DDC30 | namefill2 | whole body `jr $ra ; sd $a1, 0x58($a0)` sets igTransformSequence1_5::_animationDuration (long, 0x58); C++ body |
| `vfuncFC__22igTransformSequence1_5Fv` | `getAnimationDuration__22igTransformSequence1_5Fv` | function | alchemy/alchemy_1DDC30 | namefill2 | whole body `jr $ra ; ld $v0, 0x58($a0)` gets igTransformSequence1_5::_animationDuration (long, 0x58); C++ body |
| `func_0031DE60` | `layer2d_step_model_phases` | function | game/game_31DE60 | read7 | steps model flag bits 13-15 from 1 to 2 and 2 to 3 |
| `func_0031DED0` | `layer2d_draw_units` | function | game/game_31DE60 | read7 | sorts units, cuts batches on texture/sprite/key/flag changes, draws each with func_0031E0E0 |
| `func_0031E0E0` | `layer2d_draw_unit_batch` | function | game/game_31DE60 | read7 | sole callee per batch of func_0031DED0 (vertex base, count); asm, read from callers |
| `func_0031E9E0` | `layer2d_find_unit_by_model_id` | function | game/game_31DE60 | read7 | first unit whose model id (model 0x04) matches; game10's unitmgr_find_unit_by_model_id with read5's layer2d_ prefix |
| `func_0031EAF0` | `layer2d_find_slot_by_model_id` | function | game/game_31DE60 | read7 | same search returning the slot index; game10's unitmgr_find_slot_by_model_id with the layer2d_ prefix |
| `func_0031EA60` | `layer2d_free_slot_below` | function | game/game_31DE60 | read7 | highest NULL unit slot below count (capped 0x4FF), else -1 |
| `func_0031EAB0` | `layer2d_free_slot` | function | game/game_31DE60 | read7 | highest NULL unit slot of 0x500, else -1 |
| `func_0031EB70` | `layer2d_create` | function | game/game_31DE60 | read7 | new 0x1904 + layer2d_init into g_layer2d (proposed-names row, game10/types2) |
| `func_0031EBB0` | `layer2d_destroy` | function | game/game_31DE60 | read7 | layer2d_delete + free of g_layer2d, pointer cleared (proposed-names row) |
| `func_0031EC00` | `layer2d_unit_new_wave` | function | game/game_31DE60 | read7 | new zeroed 0x10-byte wave block (span, amplitude, phase) into unit 0xDC, read by func_0031EC60 |
| `func_0031EFE0` | `unit_wave_init` | function | game/game_31DE60 | read7 | memset of the 0x10-byte wave block |
| `func_0031F010` | `unit_wave_delete` | function | game/game_31DE60 | read7 | stops the wave block's animations, frees when (s16)flags > 0 |
| `func_0031F070` | `unit_wave_set_shape` | function | game/game_31DE60 | read7 | anim_value_start on the wave's span (0x04) and amplitude (0x08), ORs flags |
| `func_0031F0F0` | `unit_wave_set_phase` | function | game/game_31DE60 | read7 | func_002B4E30 on the wave phase (0x0C) from start to target over frames |
| `func_0031F700` | `colornode_set_color` | function | game/game_31DE60 | read7 | sets or animates one ColorChannel colour (type 2), marks dirty |
| `func_0031F820` | `colornode_mark_dirty` | function | game/game_31DE60 | read7 | animation callback of func_0031F700: node bits \|= 1 |
| `func_0031FA10` | `rgba_init` | function | game/game_31DE60 | read7 | empty out-of-line constructor of the 4-byte colour colornode_get_color uses |
| `func_0031FA20` | `colornode4_set_color` | function | game/game_31DE60 | read7 | four nodes set or animated (type 14) to one colour |
| `func_0031FC20` | `colornode4_set_colors` | function | game/game_31DE60 | read7 | four nodes set or animated to four colours |
| `func_0031FD70` | `colornode4_mark_dirty` | function | game/game_31DE60 | read7 | animation callback of the four-node setters: bit 0 on four nodes |
| `func_0031FDB0` | `store_s32` | function | game/game_31DE60 | read7 | whole body *slot = value; called from script ops and draw code |
| `func_0031FF90` | `light_set_rect` | function | game/game_31DE60 | read7 | memcpy/animate 16 bytes at light 0x00 (proposed-names row, game10) |
| `func_003200A0` | `light_set_color` | function | game/game_31DE60 | read7 | colour 0 of the light; alpha 0 clears its on bit (proposed-names row) |
| `func_00320250` | `light_set_colors` | function | game/game_31DE60 | read7 | four colours of the light (proposed-names row) |
| `func_00320430` | `light_set_alpha` | function | game/game_31DE60 | read7 | keeps the colour, calls func_003200A0 with a new alpha (proposed-names row) |
| `func_003204E0` | `light_set_blend` | function | game/game_31DE60 | read7 | light flags bits 29-30 replaced |
| `func_00320530` | `light_set_list` | function | game/game_31DE60 | read7 | light 0x24 clamped to 63, passed as scene_add_quad's list |
| `func_00320610` | `light_set_pass` | function | game/game_31DE60 | read7 | light 0x28, passed as scene_add_quad's light index |
| `func_00320810` | `scene_lights_update` | function | game/game_31DE60 | read7 | called each frame from game_systems_update: colour copy and animating bit |
| `func_00320930` | `scene_lights_draw` | function | game/game_31DE60 | read7 | scene_add_quad per light that is on, z 318 |
| `func_00321910` | `scene_unbind_arrays` | function | game/game_31DE60 | read7 | visual context slots E4/F4 and two others set to NULL/0 |
| `func_00321990` | `scene_rebuild_traversals` | function | game/game_31DE60 | read7 | func_00321BA0 then func_003219C0 |
| `func_003219C0` | `scene_create_traversals` | function | game/game_31DE60 | read7 | creates missing igAttrSets and igFrustCullTraversals (11) |
| `func_00321BA0` | `scene_release_traversals` | function | game/game_31DE60 | read7 | the 11 traversal refs set to NULL |
| `func_00321C30` | `scene_traversal_set_mode1` | function | game/game_31DE60 | read7 | D_00441A00 mask on traversal index, state mode 1 |
| `func_00321C90` | `scene_traversal_set_mode2` | function | game/game_31DE60 | read7 | same with mode 2 |
| `func_00321D60` | `scene_traversal_set_mode0` | function | game/game_31DE60 | read7 | same with mode 0 |
| `func_00321CF0` | `scene_traversals_reset` | function | game/game_31DE60 | read7 | all 11 traversals, mode 1 |
| `func_00321DB0` | `scene_apply_frame_state` | function | game/game_31DE60 | read7 | clear colour (animation stepped), alpha state and colour 0x80 sent to the visual context |
| `func_00321EC0` | `scene_attrset_add_node` | function | game/game_31DE60 | read7 | func_00214250 on attribute set index; callers add board and stage nodes |
| `func_00321EE0` | `scene_attrset_remove_node` | function | game/game_31DE60 | read7 | func_00214590 (igGroup remove by pointer, alch336) on attribute set index |
| `func_00321F00` | `scene_fade_clear_color` | function | game/game_31DE60 | read7 | anim_value_start on the clear colour, animating bit 31 |
| `func_00321F60` | `scene_set_blend_mode` | function | game/game_31DE60 | read7 | draw flag bits 29-30 to the visual context through D_004419E0 |
| `func_00322340` | `scene_draw_object_lists` | function | game/game_31DE60 | read7 | walks the 64 object lists by command type, then empties them |
| `func_003224B0` | `scene_load_matrices` | function | game/game_31DE60 | read7 | visual context vfunc320 slots 0 and 1 with matrices 0x00 and 0x40 |
| `func_00322500` | `scene_list_append` | function | game/game_31DE60 | read7 | tail append to light list (proposed-names row) |
| `func_00322590` | `scene_list_push` | function | game/game_31DE60 | read7 | push in front, type 3 to light lists (proposed-names row) |
| `func_00322940` | `scene_draw_fullscreen_quad` | function | game/game_31DE60 | read7 | 640 x 448 rectangle through func_00316CA0 and a 4-vertex draw |
| `func_003229E0` | `sprite_init` | function | game/game_31DE60 | read7 | constructs UnkSprite's ref array, then func_00322DA0 |
| `func_00322A80` | `sprite_delete` | function | game/game_31DE60 | read7 | deleting destructor form of UnkSprite |
| `func_00322AF0` | `sprite_animate_corner_color` | function | game/game_31DE60 | read7 | func_002AFC10 on one corner colour, all four when out of range |
| `func_00322DA0` | `sprite_reset` | function | game/game_31DE60 | read7 | zero size, white transparent corners, two vertex arrays |
| `func_00322F80` | `sprite_stop_and_reset` | function | game/game_31DE60 | read7 | func_002B6000 over the sprite then func_00322DA0 |
| `func_00322FC0` | `sprite_multitex_callback` | function | game/game_31DE60 | read7 | draw callback: igMultiTextureExt blend set-up, returns 0 |
| `D_004FE0D8` | `g_scene_blend_bits` | data | data_46E620 | read7 | blend bits 29-30 last applied by scene_draw_command |
| `D_00441A00` | `g_traversal_masks` | data | data_43DB24 | read7 | 11 masks the scene's cull traversals get by index |
| `UnkDrawState` | `DrawCommand` | type | - | read7 | 0x30-byte draw command of g_scene (only this unit defines it) |
| `UnkFogSet` | `FogSet` | type | - | read7 | the scene's fog g_fog_set |
| `func_0031EC60` | `layer2d_draw_wave_unit` | function | game/game_31DE60 | read7 | draw type 1: triangle strip of (width + 1) columns offset by amplitude * sin(phase + i * span / (n - 1)) (m2c draft ... |
| `func_003230F0` | `sprite_draw` | function | game/game_31DE60 | read7 | one UnkSprite: corners through func_00316A20, then a list-63 quad with callback func_00322FC0 or a direct draw (m2c ... |
| `UnkIntNode` | `IntNode` | type | - | read8 | the int list's 12-byte node: value, previous, next (game6's handbook 3.10) |
| `UnkIntList` | `IntList` | type | - | read8 | list of IntNode values: first node and count; ctor/dtor/append/get in game_341B00 |
| `func_00341B60` | `intnode_delete_tail` | function | game/game_341B00 | read8 | deletes every node after this one (recursive on next), clears next; differs from game6's intlist_node_clear, which it ... |
| `func_00341C20` | `__dl__7IntNodeFPv` | function | game/game_341B00 | read8 | the node's operator delete (frees through func_0014F780); called after the node fields are zeroed |
| `func_00341CB0` | `intlist_append` | function | game/game_341B00 | read8 | game6 proposal kept: walks to the last node, links a new 12-byte node, returns the new count |
| `func_00341D70` | `intlist_get` | function | game/game_341B00 | read8 | game6 proposal kept: value of node index, -1 past the end |
| `D_004163C0` | `g_msg_field_handlers` | data | data_3FE1E4 | read8 | 21 handlers func_00306850 calls for message code 0x10, indexed by the code's byte 2, each appending the field's bytes |
| `D_00417200` | `g_battle_screen_ops` | data | data_416C18 | read8 | handlers func_0037B090 calls by g_script_subop with (slot buffer 0x3888, cleared text buffer 0x3988, script operands) |
| `D_00503378` | `g_command_menu_entries` | data | data_46E620 | read8 | bits of the command menu entries func_00342090 offers (4..0x400) |
| `D_00503370` | `g_command_menu_count` | data | data_46E620 | read8 | number of entries in g_command_menu_entries; sizes the menu window |
| `func_00341E40` | `msg_field_save_entries` | function | game/game_341B00 | read8 | four save entries of the side (base + save slot * 3): number, then two bytes or 0xF0 when unused |
| `func_00341FF0` | `msg_field_panel_size` | function | game/game_341B00 | read8 | the side's text window width and height (s16 positions << 8 / 32 and / 8) |
| `func_00342090` | `msg_field_command_menu` | function | game/game_341B00 | read8 | handbook gamebig5: builds the selected actor's command menu bytes |
| `func_00342700` | `msg_field_side` | function | game/game_341B00 | read8 | code 0x40 or 0x41 by g_battle_state.vars.side |
| `func_00342760` | `msg_field_cursor_element` | function | game/game_341B00 | read8 | element glyph of the cursor index, then index + 0x20 |
| `func_003427C0` | `msg_field_target_gauge` | function | game/game_341B00 | read8 | D_004FE0E0.target: owner mark 0x22/0x24, bar value * 0x1400 / max, value and max in 4 digits |
| `func_00342890` | `msg_field_attacker_gauge` | function | game/game_341B00 | read8 | same as func_003427C0 for D_004FE0E0.attacker |
| `func_00342960` | `msg_field_element_table` | function | game/game_341B00 | read8 | eight element glyphs, each with its 3-digit value from row vars.unk14E of D_004206D0 |
| `func_003429F0` | `msg_field_cell_elements` | function | game/game_341B00 | read8 | eight element glyphs with 3-digit values from the D_0041BE60 row of the cell at (D_004FE920, D_004FE922) |
| `func_00342A90` | `msg_field_cursor_cell` | function | game/game_341B00 | read8 | the cell coordinates D_004FE920, D_004FE922 as two numbers (func_0036A5B0 takes them as x, y) |
| `func_003431A0` | `msg_field_card_slot` | function | game/game_341B00 | read8 | memory-card screen: codes from g_card_manager.port and saveSlot (0x220 + slot), other offsets at the first (0) and last ... |
| `func_00349960` | `script_op_framed_box` | function | game/game_341B00 | read8 | entry of g_battle_screen_ops: framed box of the operands' size centred on the screen, then kind byte and text number |
| `func_00349C20` | `script_op_box` | function | game/game_341B00 | read8 | entry of g_battle_screen_ops: box of the operands' size (rounded up to 8) centred on the screen |
| `func_0032B590` | `actor_in_attack` | function | game/game_32B1C0 | read9 | 1 when in use and one of the four actors of D_004FE0E0 (attacker, target and the second pair) |
| `func_0032B5F0` | `actor_is_visible` | function | game/game_32B1C0 | read9 | flags 1 (in use) and 2 (shown by actor_show) |
| `func_0032B620` | `battle_attack_calc_at` | function | game/game_32B1C0 | read9 | fills the attack state's damage (0x06, types3) for an attacker placed at the cell (x, z) it is given; func_0032C250 ... |
| `func_0032C250` | `battle_attack_calc` | function | game/game_32B1C0 | read9 | func_0032B620 with the attacker's position / 10 as the cell; paired with func_0032C290 in battle_script_attack |
| `func_0032C290` | `battle_attack_roll` | function | game/game_32B1C0 | read9 | same arguments as func_0032C250, forwards attacker and target to func_0032C2A0 |
| `func_0032C2A0` | `battle_attack_roll_hits` | function | game/game_32B1C0 | read9 | rand() % 100 against 0x10 and 0x0E for the bits at 0x14, game flags 0x413-0x41C on the damage, the side's total at ... |
| `func_0032BFF0` | `battle_attack_settle` | function | game/game_32B1C0 | read9 | flags 0x427/0x429 force the hit bit per side, minimum damage 10, damage cut to the target's HP (info 0x08) with the ... |
| `func_0032C5D0` | `actors_end_turn` | function | game/game_32B1C0 | read9 | only caller battle_script_end_turn; per actor resets the colour to white, clears the evolve mark (func_003916E0) and ... |
| `func_0032D6F0` | `actor_step_to_free_cell` | function | game/game_32B1C0 | read9 | tries the four neighbouring board cells (10 units) with flag 1 and moves the actor (func_002B03F0) to the last that ... |
| `func_0032DBD0` | `actors_update_float` | function | game/game_32B1C0 | read9 | flag 0x800 counts 0x200 up to 20 then sets 0x1000; 0x1000 sets y to base + 0.2 sin(frame counter) - 0.1; first call of ... |
| `func_0032DFD0` | `actor_set_current` | function | game/game_32B1C0 | read9 | g_current_actor = g_selected_actor |
| `func_0032E000` | `actor_change_owner` | function | game/game_32B1C0 | read9 | owner 0x76 set to `to` when it is `from`; returns the old owner |
| `func_0032E100` | `actor_resolve_special` | function | game/game_32B1C0 | read9 | actor_resolve_code's codes 0xC0-0xFF (attacker, target, selected, current, D_005050B8, lowest rank) |
| `func_0032E3D0` | `actor_is_idle` | function | game/game_32B1C0 | read9 | true when anim_find_in_range finds nothing on the actor's transform (func_002B13B0) or its stage entry |
| `func_0032E550` | `board_actors_destroy` | function | game/game_32B1C0 | read9 | __destroy_arr over the 32 actors with their destructor, delete for a positive flag; registered by __sinit #15 |
| `func_0032E5B0` | `actor_init` | function | game/game_32B1C0 | read9 | the actor's constructor (handbook 3.11, actor1): pose part, matrix 0x178, 0x1C0/0x1B8, id list 0x210; read2 ruling ... |
| `func_0032E600` | `actor_pose_init` | function | game/game_32B1C0 | read9 | constructs the part at 0 of an actor: identity matrix at 0x34; only caller actor_init |
| `D_00503240` | `g_attack_streak` | data | data_46E620 | read9 | s16 per side, moved by 100 - chance on a hit and -chance on a miss in func_0032C2A0, forcing the outcome past +-150 |
| `func_0032E640` | `battle_card_find` | function | game/game_32E630 | read9 | first of the 32 battle card records with flag 1 whose byte 2 is n, else 0xFF |
| `func_0032E9E0` | `refarray_copy` | function | game/game_32E630 | read9 | grows the array to `from`'s count and copies its references (refarray_set's growth) |
| `func_0032F4B0` | `track_passing_frame` | function | game/game_32E630 | read9 | 1 when `time` lies between the track's time (virtual getTime) less g_frame_time and its time |
| `func_0032F510` | `track_check_end` | function | game/game_32E630 | read9 | 1 when the next frame passes the end at 0x94, -1 when the play mode is not 1, else 0; polled by the script wait opcodes |
| `func_00331060` | `track_set_alpha` | function | game/game_32E630 | read9 | sets or animates colour byte 3 at 0x40 (handbook 3.11) |
| `func_00331140` | `track_play_cues` | function | game/game_32E630 | read9 | plays the u16 sound ids at 0x44 at the frames at 0x48 through func_002FF330 (handbook 3.11) |
| `func_00332570` | `anim_track_last_state` | function | game/game_32E630 | read9 | the last non-null state of the animation's state list |
| `func_00331F40` | `anim_track_create_anim` | function | game/game_32E630 | read9 | builds the holder's animation, binds its two outputs, pauses the track; returns the animation |
| `func_00333090` | `clip_update` | function | game/game_32E630 | read9 | only caller stage_update; releases a finished clip (0x800), clears the state bits of a clip with 0x20\|0x40 |
| `func_003330F0` | `clip_unlock` | function | game/game_32E630 | read9 | clears bit 31 (the lock clip_release tests) and ticks a clip that has no wait |
| `func_00333140` | `clip_object` | function | game/game_32E630 | read9 | clip->refs->data[index] |
| `func_00335730` | `lightset_clear_anims` | function | game/game_32E630 | read9 | func_002B6000 over each of the set's two lights (gametwin2) |
| `func_00335580` | `lightset_remove_light` | function | game/game_32E630 | read9 | drops light `index` from the 22 attribute lists of the set, then destroys it (gamefree10) |
| `func_00335150` | `lightset_delete` | function | game/game_32E630 | read9 | the light set's deleting destructor written out (gamefree10); read2 ruling `<type>_delete` |
| `func_00334D60` | `light_delete` | function | game/game_32E630 | read9 | the light's deleting destructor (animations cleared, references released); read2 ruling |
| `func_00336300` | `scene_queue_build` | function | game/game_32E630 | read9 | called by every stage_entry_create* with the new entry; builds at once with flag 0x20 (func_00336380) or queues the ... |
| `UnkTrack` | `Track` | type | - | read9 | include/game/track.h; the base track (vtable __vt__8UnkTrack): time, speed, flags, cues |
| `UnkTimedTrack` | `TimedTrack` | type | - | read9 | game_32E630; vtable D_0046E270, drives a target object's time |
| `UnkAnimTrack` | `AnimTrack` | type | - | read9 | game_32E630; vtable D_0046E230, plays an igAnimationCombiner through its holder |
| `UnkRefArray` | `RefArray` | type | - | read9 | include/game/track.h; growable array of object references with an owner reference |
| `UnkClip` | `Clip` | type | - | read9 | include/game/track.h; the 320 0x58-byte clips of g_stage (rename5) |
| `UnkTimeTarget` | `TimeTarget` | type | - | read9 | game_32E630; the object at a timed track's 0xA8 whose virtual 0x94 takes the time |
| `UnkAnimHolder` | `AnimHolder` | type | - | read9 | game_32E630; the object at an animation track's 0xA8 holding its animation |
| `UnkBuffers` | `ShaderBuffers` | type | - | read9 | include/game/track.h; a track's igSimpleShader buffers at 0x54 (func_0033C090) |
| `func_00332D50` | `clip_start` | function | game/game_32E630 | read9 | stage_start_clip* call it; owner id to 0x24, flags \| 1 to 0x20 (handbook 3.12) |
| `func_00335790` | `stage_entry_init` | function | game/game_32E630 | read9 | the stage entry's base constructor (handbook 3.12), called by every stage_entry_create*; read2 ruling `<type>_init` |
| `func_00335D50` | `scene_teardown` | function | game/game_32E630 | read9 | loader job type 1 (func_0033BE70); resets and destroys the track at 0xCC (gamebig13) |
| `func_003362F0` | `scene_is_built` | function | game/game_32E630 | read9 | flags & 2, the flag func_00337120 and loader job type 0 set |
| `func_00336380` | `scene_build` | function | game/game_32E630 | read9 | loader job type 0 and the immediate path of func_00336300; builds the scene's track (gamebig13) |
| `func_00337120` | `scene_set_built` | function | game/game_32E630 | read9 | flags \|= 2 after func_00336380 in func_00336300 |
| `func_00337140` | `scene_poll_build` | function | game/game_32E630 | read9 | only caller stage_update; clears queued 8 and loaded 0x10 together, 0 while queued and not loaded |
| `func_003336F0` | `clip_load_data` | function | game/game_32E630 | read9 | memory file "mdl%08x" over the clip data (func_00151B50, memfile_get_meta, func_001689F0), then func_00334030 reads the ... |
| `func_00334A40` | `light_init` | function | game/game_32E630 | read9 | the light's constructor (operator_new(0x3C) then this in func_00335300); read2 ruling `<type>_init` |
| `func_00335300` | `lightset_set_light` | function | game/game_32E630 | read9 | creates light `index` and adds it to the 22 attribute lists, or animates its direction and colours (anim_value_start) |
| `func_003AEC20` | `board_marker_step` | function | game/game_3AC190 | worldh3 | steps the board marker to the next/previous actor (0-26) the mode allows, or under flag 0x491 through a start-cell ... |
| `vfunc174__17igArenaMemoryPoolFv` | `getAllocedBytesHighWithOverhead__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill3 | whole body `jr $ra ; ld $v0, 0x80($a0)` gets igArenaMemoryPool::_allocedBytesHighWithOverhead (unsigned long, 0x80) ... |
| `vfunc174__18igMallocMemoryPoolFv` | `getAllocedBytesHighWithOverhead__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill3 | whole body `jr $ra ; ld $v0, 0x60($a0)` gets igMallocMemoryPool::_allocedBytesHighWithOverhead (unsigned long, 0x60) ... |
| `vfunc54__10igDirEntryFPv` | `setRef__10igDirEntryFPv` | function | alchemy/alchemy_1169E0 | namefill3 | whole body `jr $ra ; sw $a1, 0x18($a0)` sets igDirEntry::_ref (void*, 0x18); C++ body (namefill2 pass 5 row; applies ... |
| `vfunc54__14igVertexStreamFv` | `getStream__14igVertexStreamFv` | function | alchemy/alchemy_1911B0 | namefill3 | whole body `jr $ra ; lw $v0, 0xC($a0)` gets igVertexStream::_stream (void*, 0xC); C++ body (namefill2 pass 5 row ... |
| `vfunc54__16igObjectDirEntryFPv` | `setRef__16igObjectDirEntryFPv` | function | alchemy/alchemy_1169E0 | namefill3 | overrides vfunc54__10igDirEntryFPv (slot 0x54): whole body `jr $ra ; sw $a1, 0x18($a0)` sets igDirEntry::_ref (void* ... |
| `vfunc54__18igExternalDirEntryFPv` | `setRef__18igExternalDirEntryFPv` | function | alchemy/alchemy_1169E0 | namefill3 | overrides vfunc54__10igDirEntryFPv (slot 0x54): whole body `jr $ra ; sw $a1, 0x18($a0)` sets igDirEntry::_ref (void* ... |
| `vfunc54__18igMemoryDictionaryFv` | `getCapacity__18igMemoryDictionaryFv` | function | alchemy/alchemy_1169E0 | namefill3 | whole body `jr $ra ; lw $v0, 0x8($a0)` gets igMemoryDictionary::_capacity (int, 0x8); C++ body (namefill2 pass 5 row ... |
| `vfunc58__18igMemoryDictionaryFi` | `setCapacity__18igMemoryDictionaryFi` | function | alchemy/alchemy_1169E0 | namefill3 | whole body `jr $ra ; sw $a1, 0x8($a0)` sets igMemoryDictionary::_capacity (int, 0x8); C++ body (namefill2 pass 5 row ... |
| `vfunc5C__10igSkeletonFv` | `getJointCount__10igSkeletonFv` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; lw $v0, 0x18($a0)` gets igSkeleton::_jointCount (int, 0x18); C++ body (namefill2 pass 5 row ... |
| `vfunc5C__17igTextureBindAttrFs` | `setCachedUnitID__17igTextureBindAttrFs` | function | alchemy/alchemy_1027D0 | namefill3 | overrides vfunc5C__6igAttrFs (slot 0x5C): whole body `jr $ra ; sh $a1, 0xA($a0)` sets igAttr::_cachedUnitID (short ... |
| `vfunc5C__18igTexGenMatrixAttrFs` | `setCachedUnitID__18igTexGenMatrixAttrFs` | function | alchemy/alchemy_1027D0 | namefill3 | overrides vfunc5C__6igAttrFs (slot 0x5C): whole body `jr $ra ; sh $a1, 0xA($a0)` sets igAttr::_cachedUnitID (short ... |
| `vfunc5C__18igTextureStateAttrFs` | `setCachedUnitID__18igTextureStateAttrFs` | function | alchemy/alchemy_1027D0 | namefill3 | overrides vfunc5C__6igAttrFs (slot 0x5C): whole body `jr $ra ; sh $a1, 0xA($a0)` sets igAttr::_cachedUnitID (short ... |
| `vfunc5C__19igAnimationCombinerFv` | `getHierarchyUpdated__19igAnimationCombinerFv` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; lbu $v0, 0x31($a0)` gets igAnimationCombiner::_hierarchyUpdated (bool, 0x31); C++ body (namefill2 ... |
| `vfunc5C__19igBlendFunctionAttrFs` | `setCachedUnitID__19igBlendFunctionAttrFs` | function | alchemy/alchemy_1027D0 | namefill3 | overrides vfunc5C__6igAttrFs (slot 0x5C): whole body `jr $ra ; sh $a1, 0xA($a0)` sets igAttr::_cachedUnitID (short ... |
| `vfunc5C__19igTextureMatrixAttrFs` | `setCachedUnitID__19igTextureMatrixAttrFs` | function | alchemy/alchemy_1027D0 | namefill3 | overrides vfunc5C__6igAttrFs (slot 0x5C): whole body `jr $ra ; sh $a1, 0xA($a0)` sets igAttr::_cachedUnitID (short ... |
| `vfunc5C__19igTextureUnloadAttrFs` | `setCachedUnitID__19igTextureUnloadAttrFs` | function | alchemy/alchemy_1027D0 | namefill3 | overrides vfunc5C__6igAttrFs (slot 0x5C): whole body `jr $ra ; sh $a1, 0xA($a0)` sets igAttr::_cachedUnitID (short ... |
| `vfunc5C__21igTextureFunctionAttrFs` | `setCachedUnitID__21igTextureFunctionAttrFs` | function | alchemy/alchemy_1027D0 | namefill3 | overrides vfunc5C__6igAttrFs (slot 0x5C): whole body `jr $ra ; sh $a1, 0xA($a0)` sets igAttr::_cachedUnitID (short ... |
| `vfunc5C__23igVertexBlendMatrixAttrFs` | `setCachedUnitID__23igVertexBlendMatrixAttrFs` | function | alchemy/alchemy_1027D0 | namefill3 | overrides vfunc5C__6igAttrFs (slot 0x5C): whole body `jr $ra ; sh $a1, 0xA($a0)` sets igAttr::_cachedUnitID (short ... |
| `vfunc5C__24igTextureCoordSourceAttrFs` | `setCachedUnitID__24igTextureCoordSourceAttrFs` | function | alchemy/alchemy_1027D0 | namefill3 | overrides vfunc5C__6igAttrFs (slot 0x5C): whole body `jr $ra ; sh $a1, 0xA($a0)` sets igAttr::_cachedUnitID (short ... |
| `vfunc5C__24igTextureMatrixStateAttrFs` | `setCachedUnitID__24igTextureMatrixStateAttrFs` | function | alchemy/alchemy_1027D0 | namefill3 | overrides vfunc5C__6igAttrFs (slot 0x5C): whole body `jr $ra ; sh $a1, 0xA($a0)` sets igAttr::_cachedUnitID (short ... |
| `vfunc5C__6igAttrFs` | `setCachedUnitID__6igAttrFs` | function | alchemy/alchemy_1027D0 | namefill3 | whole body `jr $ra ; sh $a1, 0xA($a0)` sets igAttr::_cachedUnitID (short, 0xA); C++ body (namefill2 pass 5 row; applies ... |
| `vfunc60__13igVertexArrayFUi` | `setUsageFlags__13igVertexArrayFUi` | function | alchemy/alchemy_1027D0 | namefill3 | whole body `jr $ra ; sw $a1, 0x14($a0)` sets igVertexArray::_usageFlags (unsigned int, 0x14); C++ body (namefill2 pass ... |
| `vfunc64__11igTraversalFl` | `setTimeLong__11igTraversalFl` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; sd $a1, 0x10($a0)` sets igTraversal::_timeLong (long, 0x10); C++ body (namefill2 pass 5 row ... |
| `vfunc64__15igPsx2SemaphoreFv` | `getInitCount__15igPsx2SemaphoreFv` | function | alchemy/alchemy_1169E0 | namefill3 | whole body `jr $ra ; lw $v0, 0x10($a0)` gets igPsx2Semaphore::_initCount (unsigned int, 0x10); C++ body (namefill2 pass ... |
| `vfunc64__17igCommonTraversalFl` | `setTimeLong__17igCommonTraversalFl` | function | alchemy/alchemy_1DDC30 | namefill3 | overrides vfunc64__11igTraversalFl (slot 0x64): whole body `jr $ra ; sd $a1, 0x10($a0)` sets igTraversal::_timeLong ... |
| `vfunc64__19igAnimationCombinerFv` | `getBoneMatrixArray__19igAnimationCombinerFv` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; lw $v0, 0x34($a0)` gets igAnimationCombiner::_boneMatrixArray (igMatrix44f*, 0x34); C++ body ... |
| `vfunc6C__10igGeometryFi` | `setFlags__10igGeometryFi` | function | alchemy/alchemy_1DDC30 | namefill3 | overrides vfunc6C__6igNodeFi (slot 0x6C): whole body `jr $ra ; sw $a1, 0x14($a0)` sets igNode::_flags (int, 0x14); C++ ... |
| `vfunc6C__15igPsx2SemaphoreFv` | `getMaxCount__15igPsx2SemaphoreFv` | function | alchemy/alchemy_1169E0 | namefill3 | whole body `jr $ra ; lw $v0, 0x14($a0)` gets igPsx2Semaphore::_maxCount (unsigned int, 0x14); C++ body (namefill2 pass ... |
| `vfunc6C__18igMemoryDictionaryFv` | `getCount__18igMemoryDictionaryFv` | function | alchemy/alchemy_1169E0 | namefill3 | whole body `jr $ra ; lw $v0, 0xC($a0)` gets igMemoryDictionary::_count (int, 0xC); C++ body (namefill2 pass 5 row ... |
| `vfunc6C__19igAnimationCombinerFv` | `getBlendMatrixArray__19igAnimationCombinerFv` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; lw $v0, 0x38($a0)` gets igAnimationCombiner::_blendMatrixArray (igMatrix44f*, 0x38); C++ body ... |
| `vfunc6C__6igNodeFi` | `setFlags__6igNodeFi` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; sw $a1, 0x14($a0)` sets igNode::_flags (int, 0x14); C++ body (namefill2 pass 5 row; applies since ... |
| `vfunc78__13igTextureAttrF21IG_GFX_TEXTURE_FILTER` | `setMagFilter__13igTextureAttrF21IG_GFX_TEXTURE_FILTER` | function | alchemy/alchemy_1027D0 | namefill3 | whole body `jr $ra ; sw $a1, 0x14($a0)` sets igTextureAttr::_magFilter (IG_GFX_TEXTURE_FILTER, 0x14); C++ body ... |
| `vfunc78__15igParticleArrayFv` | `getParticleFormat__15igParticleArrayFv` | function | alchemy/alchemy_1911B0 | namefill3 | whole body `jr $ra ; lw $v0, 0x8($a0)` gets igParticleArray::_particleFormat (igRef<igParticleFormat>, 0x8); C++ body ... |
| `vfunc78__7igImageFUi` | `setOrder__7igImageFUi` | function | alchemy/alchemy_1911B0 | namefill3 | whole body `jr $ra ; sw $a1, 0x18($a0)` sets igImage::_order (unsigned int, 0x18); C++ body (namefill2 pass 5 row ... |
| `vfunc7C__11igLongTimerFl` | `setResetTime__11igLongTimerFl` | function | alchemy/alchemy_1169E0 | namefill3 | whole body `jr $ra ; sd $a1, 0x18($a0)` sets igLongTimer::_resetTime (long, 0x18); C++ body (namefill2 pass 5 row ... |
| `vfunc7C__13igTextureAttrF21IG_GFX_TEXTURE_FILTER` | `setMinFilter__13igTextureAttrF21IG_GFX_TEXTURE_FILTER` | function | alchemy/alchemy_1027D0 | namefill3 | whole body `jr $ra ; sw $a1, 0x18($a0)` sets igTextureAttr::_minFilter (IG_GFX_TEXTURE_FILTER, 0x18); C++ body ... |
| `vfunc7C__15igParticleArrayFv` | `getCurrentTime__15igParticleArrayFv` | function | alchemy/alchemy_1911B0 | namefill3 | whole body `jr $ra ; lwc1 $f0, 0x1C($a0)` gets igParticleArray::_currentTime (float, 0x1C); C++ body (namefill2 pass 5 ... |
| `vfunc7C__15igStandardQueueFv` | `getMaxCapacity__15igStandardQueueFv` | function | alchemy/alchemy_1169E0 | namefill3 | whole body `jr $ra ; lw $v0, 0x28($a0)` gets igStandardQueue::_maxCapacity (unsigned int, 0x28); C++ body (namefill2 ... |
| `vfunc7C__16igPointSpriteExtFf` | `setSpriteSize__16igPointSpriteExtFf` | function | alchemy/alchemy_1027D0 | namefill3 | whole body `jr $ra ; swc1 $f12, 0x1C($a0)` sets igPointSpriteExt::_spriteSize (float, 0x1C); C++ body (namefill2 pass 5 ... |
| `vfunc7C__17igAliasMemoryPoolFv` | `getIsActive__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill3 | slot 0x7C pure in igMemoryPool; all 4 overrides are the same accessor (as vfunc7C__17igAliasMemoryPoolFv: whole body ... |
| `vfunc7C__17igArenaMemoryPoolFv` | `getIsActive__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill3 | slot 0x7C pure in igMemoryPool; all 4 overrides are the same accessor (as vfunc7C__17igAliasMemoryPoolFv: whole body ... |
| `vfunc7C__17igStackMemoryPoolFv` | `getIsActive__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill3 | slot 0x7C pure in igMemoryPool; all 4 overrides are the same accessor (as vfunc7C__17igAliasMemoryPoolFv: whole body ... |
| `vfunc7C__18igMallocMemoryPoolFv` | `getIsActive__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill3 | slot 0x7C pure in igMemoryPool; all 4 overrides are the same accessor (as vfunc7C__17igAliasMemoryPoolFv: whole body ... |
| `vfunc7C__20igPsx2PointSpriteExtFf` | `setSpriteSize__20igPsx2PointSpriteExtFf` | function | alchemy/alchemy_1911B0 | namefill3 | overrides vfunc7C__16igPointSpriteExtFf (slot 0x7C): whole body `jr $ra ; swc1 $f12, 0x1C($a0)` sets ... |
| `vfunc7C__21igTextureFunctionAttrFv` | `getType__21igTextureFunctionAttrFv` | function | alchemy/alchemy_1027D0 | namefill3 | whole body `jr $ra ; lw $v0, 0x1C($a0)` gets igTextureFunctionAttr::_type (TEXTURE_STAGE_TYPE, 0x1C); C++ body ... |
| `vfunc7C__24igTextureCoordSourceAttrFi` | `setTexCoordIndex__24igTextureCoordSourceAttrFi` | function | alchemy/alchemy_1027D0 | namefill3 | whole body `jr $ra ; sw $a1, 0x10($a0)` sets igTextureCoordSourceAttr::_texCoordIndex (int, 0x10); C++ body (namefill2 ... |
| `vfunc84__11igLongTimerFv` | `getResetTime__11igLongTimerFv` | function | alchemy/alchemy_1169E0 | namefill3 | whole body `jr $ra ; ld $v0, 0x18($a0)` gets igLongTimer::_resetTime (long, 0x18); C++ body (namefill2 pass 5 row ... |
| `vfunc84__13igTextureAttrF19IG_GFX_TEXTURE_WRAP` | `setWrapT__13igTextureAttrF19IG_GFX_TEXTURE_WRAP` | function | alchemy/alchemy_1027D0 | namefill3 | whole body `jr $ra ; sw $a1, 0x20($a0)` sets igTextureAttr::_wrapT (IG_GFX_TEXTURE_WRAP, 0x20); C++ body (namefill2 ... |
| `vfunc84__15igParticleArrayFf` | `setParticleLifeEnd__15igParticleArrayFf` | function | alchemy/alchemy_1911B0 | namefill3 | whole body `jr $ra ; swc1 $f12, 0x18($a0)` sets igParticleArray::_particleLifeEnd (float, 0x18); C++ body (namefill2 ... |
| `vfunc84__21igTextureFunctionAttrFv` | `getFunctionType__21igTextureFunctionAttrFv` | function | alchemy/alchemy_1027D0 | namefill3 | whole body `jr $ra ; lw $v0, 0x24($a0)` gets igTextureFunctionAttr::_functionType (TEXTURE_FUNCTION_TYPE, 0x24); C++ ... |
| `vfunc94__18igTimeTransform1_5Fl` | `setBiasLong__18igTimeTransform1_5Fl` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; sd $a1, 0x38($a0)` sets igTimeTransform1_5::_biasLong (long, 0x38); C++ body (namefill2 pass 5 ... |
| `vfunc98__17igAliasMemoryPoolFv` | `getElementSize__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill3 | slot 0x98 pure in igMemoryPool; all 4 overrides are the same accessor (as vfunc98__17igAliasMemoryPoolFv: whole body ... |
| `vfunc98__17igArenaMemoryPoolFv` | `getElementSize__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill3 | slot 0x98 pure in igMemoryPool; all 4 overrides are the same accessor (as vfunc98__17igAliasMemoryPoolFv: whole body ... |
| `vfunc98__17igStackMemoryPoolFv` | `getElementSize__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill3 | slot 0x98 pure in igMemoryPool; all 4 overrides are the same accessor (as vfunc98__17igAliasMemoryPoolFv: whole body ... |
| `vfunc98__18igMallocMemoryPoolFv` | `getElementSize__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill3 | slot 0x98 pure in igMemoryPool; all 4 overrides are the same accessor (as vfunc98__17igAliasMemoryPoolFv: whole body ... |
| `vfunc98__18igTimeTransform1_5Fv` | `getBiasLong__18igTimeTransform1_5Fv` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; ld $v0, 0x38($a0)` gets igTimeTransform1_5::_biasLong (long, 0x38); C++ body (namefill2 pass 5 ... |
| `vfunc98__8igThreadFv` | `getStackSize__8igThreadFv` | function | alchemy/alchemy_1169E0 | namefill3 | whole body `jr $ra ; lw $v0, 0x24($a0)` gets igThread::_stackSize (unsigned int, 0x24); C++ body (namefill2 pass 5 row ... |
| `vfunc9C__9igShader2Fv` | `getIsTransparent__9igShader2Fv` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; lbu $v0, 0x20($a0)` gets igShader2::_isTransparent (bool, 0x20); C++ body (namefill2 pass 5 row ... |
| `vfuncA4__22igTransformSequence1_5Fv` | `getXlateList__22igTransformSequence1_5Fv` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; lw $v0, 0x8($a0)` gets igTransformSequence::_xlateList (igRef<igVec3fList>, 0x8); C++ body ... |
| `vfuncA4__9igShader2Fv` | `getUseRenderPackage__9igShader2Fv` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; lbu $v0, 0x22($a0)` gets igShader2::_useRenderPackage (bool, 0x22); C++ body (namefill2 pass 5 ... |
| `vfuncC4__19igTransformSequenceFv` | `getScaleList__19igTransformSequenceFv` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; lw $v0, 0x10($a0)` gets igTransformSequence::_scaleList (igRef<igVec3fList>, 0x10); C++ body ... |
| `vfuncF4__22igTransformSequence1_5Fv` | `getKeyframeTimeOffset__22igTransformSequence1_5Fv` | function | alchemy/alchemy_1DDC30 | namefill3 | whole body `jr $ra ; ld $v0, 0x50($a0)` gets igTransformSequence1_5::_keyframeTimeOffset (long, 0x50); C++ body ... |
| `func_00170FC0` | `ig_arena_memory_pool_display_outstanding_allocations_block` | function | alchemy/alchemy_1169E0 | namefill3 | its string D_0042BD00, D_0042BD80, D_0042BE00, D_0042BE80, D_0042BF40 names ... |
| `func_00173C80` | `ig_arena_memory_pool_trim_arena_block` | function | alchemy/alchemy_1169E0 | namefill3 | its string D_0042CAC0, D_0042CB30, D_0042CBA0, D_0042CC10, D_0042CC90 names igArenaMemoryPool::trimArenaBlock ... |
| `func_0017DC50` | `ig_arena_memory_pool_set_pool_option_flags` | function | alchemy/alchemy_1169E0 | namefill3 | its string D_0042D510 names igArenaMemoryPool::setPoolOptionFlags ("igArenaMemoryPool::setPoolOptionFlags(E111): You ... |
| `vfunc144__17igArenaMemoryPoolFUiiiPCc` | `dump__17igArenaMemoryPoolFUiiiPCc` | function | alchemy/alchemy_1169E0 | namefill3 | its string D_0042D5D0 names igArenaMemoryPool::dump ("igArenaMemoryPool::dump() (E87) Could not open file (%s) for ... |
| `vfunc144__18igMallocMemoryPoolFUiiiPCc` | `dump__18igMallocMemoryPoolFUiiiPCc` | function | alchemy/alchemy_1169E0 | namefill3 | its string D_0042EA30 names igMallocMemoryPool::dump ("igMallocMemoryPool::dump() Could not open file (%s) for ... |
| `vfunc64__17igArenaMemoryPoolFv` | `trim__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill3 | its string D_0042CA80 names igArenaMemoryPool::trim ("igArenaMemoryPool::trim(E76): Arena block list data corrupted.") |
| `vfunc6C__9igIGBFileFPCc` | `readFile__9igIGBFileFPCc` | function | alchemy/alchemy_1169E0 | namefill3 | its string D_00429F10 names igIGBFile::readFile ("igIGBFile::readFile(%s) - unable to read this oldversion of igb file ... |
| `func_002AE590` | `stage_entry_get_next` | function | game/game_2AB7A0 | namefill3 | whole body `return entry->next;` on StageEntry::next (src/game/game_2AB7A0.c) |
| `vfunc144__17igAliasMemoryPoolFUiiiPCc` | `dump__17igAliasMemoryPoolFUiiiPCc` | function | alchemy/alchemy_1169E0 | namefill3 | same virtual (slot 0x144 of igMemoryPool) as igArenaMemoryPool::dump and igMallocMemoryPool::dump, named by their ... |
| `vfunc144__17igStackMemoryPoolFUiiiPCc` | `dump__17igStackMemoryPoolFUiiiPCc` | function | alchemy/alchemy_1169E0 | namefill3 | same virtual (slot 0x144 of igMemoryPool) as igArenaMemoryPool::dump and igMallocMemoryPool::dump, named by their ... |
| `vfunc64__12igMemoryPoolFv` | `trim__12igMemoryPoolFv` | function | alchemy/alchemy_1169E0 | namefill3 | the virtual igArenaMemoryPool::trim overrides (slot 0x64), named by its string D_0042CA80 ... |
| `func_003BC880` | `ai_create` | function | game/game_3BC880 | read10 | creates g_battle_ai (operator new, func_003BC960) when there is none; called by script_op_415E80_0/8 |
| `func_003BC920` | `ai_destroy` | function | game/game_3BC880 | read10 | deletes g_battle_ai through func_003BC9A0(ai, 1) and clears the pointer |
| `func_003BC960` | `battle_ai_init` | function | game/game_3BC880 | read10 | BattleAI constructor: clears the move list and count (read2 ruling: <type>_init while extern "C") |
| `func_003BC9A0` | `battle_ai_delete` | function | game/game_3BC880 | read10 | BattleAI deleting destructor: operator delete when flags > 0 (read2 ruling) |
| `func_003BE560` | `ai_terrain_element` | function | game/game_3BC880 | read10 | the element whose terrain bonuses summed over every board cell are highest; ai_reset stores it at 0x2FC6 |
| `func_003C4080` | `ai_weigh_attack_criteria` | function | game/game_3BC880 | read10 | ai_eval_criterion for criteria 0x10-0x1D with weights, then clears them for actors with no attack move; the twin of ... |
| `func_003C5880` | `ai_dist_own_master` | function | game/game_3BC880 | read10 | handbook (game40): \|dx\|+\|dz\| tiles from an actor to its own side's master, 999 when not live |
| `func_003C5980` | `ai_dist_enemy_master` | function | game/game_3BC880 | read10 | handbook (game40): the same distance to the other side's master |
| `UnkAI` | `BattleAI` | type | - | read10 | the AI state at g_battle_ai (0x2FD4 bytes: per-actor criterion scores, the move list) |
| `UnkAIMove` | `AIMove` | type | - | read10 | an 8-byte candidate move in BattleAI (actor, target, x, z, flags, score) |
| `UnkAIParam` | `AISettings` | type | - | read10 | an actor's 0x2E-byte AI settings record in g_battle_state (kind, level nibble, order lists) |
| `func_003C12F0` | `ai_crit00_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[0] (value handler of criterion 0) |
| `func_003C1300` | `ai_crit00_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[0] (score handler of criterion 0) |
| `func_003C1310` | `ai_crit01_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[1] (value handler of criterion 1) |
| `func_003C1330` | `ai_crit01_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[1] (score handler of criterion 1) |
| `func_003C13B0` | `ai_crit02_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[2] (value handler of criterion 2) |
| `func_003C13D0` | `ai_crit02_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[2] (score handler of criterion 2) |
| `func_003C1450` | `ai_crit03_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[3] (value handler of criterion 3) |
| `func_003C1480` | `ai_crit03_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[3] (score handler of criterion 3) |
| `func_003C1500` | `ai_crit04_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[4] (value handler of criterion 4) |
| `func_003C1510` | `ai_crit04_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[4] (score handler of criterion 4) |
| `func_003C1590` | `ai_crit05_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[5] (value handler of criterion 5) |
| `func_003C15A0` | `ai_crit05_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[5] (score handler of criterion 5) |
| `func_003C1620` | `ai_crit06_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[6] (value handler of criterion 6) |
| `func_003C1630` | `ai_crit06_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[6] (score handler of criterion 6) |
| `func_003C16B0` | `ai_crit07_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[7] (value handler of criterion 7) |
| `func_003C16C0` | `ai_crit07_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[7] (score handler of criterion 7) |
| `func_003C16E0` | `ai_crit08_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[8] (value handler of criterion 8) |
| `func_003C16F0` | `ai_crit08_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[8] (score handler of criterion 8) |
| `func_003C1710` | `ai_crit09_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[9] (value handler of criterion 9) |
| `func_003C1720` | `ai_crit09_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[9] (score handler of criterion 9) |
| `func_003C1740` | `ai_crit10_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[10] (value handler of criterion 10) |
| `func_003C1750` | `ai_crit10_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[10] (score handler of criterion 10) |
| `func_003C17E0` | `ai_crit11_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[11] (value handler of criterion 11) |
| `func_003C17F0` | `ai_crit11_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[11] (score handler of criterion 11) |
| `func_003C18C0` | `ai_crit12_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[12] (value handler of criterion 12) |
| `func_003C18D0` | `ai_crit12_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[12] (score handler of criterion 12) |
| `func_003C1900` | `ai_crit13_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[13] (value handler of criterion 13) |
| `func_003C1910` | `ai_crit13_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[13] (score handler of criterion 13) |
| `func_003C1930` | `ai_crit14_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[14] (value handler of criterion 14) |
| `func_003C1950` | `ai_crit14_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[14] (score handler of criterion 14) |
| `func_003C1960` | `ai_crit15_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[15] (value handler of criterion 15) |
| `func_003C1970` | `ai_crit15_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[15] (score handler of criterion 15) |
| `func_003C1980` | `ai_crit16_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[16] (value handler of criterion 16) |
| `func_003C1B60` | `ai_crit16_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[16] (score handler of criterion 16) |
| `func_003C1B80` | `ai_crit17_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[17] (value handler of criterion 17) |
| `func_003C1B90` | `ai_crit17_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[17] (score handler of criterion 17) |
| `func_003C1BA0` | `ai_crit18_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[18] (value handler of criterion 18) |
| `func_003C1BB0` | `ai_crit18_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[18] (score handler of criterion 18) |
| `func_003C1C30` | `ai_crit19_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[19] (value handler of criterion 19) |
| `func_003C1C40` | `ai_crit19_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[19] (score handler of criterion 19) |
| `func_003C1CD0` | `ai_crit20_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[20] (value handler of criterion 20) |
| `func_003C1CE0` | `ai_crit20_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[20] (score handler of criterion 20) |
| `func_003C1E80` | `ai_crit21_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[21] (value handler of criterion 21) |
| `func_003C1E90` | `ai_crit21_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[21] (score handler of criterion 21) |
| `func_003C2040` | `ai_crit22_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[22] (value handler of criterion 22) |
| `func_003C2050` | `ai_crit22_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[22] (score handler of criterion 22) |
| `func_003C22A0` | `ai_crit23_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[23] (value handler of criterion 23) |
| `func_003C2430` | `ai_crit23_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[23] (score handler of criterion 23) |
| `func_003C24B0` | `ai_crit24_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[24] (value handler of criterion 24) |
| `func_003C24C0` | `ai_crit24_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[24] (score handler of criterion 24) |
| `func_003C2680` | `ai_crit25_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[25] (value handler of criterion 25) |
| `func_003C2690` | `ai_crit25_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[25] (score handler of criterion 25) |
| `func_003C2780` | `ai_crit26_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[26] (value handler of criterion 26) |
| `func_003C2790` | `ai_crit26_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[26] (score handler of criterion 26) |
| `func_003C2890` | `ai_crit27_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[27] (value handler of criterion 27) |
| `func_003C28A0` | `ai_crit27_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[27] (score handler of criterion 27) |
| `func_003C2AC0` | `ai_crit28_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[28] (value handler of criterion 28) |
| `func_003C2AD0` | `ai_crit28_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[28] (score handler of criterion 28) |
| `func_003C2AE0` | `ai_crit29_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[29] (value handler of criterion 29) |
| `func_003C2AF0` | `ai_crit29_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[29] (score handler of criterion 29) |
| `func_003C2B00` | `ai_crit30_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[30] (value handler of criterion 30) |
| `func_003C2B10` | `ai_crit30_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[30] (score handler of criterion 30) |
| `func_003C2B20` | `ai_crit31_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[31] (value handler of criterion 31) |
| `func_003C2B30` | `ai_crit31_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[31] (score handler of criterion 31) |
| `func_003C2B40` | `ai_crit32_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[32] (value handler of criterion 32) |
| `func_003C2B80` | `ai_crit32_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[32] (score handler of criterion 32) |
| `func_003C2C00` | `ai_crit33_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[33] (value handler of criterion 33) |
| `func_003C2C10` | `ai_crit33_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[33] (score handler of criterion 33) |
| `func_003C2C90` | `ai_crit34_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[34] (value handler of criterion 34) |
| `func_003C2CB0` | `ai_crit34_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[34] (score handler of criterion 34) |
| `func_003C2D30` | `ai_crit35_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[35] (value handler of criterion 35) |
| `func_003C2D50` | `ai_crit35_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[35] (score handler of criterion 35) |
| `func_003C2DD0` | `ai_crit36_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[36] (value handler of criterion 36) |
| `func_003C2E00` | `ai_crit36_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[36] (score handler of criterion 36) |
| `func_003C2E80` | `ai_crit37_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[37] (value handler of criterion 37) |
| `func_003C2E90` | `ai_crit37_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[37] (score handler of criterion 37) |
| `func_003C2F10` | `ai_crit38_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[38] (value handler of criterion 38) |
| `func_003C2F20` | `ai_crit38_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[38] (score handler of criterion 38) |
| `func_003C3020` | `ai_crit39_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[39] (value handler of criterion 39) |
| `func_003C3030` | `ai_crit39_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[39] (score handler of criterion 39) |
| `func_003C3120` | `ai_crit40_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[40] (value handler of criterion 40) |
| `func_003C3130` | `ai_crit40_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[40] (score handler of criterion 40) |
| `func_003C31D0` | `ai_crit41_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[41] (value handler of criterion 41) |
| `func_003C31E0` | `ai_crit41_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[41] (score handler of criterion 41) |
| `func_003C33D0` | `ai_crit42_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[42] (value handler of criterion 42) |
| `func_003C33E0` | `ai_crit42_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[42] (score handler of criterion 42) |
| `func_003C33F0` | `ai_crit43_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[43] (value handler of criterion 43) |
| `func_003C3400` | `ai_crit43_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[43] (score handler of criterion 43) |
| `func_003C3410` | `ai_crit44_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[44] (value handler of criterion 44) |
| `func_003C34E0` | `ai_crit44_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[44] (score handler of criterion 44) |
| `func_003C3560` | `ai_crit45_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[45] (value handler of criterion 45) |
| `func_003C3570` | `ai_crit45_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[45] (score handler of criterion 45) |
| `func_003C3580` | `ai_crit46_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[46] (value handler of criterion 46) |
| `func_003C3590` | `ai_crit46_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[46] (score handler of criterion 46) |
| `func_003C35A0` | `ai_crit47_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[47] (value handler of criterion 47) |
| `func_003C35B0` | `ai_crit47_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[47] (score handler of criterion 47) |
| `func_003C35C0` | `ai_crit48_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[48] (value handler of criterion 48) |
| `func_003C35D0` | `ai_crit48_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[48] (score handler of criterion 48) |
| `func_003C3720` | `ai_crit49_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[49] (value handler of criterion 49) |
| `func_003C3730` | `ai_crit49_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[49] (score handler of criterion 49) |
| `func_003C37C0` | `ai_crit50_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[50] (value handler of criterion 50) |
| `func_003C37D0` | `ai_crit50_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[50] (score handler of criterion 50) |
| `func_003C37F0` | `ai_crit51_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[51] (value handler of criterion 51) |
| `func_003C3800` | `ai_crit51_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[51] (score handler of criterion 51) |
| `func_003C3850` | `ai_crit52_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[52] (value handler of criterion 52) |
| `func_003C3860` | `ai_crit52_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[52] (score handler of criterion 52) |
| `func_003C3870` | `ai_crit53_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[53] (value handler of criterion 53) |
| `func_003C3880` | `ai_crit53_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[53] (score handler of criterion 53) |
| `func_003C3890` | `ai_crit54_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[54] (value handler of criterion 54) |
| `func_003C38A0` | `ai_crit54_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[54] (score handler of criterion 54) |
| `func_003C38B0` | `ai_crit55_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[55] (value handler of criterion 55) |
| `func_003C38C0` | `ai_crit55_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[55] (score handler of criterion 55) |
| `func_003C38D0` | `ai_crit56_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[56] (value handler of criterion 56) |
| `func_003C38E0` | `ai_crit56_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[56] (score handler of criterion 56) |
| `func_003C38F0` | `ai_crit57_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[57] (value handler of criterion 57) |
| `func_003C3900` | `ai_crit57_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[57] (score handler of criterion 57) |
| `func_003C3910` | `ai_crit58_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[58] (value handler of criterion 58) |
| `func_003C3920` | `ai_crit58_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[58] (score handler of criterion 58) |
| `func_003C3930` | `ai_crit59_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[59] (value handler of criterion 59) |
| `func_003C3940` | `ai_crit59_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[59] (score handler of criterion 59) |
| `func_003C3950` | `ai_crit60_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[60] (value handler of criterion 60) |
| `func_003C3960` | `ai_crit60_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[60] (score handler of criterion 60) |
| `func_003C3970` | `ai_crit61_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[61] (value handler of criterion 61) |
| `func_003C3980` | `ai_crit61_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[61] (score handler of criterion 61) |
| `func_003C3990` | `ai_crit62_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[62] (value handler of criterion 62) |
| `func_003C39A0` | `ai_crit62_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[62] (score handler of criterion 62) |
| `func_003C39B0` | `ai_crit63_value` | function | game/game_3BC880 | read10 | g_ai_value_funcs[63] (value handler of criterion 63) |
| `func_003C39C0` | `ai_crit63_score` | function | game/game_3BC880 | read10 | g_ai_score_funcs[63] (score handler of criterion 63) |
| `func_003BC9F0` | `ai_select_actors` | function | game/game_3BC880 | read10 | fills BattleAI.actorIds with the live, affordable actors of the sides and kinds in its mask, 0xFFFF after |
| `func_002E85E0` | `script_op_script_select` | function | game/game_2E7D50 | read11 | pad picks a message file (0x10/0x40) and a script (0x1000/0x8000) in a window, then script_start |
| `func_002E9000` | `script_op_actor_create` | function | game/game_2E7D50 | read11 | entry 2 of jtbl_00415F00: new card id regs[5] in battle slot regs[4], func_0038D180, sets g_current_actor |
| `script_op_415F10_6` | `script_op_edit_board_size` | function | game/game_2E7D50 | read11 | pad changes the board's width/height (1..99) shown in window 0 and sets the size on 0x4000 |
| `script_op_415F10_18` | `script_op_board_stage_rebuild` | function | game/game_2E7D50 | read11 | stops g_board->slot's stage entry and creates a new one from func_00361BA0's list |
| `script_op_415F10_21` | `script_op_board_clear_heights` | function | game/game_2E7D50 | read11 | sets every board cell's height to 0 |
| `func_002F1650` | `script_op_battle_init` | function | game/game_2E7D50 | read11 | sub-op 0 sets the battle state defaults (names, 500 points, settings bits), 1/2 clear the block; flags 0x4DC/0x4A7 |
| `func_002F2300` | `script_op_flag_change` | function | game/game_2E7D50 | read11 | operand flag: below 0x8000 flag_clear, 0x8000 flag_set, 0xC000 flag_toggle |
| `func_002F2380` | `script_op_flag_set_number` | function | game/game_2E7D50 | read11 | only call: flag_set_number(first, count, value) from the operands |
| `func_002F23E0` | `script_op_flag_inc_dec_number` | function | game/game_2E7D50 | read11 | flag_inc_number when the operand has bit 15, else flag_dec_number |
| `func_002F2450` | `script_op_flag_jump` | function | game/game_2E7D50 | read11 | flag_test on the operand, jumps by the s16 offset (bit 15 inverts the test) |
| `func_002F29D0` | `script_op_flag_jump_far` | function | game/game_2E7D50 | read11 | script_op_flag_jump with an s32 offset |
| `func_002F2500` | `script_op_flag_compare_jump` | function | game/game_2E7D50 | read11 | flag_get_number compared with the operand (equal/different/above/below by bits 14-15), jumps by the s16 offset |
| `func_002F2640` | `script_op_random_jump` | function | game/game_2E7D50 | read11 | rand_n over the count of s16 offsets up to 0xFFFF, jumps by the one picked |
| `func_002F28F0` | `script_op_weighted_random_jump` | function | game/game_2E7D50 | read11 | rand_n over the summed u16 weights, script_jump_table to the entry picked |
| `func_002F2710` | `script_op_scene_rebuild` | function | game/game_2E7D50 | read11 | step 0 destroys board, layer2d and stage slots, waits for clips and scene objects, step 7 creates them again |
| `script_op_415F80_0` | `script_op_card_find_save` | function | game/game_2E7D50 | read11 | card commands 0 (port 0, then port 1 in step 2), 2 info and 6 read save image, with the error retries |
| `script_op_415F80_1` | `script_op_card_error_jump` | function | game/game_2E7D50 | read11 | jumps by the entry whose key is g_card_manager's error (0xFF any) |
| `script_op_415F80_2` | `script_op_card_format_if_needed` | function | game/game_2E7D50 | read11 | card command 2 (info); on error 7 (unformatted) command 3 (format) |
| `script_op_415F80_3` | `script_op_card_unformat` | function | game/game_2E7D50 | read11 | card command 4 (unformat) and waits |
| `script_op_415F80_4` | `script_op_card_load_battle` | function | game/game_2E7D50 | read11 | command 8 reads the record's file, then copies the record over g_battle_state (error 5 when empty) |
| `script_op_415F80_5` | `script_op_card_save_battle` | function | game/game_2E7D50 | read11 | writes the battle state to card record unk010 and its save-image entry (commands 12/8, 9, 5; game101's draft) |
| `script_op_415F80_6` | `script_op_card_scan_files` | function | game/game_2E7D50 | read11 | reads the card files three records at a time into the save image's 27 entries |
| `script_op_415F80_7` | `script_op_card_read_save` | function | game/game_2E7D50 | read11 | card commands 2 and 6 (read the save image), error 6 becomes 8 below 0x115 free |
| `script_op_415F80_8` | `script_op_card_close` | function | game/game_2E7D50 | read11 | card command 1 (no port) and card_buffer_free |
| `script_op_415F80_10` | `script_op_card_save_reset` | function | game/game_2E7D50 | read11 | card_save_reset and g_card_manager.saveSlot = 0 |
| `script_op_415F80_11` | `script_op_card_select_port` | function | game/game_2E7D50 | read11 | card command 0 (select port) with the operand byte or a side's cursor |
| `script_op_415F80_12` | `script_op_card_list_input` | function | game/game_2E7D50 | read11 | pad handler of the card file list (game99): cursor rows, page D_0050A25C, branches |
| `script_op_415F80_14` | `script_op_card_pick_record` | function | game/game_2E7D50 | read11 | record (cursor, page) into D_0050A260, branches on empty (0xFF) |
| `script_op_415F80_15` | `script_op_play_time_reset` | function | game/game_2E7D50 | read11 | only call: card_play_time_reset |
| `script_op_415F80_16` | `script_op_play_time_start` | function | game/game_2E7D50 | read11 | only call: card_play_time_start |
| `script_op_415F80_17` | `script_op_play_time_stop` | function | game/game_2E7D50 | read11 | only call: card_play_time_stop |
| `script_op_415F80_18` | `script_op_msg_load_files` | function | game/game_2E7D50 | read11 | steps load message files of groups 4 and 0xE through msg_group_load |
| `script_op_415F80_19` | `script_op_context_save` | function | game/game_2E7D50 | read11 | copies the battle state head, script stack, depth and position into D_00492460 |
| `script_op_415F80_20` | `script_op_context_restore` | function | game/game_2E7D50 | read11 | puts D_00492460's script position or battle state back (script_op_context_save's pair) |
| `script_op_415F80_22` | `script_op_card_write_save` | function | game/game_2E7D50 | read11 | card_sum_write on g_save_image, card commands 2 and 5 (write save image) |
| `script_op_415F80_23` | `script_op_side_set_cursor` | function | game/game_2E7D50 | read11 | sets sides[op0]->base (the list cursor, game99) and unk0A from the operands |
| `script_op_415F80_24` | `script_op_card_delete_file` | function | game/game_2E7D50 | read11 | card commands 2 and 12 (delete file) for g_card_manager.unk010 |
| `script_op_415F80_25` | `script_op_set_round` | function | game/game_2E7D50 | read11 | g_battle_state.vars.round = next script byte |
| `script_op_415F80_26` | `script_op_card_buffer_alloc` | function | game/game_2E7D50 | read11 | only call: card_buffer_alloc |
| `script_op_415F80_27` | `script_op_card_var` | function | game/game_2E7D50 | read11 | copies between a script variable and a card manager value or save-image entry byte |
| `D_00492460` | `g_script_saved` | data | data_46E620 | read11 | UnkScriptSave written by script_op_415F80_19, read back by script_op_415F80_20 |
| `UnkScriptSave` | `ScriptSave` | type | - | read11 | battle state head, script stack, position and depth saved by script_op_415F80_19 |
| `func_002DF9B0` | `script_op_pads` | function | game/game_2DF9B0 | read12 | sub-opcode dispatcher through jtbl_00415DF0; all three handlers act on g_pads |
| `script_op_415DF0_2` | `script_op_pads_set_flags` | function | game/game_2DF9B0 | read12 | whole body pads_set_flags(&g_pads, u16 operand, mode byte) |
| `func_002DFB10` | `script_op_vibrate` | function | game/game_2DF9B0 | read12 | sub-opcode dispatcher through jtbl_00415E00; both handlers call pad_vibrate |
| `script_op_415E00_0` | `script_op_vibrate_start` | function | game/game_2DF9B0 | read12 | pad_vibrate(&g_pads, slot, frames as ns, b) and return 1 |
| `func_002DFD00` | `script_op_jump_if_held` | function | game/game_2DF9B0 | read12 | script_jump_table(0, 3) while the 16-bit mask is held (g_pad->held, 0x100) |
| `func_002DFD70` | `script_op_jump_if_pressed` | function | game/game_2DF9B0 | read12 | script_jump_table(0, 3) when the 16-bit mask is pressed (g_pad->pressed, 0x102) |
| `func_002DFDE0` | `script_op_wait` | function | game/game_2DF9B0 | read12 | waits a 16-bit operand on g_script_wait, counted down by g_frame_time |
| `func_002DFED0` | `script_op_wait_button` | function | game/game_2DF9B0 | read12 | returns 0x80 until the mask is pressed; skipped by g_script_options.skipWait |
| `func_002DFF50` | `script_op_wait_or_button` | function | game/game_2DF9B0 | read12 | timed wait like func_002DFDE0 that a pressed mask ends early; skipped by skipWait |
| `func_002E00C0` | `script_op_quit` | function | game/game_2DF9B0 | read12 | whole body app_request_quit(); return 0x81 |
| `func_002E00E0` | `script_op_battle` | function | game/game_2DF9B0 | read12 | sub-opcode dispatcher through jtbl_004410D0 (128 battle handlers, battle_script_begin first) |
| `script_op_4410D0_2` | `script_op_next_player` | function | game/game_2DF9B0 | read12 | whole body g_battle_state.vars.side++ (g_battle_player) |
| `script_op_4410D0_3` | `script_op_jump_on_turn` | function | game/game_2DF9B0 | read12 | walks 3-byte entries (offset, turn) until the turn or 0xFF matches, then jumps |
| `script_op_4410D0_4` | `script_op_jump_if_attack_actor` | function | game/game_2DF9B0 | read12 | jumps when the attacker's (bit 7: target's) g_board_actors index equals the operand |
| `script_op_4410D0_5` | `script_op_jump_if_attack_pair` | function | game/game_2DF9B0 | read12 | jumps when both the attacker's and the target's indices equal op[2], op[3] |
| `script_op_4410D0_6` | `script_op_jump_on_turn_compare` | function | game/game_2DF9B0 | read12 | compares vars.round with op[3] (0 ==, 1 <=, 2 >=) and jumps on a match |
| `script_op_4410D0_7` | `script_op_current_from_selected` | function | game/game_2DF9B0 | read12 | copies g_selected_actor into D_00503230.current; also jumps on bit 0 of the card byte 0x11 |
| `script_op_4410D0_13` | `script_op_jump_on_target_hp` | function | game/game_2DF9B0 | read12 | compares the target's HP * 100 with percent * full HP (0x138); op[0] picks above or not |
| `script_op_4410D0_14` | `script_op_actor_save_pose` | function | game/game_2DF9B0 | read12 | copies the current actor's cur position, rotation, scale and flags to saved, flags \| 3 |
| `script_op_4410D0_19` | `script_op_actors_remove_all` | function | game/game_2DF9B0 | read12 | actor_remove(0..31), returns 0x81 |
| `script_op_4410D0_21` | `script_op_jump_on_actor_hp` | function | game/game_2DF9B0 | read12 | as func_002E0A80 for an actor code (actor_resolve_code), only for a live actor |
| `script_op_4410D0_22` | `script_op_select_current` | function | game/game_2DF9B0 | read12 | whole body g_selected_actor = D_00503230.current |
| `script_op_4410D0_23` | `script_op_actor_fade_remove` | function | game/game_2DF9B0 | read12 | step 0 func_00377C20(actor, 100, 0, 30, 0); step 1 actor_remove once actor_is_idle |
| `script_op_4410D0_33` | `script_op_jump_on_attack_mode` | function | game/game_2DF9B0 | read12 | jumps through a 2-byte table indexed by the attack flags' mode (bits 5-6), absolute |
| `script_op_4410D0_39` | `script_op_jump_if_current_actor` | function | game/game_2DF9B0 | read12 | jumps when op[3] (0xFF: the current actor) is D_00503230.current |
| `script_op_4410D0_51` | `script_op_actors_settle` | function | game/game_2E1850 | read12 | lowers each actor above its cell height through func_003777F0 until none moves (handbook) |
| `script_op_4410D0_55` | `script_op_actors_end_turn` | function | game/game_2E1850 | read12 | whole body actors_end_turn(); return 1 |
| `script_op_4410D0_58` | `script_op_actor_find_next` | function | game/game_2E1850 | read12 | steps D_0049B898 to the next live visible actor of an owner, stores it as selected, else jumps |
| `script_op_4410D0_64` | `script_op_jump_on_hp_left` | function | game/game_2E1850 | read12 | HP minus the attacker state's damage (0x06 or 0x0A), as percent of full HP, below op[2]: jump |
| `script_op_4410D0_76` | `script_op_jump_on_survivor` | function | game/game_2E1850 | read12 | tests which of attacker and target still have HP (card u16 0x08) and jumps on a match |
| `script_op_4410D0_78` | `script_op_jump_on_player` | function | game/game_2E1850 | read12 | jumps when vars.side & 3 equals op[2] & 3 (bit 7 negates) |
| `script_op_4410D0_81` | `script_op_jump_if_selected_index` | function | game/game_2E1850 | read12 | jumps (absolute offset) when g_selected_actor equals op[0] |
| `script_op_4410D0_95` | `script_op_attack_settle` | function | game/game_2E1850 | read12 | battle_attack_settle on the attacker's or the target's state and actor |
| `script_op_4410D0_97` | `script_op_attack_set_actor` | function | game/game_2E1850 | read12 | makes op[1] the attacker or the target (op[0]), copying op[2]'s 0x1C4 attack index |
| `script_op_4410D0_105` | `script_op_jump_on_attack_flag` | function | game/game_2E1850 | read12 | tests attack flag bits 1, 2, 7 or flags2 bit 0 against the operand's bit 7, script_jump_table(0, 3) |
| `script_op_4410D0_106` | `script_op_attack_copy_pose` | function | game/game_2E1850 | read12 | sets attacker2/target2 from an actor code and copies the attacker's or target's pose to it |
| `script_op_4410D0_110` | `script_op_attack_recalc` | function | game/game_2E1850 | read12 | battle_attack_calc and battle_attack_roll on attackerState with attack id 0, returns 0x81 |
| `D_004FE0E0` | `g_attack` | data | data_46E620 | read12 | the UnkAttack object (attacker, target, side states, flags); replaces proposed g_attacker/g_target, which are its first ... |
| `D_0049B898` | `g_actor_iter` | data | data_46E620 | read12 | the actor index script_op_4410D0_58 steps through (only user) |
| `UnkAttack` | `BattleAttack` | type | - | read12 | the attack in progress at D_004FE0E0 (battle_script_attack fills it) |
| `UnkSlotState` | `AttackSideState` | type | - | read12 | one side's attack state in UnkAttack (attackerState, targetState; damage at 0x06) |
| `UnkAttackFlags` | `AttackFlags` | type | - | read12 | UnkAttack.flags: mode bits 5-6 and the side bits 3-4 the attack opcodes test |
| `script_op_4410D0_32` | `script_op_jump_on_attack_hit` | function | game/game_2DF9B0 | read12 | func_002DE550 entry 0 when the acting side state hit bit (battle_attack_roll_hits) is set, 1 for a hit in mode 2, 2 for ... |
| `script_op_4410D0_42` | `script_op_jump_if_actor_hit` | function | game/game_2DF9B0 | read12 | jumps when the coded actor is the target of a hitting attackerState or the attacker of a hitting targetState |
| `func_002B8320` | `script_op_layer2d` | function | game/game_2B7750 | namefill4 | dispatcher of jtbl_00415180 by g_script_subop: all 25 non-empty handlers create, free, set up, colour or move units of ... |
| `func_002C36D0` | `script_op_stage` | function | game/game_2C3500 | namefill4 | dispatcher of D_00415470 by g_script_subop: 29 of 30 handlers find a stage entry of g_stage by id (special_id_get ... |
| `func_002C7AA0` | `script_op_memfile` | function | game/game_2C3500 | namefill4 | dispatcher of D_004154F0 by g_script_subop: its two handlers add a named memory file to g_stage (memfile_add) and free ... |
| `func_002DFB10` | `script_op_vibrate` | function | game/game_2DF9B0 | namefill4 | dispatcher of jtbl_00415E00 by g_script_subop: both handlers vibrate a controller of g_pads (pad_vibrate; entry 1 waits ... |
| `func_002E4CE0` | `script_op_ai` | function | game/game_2E2C60 | namefill4 | dispatcher of jtbl_00415E80 by g_script_subop: its handlers reset and weigh the battle AI (ai_reset, ai_weigh_criteria ... |
| `func_002F6DD0` | `script_op_audio` | function | game/game_2F5850 | namefill4 | dispatcher of jtbl_00416070 by g_script_subop: its handlers start songs (g_current_song), sounds and voices through ... |
| `func_002F9B00` | `script_op_msg` | function | game/game_2F9AF0 | namefill4 | dispatcher of jtbl_00416200 by g_script_subop: its handlers load and free a message group, set, fill and reset the ... |
| `func_002FB070` | `script_op_timer` | function | game/game_2F9AF0 | namefill4 | dispatcher of D_00416260 by g_script_subop: handlers 1-5 set, wait on, jump on and randomise the script timer ... |
| `func_002FBB20` | `script_op_options` | function | game/game_2F9AF0 | namefill4 | dispatcher of jtbl_004162C0 by g_script_subop: all three handlers set or clear bits of option byte 1 of ... |
| `func_002FBD00` | `script_op_scene` | function | game/game_2F9AF0 | namefill4 | dispatcher of jtbl_004162D0 by g_script_subop: its handlers set the scene's lights ... |
| `func_0038A860` | `script_op_actorset` | function | game/game_385700 | namefill4 | dispatcher of jtbl_00459650 by g_script_subop: handlers 0-19 build and walk the actor set g_actor_set ... |
| `func_002BE200` | `script_op_camera` | function | game/game_2BB7A0 | namefill4 | dispatcher of jtbl_00415300 by g_script_subop: every non-empty handler sets the camera g_camera, its nodes ... |
| `vfunc74__15igParticleArrayFv` | `getMaxNum__15igParticleArrayFv` | function | alchemy/alchemy_1911B0 | namefill4 | whole body `jr $ra ; lw $v0, 0xC($a0)` gets igParticleArray::_maxNum (unsigned int, 0xC); C++ body |
| `vfunc74__15igStandardQueueFv` | `getCapacity__15igStandardQueueFv` | function | alchemy/alchemy_1169E0 | namefill4 | whole body `jr $ra ; lw $v0, 0x18($a0)` gets igStandardQueue::_capacity (unsigned int, 0x18); C++ body |
| `vfunc74__16igPsx2ScissorExtFv` | `getScissorEnable__16igPsx2ScissorExtFv` | function | alchemy/alchemy_1911B0 | namefill4 | whole body `jr $ra ; lbu $v0, 0x18($a0)` gets igPsx2ScissorExt::_scissorEnable (bool, 0x18); C++ body |
| `func_001717B0` | `ig_arena_memory_pool_check_heap` | function | alchemy/alchemy_1169E0 | namefill4 | the outer check: igArenaMemoryPool::vfunc180 calls it; reports checkHeap E69/E70 (D_0042C370 "No arena block list" ... |
| `func_00171970` | `ig_arena_memory_pool_check_heap_block` | function | alchemy/alchemy_1169E0 | namefill4 | checks one arena block of that list (pool, index, start, end): its strings are checkHeap E71-E75 ... |
| `D_0046E580` | `__vt__13ParticleArray` | data | game/game_3D4F40_vtables | cdraft1 | the vtable instantiateVtable__13ParticleArrayFv returns |
| `func_002A9A00` | `scene_light_fade` | function | game/game_2A7270 | cdraft1 | fades light 7 of the scene light set by the flag byte at 0x18474 |
| `func_00343490` | `msg_buf_put_clamped_digits` | function | game/game_341B00 | cdraft1 | writes a clamped number as digits into a message buffer |
| `func_003BCB90` | `ai_add_walk_moves` | function | game/game_3BC880 | read13 | adds a flags-3 move per stop of the actor's move pattern (byte 0x152) it can reach; returns the count |
| `func_003BD170` | `ai_add_attack_moves` | function | game/game_3BC880 | read13 | adds flags-5/0x15 moves for actors and bit-0x100 cells in the attack pattern (byte 0x153) from (x, z); returns the count |
| `func_003BE380` | `ai_build_moves` | function | game/game_3BC880 | read13 | stay, walk (func_003BCB90) and attack (func_003BD170) moves of each listed actor into list 0 or 1 (counts 0x2FC0/0x2FC2) |
| `func_003C3BD0` | `ai_build_side1_moves` | function | game/game_3BC880 | read13 | ai_select_actors(ai, 0x15) then func_003BE380(ai, 0) |
| `func_003BE720` | `ai_build_threat_map` | function | game/game_3BC880 | read13 | clears cell bytes 4-7, adds terrain damage, counts each enemy's attack reach into cell byte 4 and its 0x142 into ... |
| `func_003C0DB0` | `ai_pick_enemy` | function | game/game_3BC880 | read13 | other side's actor by mode 0 master slot, 1 nearest, 2 lowest D_005097C0 byte 0x10E+i; *out, returns 1 or 0 |
| `func_003D2490` | `ai_reach_map` | function | game/game_3BC880 | read13 | per-round BFS over the move pattern: cell halfword 0 moves to reach, halfword 2 moves until attackable |
| `ai_enemy_reach_steps` | `ai_enemy_attack_moves` | function | game/game_3BC880 | read13 | reads halfword 2 of func_003D2490's map, the moves until the cell can be attacked (replaces read10's reach reading) |
| `D_00417050` | `g_range_patterns` | data | data_416C18 | read13 | pointers to step lists (dx, dz, flags 0x40 stop, 0x80 passes func_0036BF10 cells; parent step) indexed by actor bytes ... |
| `D_004170B0` | `g_range_pattern_counts` | data | data_416C18 | read13 | step count of each g_range_patterns list |
| `UnkReachCell` | `ReachCell` | type | - | read13 | a cell of func_003D2490's map (moves, attackMoves) |
| `func_003CB120` | `ai_rank_attackers` | function | game/game_3BC880 | read13 | per actor the % of the enemies' 0x138 its damage (battle_attack_calc_at) would take, at D_005097C0+0xEE+i, ranked ... |
| `func_003C4230` | `ai_weigh_walk_criteria` | function | game/game_3BC880 | read13 | ai_eval_criterion for 32-45, cleared for actors with no walk move (flags 1\|2); like ai_weigh_attack_criteria for 16-29 |
| `func_003C5A80` | `ai_update_setting_kinds` | function | game/game_3BC880 | read13 | per live actor of the side, moves its AISettings kind (0x948) to 1, 0xB or back to 0 by threat, counts and func_00395040 |
| `script_op_416100_0` | `script_op_obj_create` | function | game/game_2F8650 | read14 | recreates manager object op[0] at (op[1..2], op[3..4]) through func_00305BF0 with message op[5..6] of group 0xF as its ... |
| `script_op_416100_1` | `script_op_obj_move_to` | function | game/game_2F8650 | read14 | passes object op[0] and the signed x, y at op[1..4] to func_003061A0, the call script_op_416100_9 uses with position + ... |
| `script_op_416100_3` | `script_op_obj_delete` | function | game/game_2F8650 | read14 | func_00305D00(mgr, n) on object op[0]: the slot removal the manager's destructor runs for slots 0-63 |
| `script_op_416100_7` | `script_op_obj_set_layer` | function | game/game_2F8650 | read14 | func_00309B60(obj, op[1]) moves the object's units to the new layer byte (handbook) |
| `script_op_416100_8` | `script_op_side_copy` | function | game/game_2F8650 | read14 | copies side record op[0] over side record op[1] |
| `script_op_416100_9` | `script_op_objs_move_by` | function | game/game_2F8650 | read14 | objects op[0]..op[1] get func_003061A0 with their x, y plus the signed deltas op[2..5] |
| `script_op_416100_11` | `script_op_obj_place_relative` | function | game/game_2F8650 | read14 | sets object op[0]'s base object to op[1] and places it at an offset from one of the base's edges (op[2] nibbles) |
| `script_op_416100_12` | `script_op_obj_fit_window` | function | game/game_2F8650 | read14 | resizes the object's message window to its text width and height, at least op[1..2] by op[3..4] |
| `script_op_416100_13` | `script_op_obj_find_free` | function | game/game_2F8650 | read14 | stores battle_find_free_obj() in the script reference op[0] (script_set_ref) |
| `script_op_416100_14` | `script_op_obj_attach_actor` | function | game/game_2F8650 | read14 | stores actor_resolve_code(op[1]) as the object's actor byte (0x13B0), sets flag 0x10 (follow the actor, handbook) and ... |
| `script_op_416100_46` | `script_op_obj_jump_if_exists` | function | game/game_2F8650 | read14 | jumps by the signed 16-bit op[1..2] when manager object op[0] is not NULL |
| `script_op_416100_62` | `script_op_load_card_models` | function | game/game_2F8650 | read14 | multi-step: loads the models of 16 card records of g_battle_state into 2D layer slots 0x34-0x43 (layer2d_unit_create) |
| `script_op_416200_0` | `script_op_msg_load_group` | function | game/game_2F9AF0 | read14 | two-step: loads message file op[2..3] of group op[1] and installs it as page op[0] with msg_group_load |
| `script_op_416200_1` | `script_op_msg_show` | function | game/game_2F9AF0 | read14 | msg_get then msg_window_set_text on panel op[0] at the operand position |
| `script_op_416200_2` | `script_op_msg_clear` | function | game/game_2F9AF0 | read14 | msg_buf_clear on panel op[0]'s text buffer |
| `script_op_416200_3` | `script_op_msg_put_number` | function | game/game_2F9AF0 | read14 | appends a byte, 16-bit or 32-bit operand to panel op[0]'s text (msg_buf_put_u16/u32) |
| `script_op_416200_4` | `script_op_msg_wait` | function | game/game_2F9AF0 | read14 | two-step: waits for panel op[0]'s text to finish (msg_is_end, msg_window_wait_page) |
| `script_op_416200_5` | `script_op_msg_set_flags` | function | game/game_2F9AF0 | read14 | ors in or ands panel op[0]'s flags with the 32-bit operand, by op[1] |
| `script_op_416200_6` | `script_op_msg_move` | function | game/game_2F9AF0 | read14 | stores op[1..2], op[3..4] as panel op[0]'s position (0x1A20/0x1A22) |
| `script_op_416200_7` | `script_op_msg_reset` | function | game/game_2F9AF0 | read14 | msg_window_reset on panel op[0] |
| `script_op_416200_8` | `script_op_msg_free_group` | function | game/game_2F9AF0 | read14 | msg_group_free(msgs, op[0]), the undo of script_op_416200_0 |
| `script_op_416200_14` | `script_op_msg_wait_page_end` | function | game/game_2F9AF0 | read14 | waits for character 0x1E/0x1F in panel op[0], then for the op[1..2] countdown, then hides the cursor |
| `func_002FA6D0` | `script_op_side` | function | game/game_2F9AF0 | read14 | sub-opcode dispatcher (g_script_subop) over the 8 side-display handlers script_op_416240_0-7 |
| `script_op_416240_0` | `script_op_side_setup` | function | game/game_2F9AF0 | read14 | func_00378140 (side list setup) from op[1..11], then func_00378300 on its five channels |
| `script_op_416240_3` | `script_op_side_jump_table` | function | game/game_2F9AF0 | read14 | jumps through the 16-bit offset table after the opcode, indexed by the side's byte 0x0C |
| `script_op_416240_4` | `script_op_side_clear` | function | game/game_2F9AF0 | read14 | func_00378280(op[0]), proposed BattleSide_clear |
| `script_op_416240_5` | `script_op_side_set_channels` | function | game/game_2F9AF0 | read14 | func_00378300 for each channel whose bit is set in op[1], three operand bytes each |
| `script_op_416240_6` | `script_op_side_var_copy` | function | game/game_2F9AF0 | read14 | copies a side's 16-bit field to or from a script variable (*g_script_vars) by bit 7 of op[1] |
| `script_op_416260_1` | `script_op_timer_set` | function | game/game_2F9AF0 | read14 | sets g_script_timer to the signed 16-bit operand (proposed-names agrees) |
| `script_op_416260_2` | `script_op_timer_wait` | function | game/game_2F9AF0 | read14 | returns 0x80 while g_script_timer is below the operand |
| `script_op_416260_5` | `script_op_timer_set_random` | function | game/game_2F9AF0 | read14 | g_script_timer = a rand_n value between the two signed 16-bit operands |
| `script_op_416280_0` | `script_op_textbuf_clear` | function | game/game_2F9AF0 | read14 | creates (msg_buf_init) or clears (msg_buf_clear) the two text buffers of slot op[0] |
| `script_op_416280_8` | `script_op_textbuf_put_byte` | function | game/game_2F9AF0 | read14 | appends op[1] to slot op[0]'s text buffer, creating it when missing |
| `script_op_416280_9` | `script_op_textbuf_put_u16` | function | game/game_2F9AF0 | read14 | msg_buf_put_u16 on slot op[0]'s text buffer, creating it when missing |
| `script_op_416280_10` | `script_op_textbuf_put_u32` | function | game/game_2F9AF0 | read14 | msg_buf_put_u32 on slot op[0]'s text buffer, creating it when missing |
| `script_op_4162D0_0` | `script_op_scene_light_fade` | function | game/game_2F9AF0 | read14 | scene_light_fade(op[0], op[1..2]) |
| `script_op_4162D0_1` | `script_op_scene_fade_wait` | function | game/game_2F9AF0 | read14 | returns 0x80 until func_002A9B80() reports the fade done, as script_op_4162C0_2 waits after scene_light_fade |
| `script_op_4162D0_2` | `script_op_scene_light_color` | function | game/game_2F9AF0 | read14 | light_set_color(7, rgba op[1..4], time op[5..6]) after setting the scene's 0x18474 mode byte from op[0] |
| `script_op_4162D0_7` | `script_op_scene_objects_reload` | function | game/game_2F9AF0 | read14 | multi-step: scene_objects_delete until done, waits, then scene_objects_create; returns 0x81 |
| `script_op_416260_3` | `script_op_timer_jump_if_nonneg` | function | game/game_2F9AF0 | read14 | script_jump_table(0, 2) when g_script_timer is 0 or more, otherwise steps over |
| `script_op_416260_4` | `script_op_timer_jump_if_below` | function | game/game_2F9AF0 | read14 | script_jump_table(0, 4) while g_script_timer is below the signed 16-bit operand |
| `D_0049BB58` | `g_card_model_slot` | data | data_46E620 | read14 | script_op_416100_62's pass counter 0-15: layer slot 0x34 + n |
| `D_0049BB60` | `g_card_model_record` | data | data_46E620 | read14 | script_op_416100_62's card record index (from 0 or 16 by g_battle_player) |
| `D_0049BB68` | `g_card_model_id` | data | data_46E620 | read14 | script_op_416100_62's card id, loaded with func_002B17D0(0, 7, id) and keyed id 0x70000 |
| `D_0049BB70` | `g_msg_load_handle` | data | data_46E620 | read14 | script_op_416200_0's file load handle (func_002B17D0, polled with func_002B1F30) |
| `D_0049BB78` | `g_msg_page_wait` | data | data_46E620 | read14 | script_op_416200_14's f32 countdown, minus g_frame_time per frame |
| `func_00333160` | `camera_path_compare` | function | game/game_32E630 | cdraft2 | sort compare of camera graph paths by the number after "Camera" in the last node's name |
| `func_002A89A0` | `debugfont_set_glyph_uvs` | function | game/game_2A7270 | cdraft2 | fills the debug font's 128 glyph cells' texture coordinates |
| `func_00331E40` | `setMode__9AnimTrackFUi` | function | game/game_32E630 | cdraft2 | slot 0x14 of __vt__9AnimTrack (TimedTrack's is setMode__10TimedTrackFUi); needs the C name changed with it |
| `func_0033D360` | `texture_free_clut_handles` | function | game/game_33D360 | read15 | frees the CLUT set's context handles through the visual context (handbook, gamefresh17) |
| `func_0033D510` | `texture_set_cluts_with_handles` | function | game/game_33D360 | read15 | holds a CLUT list and handles already made, first CLUT current (types9) |
| `func_0033D660` | `texture_drop_cluts` | function | game/game_33D360 | read15 | drops the CLUT list and handle references, clears flag bit 2 |
| `func_0033D810` | `image2d_rect_reset` | function | game/game_33D360 | read15 | zeroes a textured rectangle's corners (w 1.0), grey corner colours, no texture |
| `func_0033DB70` | `image2d_rect_release` | function | game/game_33D360 | read15 | counts the rectangle's texture down (func_0033CFC0), deletes it at 0, then resets the rectangle |
| `func_0033D7B0` | `image2d_rect_destroy` | function | game/game_33D360 | read15 | deleting destructor of a rectangle (release, then free when flags > 0); passed to the array delete |
| `func_0033D8E0` | `image2d_rect_setup` | function | game/game_33D360 | read15 | sets bounds, four corners and a texture cut from the image (func_0033CD70) once |
| `func_0033DA90` | `image2d_rect_copy` | function | game/game_33D360 | read15 | copies a rectangle into an unused one and counts its texture reference (types9) |
| `func_0033DBE0` | `image2d_rect_set_cluts` | function | game/game_33D360 | read15 | hands a CLUT list on to the rectangle's texture (func_0033D0B0) |
| `func_0033DC70` | `image2d_rect_transform` | function | game/game_33D360 | read15 | rectangle corners relative to a position, transformed by a matrix (func_001DB8C0) |
| `func_0033E320` | `image2d_rect_draw` | function | game/game_33D360 | read15 | writes the rectangle's four vertices and appends a CLUT-textured quad draw command (gamefresh17) |
| `func_0033EC40` | `image2d_reset` | function | game/game_33D360 | read15 | resets an unused object: grey colour slots, its pose, depth 318 |
| `func_0033E5C0` | `image2d_init` | function | game/game_33D360 | read15 | UnkLight's constructor (extern C, read2 ruling): image2d_reset on the object |
| `func_0033F5C0` | `image2d_rects_dealloc` | function | game/game_33D360 | read15 | the deallocator func_0033F4F0 passes to the array delete (func_0014F780) |
| `func_0033F4F0` | `image2d_free` | function | game/game_33D360 | read15 | stops its animation, releases and deletes its rectangles, counts it out of D_005032D8, resets it |
| `func_0033E690` | `image2d_is_animating` | function | game/game_33D360 | read15 | in use and an animation runs on the entry's address range (anim_find_in_range) |
| `func_0033E6D0` | `image2d_get_corners` | function | game/game_33D360 | read15 | copies the corner of each rectangle at a corner of the object's area to out |
| `func_0033E930` | `image2d_texture_bytes` | function | game/game_33D360 | read15 | sums width x height x depth / 8 of every rectangle's texture (gamefree5) |
| `func_0033E9C0` | `image2d_set_visible` | function | game/game_33D360 | read15 | sets or clears flag 8, the bit func_00340390 needs to draw it |
| `func_0033EA00` | `image2d_set_flags` | function | game/game_33D360 | read15 | replaces, sets or clears flag bits 16-30 like layer2d_unit_set_flags (game93) |
| `func_0033EB10` | `image2d_set_level` | function | game/game_33D360 | read15 | clamps to 0-63 and stores the draw level scene_list_push uses |
| `func_0033EB40` | `image2d_set_color` | function | game/game_33D360 | read15 | sets one or all four colour slots through colornode_set_color, flag 0x40000 |
| `func_0033ED40` | `image2d_load` | function | game/game_33D360 | read15 | builds an object from an id: image_load, rectangles cut by func_0033C690, live count D_005032D8 (func_00340090) |
| `func_0033F3A0` | `image2d_copy` | function | game/game_33D360 | read15 | copies a live object with the same id into an unused one, rectangle by rectangle |
| `func_0033FA90` | `colornode_changed_bits` | function | game/game_33D360 | read15 | returns bits 0-1 of a colour node's word at 4, its change marks (handbook line 506) |
| `func_0033F8A0` | `colornode_list_changed` | function | game/game_33D360 | read15 | tests a whole colour list for change marks (gamefresh21) |
| `func_0033FC60` | `image2d_run_script` | function | game/game_33D360 | read15 | runs the object's script with its frame wait at 0xA0 (gamefresh21) |
| `func_0033FAA0` | `image2d_update_pose` | function | game/game_33D360 | read15 | updates the object's pose and matrix (gamefresh21) |
| `func_0033F5D0` | `image2d_update` | function | game/game_33D360 | read15 | per-frame update: script, pose, colours to each rectangle (gamefresh21) |
| `func_0033FBD0` | `image2d_draw` | function | game/game_33D360 | read15 | draws each rectangle's CLUT quad (image2d_rect_draw) |
| `func_00340090` | `image2d_load_or_copy` | function | game/game_33D360 | read15 | copies a live object with the same id (func_0033F3A0) or loads a new one (func_0033ED40) |
| `func_003402E0` | `image2d_bank_update` | function | game/game_33D360 | read15 | game_systems_update calls it: updates entries at stage 0 (func_0033F5D0), frees those past stage 2 (func_00340150) |
| `func_00340390` | `image2d_bank_queue_draw` | function | game/game_33D360 | read15 | pushes each drawable object to the renderer's list at its level (gamefree5) |
| `func_00340450` | `image2d_bank_step_stages` | function | game/game_33D360 | read15 | moves entries at stage 1 or 2 (flags bits 13-15) to the next stage, like layer2d_step_model_phases |
| `func_003404D0` | `image2d_bank_draw_quads` | function | game/game_33D360 | read15 | draws the CLUT quads of the shown objects with flag 0x100000 |
| `D_005032D8` | `g_image2d_live_count` | data | data_46E620 | read15 | incremented by func_0033ED40/func_0033F3A0, decremented by func_0033F4F0 |
| `func_0033C5C0` | `image2d_slot_init` | function | game/game_337FF0 | read15 | the compiler-made constructor of a bank slot: image2d_init |
| `func_0033C380` | `image2d_bank_create` | function | game/game_337FF0 | read15 | creates the 24-slot singleton D_005032D0 when there is none |
| `func_0033C3D0` | `image2d_bank_delete` | function | game/game_337FF0 | read15 | deletes the singleton D_005032D0 |
| `func_0033C5F0` | `image_rect_is_empty` | function | game/game_337FF0 | read15 | 1 when every byte of a rectangle of an image is zero |
| `func_0033CC70` | `texture_clear` | function | game/game_337FF0 | read15 | clears a texture unless flag bit 0 keeps it, releasing its three references |
| `func_0033CFC0` | `texture_release` | function | game/game_337FF0 | read15 | counts a kept texture down; at 0 frees CLUT handles, context texture and image; 1 when freed |
| `func_0033CD70` | `texture_cut_image` | function | game/game_337FF0 | read15 | makes the texture's igImage from a rectangle of a source image (func_0033D8E0) |
| `func_0033D0B0` | `texture_set_cluts` | function | game/game_337FF0 | read15 | holds a CLUT list and makes a context handle for each CLUT (types9) |
| `func_00338C80` | `actor_request_cancel` | function | game/game_337FF0 | read15 | takes back a pending flag-4 request from the list, attribute slot or the 11 objects |
| `func_00338D70` | `actor_request_anim` | function | game/game_337FF0 | read15 | puts in a flag-4 request for an animation when it runs |
| `func_003392E0` | `actor_switch_clip` | function | game/game_337FF0 | read15 | loads a clip (-1, func_003387F0) or releases the two 11-object tables (gamesmall1) |
| `func_0033C090` | `shaderbuf_collect` | function | game/game_337FF0 | read15 | counts and collects the igSimpleShaders under a node into the buffers (gamesmall1) |
| `func_0033C130` | `shaderbuf_free` | function | game/game_337FF0 | read15 | frees both tables and zeroes the counts |
| `func_00339460` | `actor_set_clip` | function | game/game_337FF0 | read15 | sets the clip (actor_switch_clip) down the chain, shader buffers cleared and refilled |
| `func_00339590` | `actor_set_clip_by_index` | function | game/game_337FF0 | read15 | actor_set_clip with D_00441A30[index], or -1 for a negative index |
| `func_003395D0` | `actor_set_held_object` | function | game/game_337FF0 | read15 | swaps the object held at 0xC8, taking the old off its list |
| `func_003396E0` | `actor_reapply_state` | function | game/game_337FF0 | read15 | re-applies flags, clip and the six parts' shown bits (gamefree5) |
| `func_00339940` | `actor_set_blend` | function | game/game_337FF0 | read15 | blend function and material in the actor's override attr set by flag bits 29-30 (gamebig11) |
| `func_0033A760` | `actor_clip_owner` | function | game/game_337FF0 | read15 | returns the owner of the actor's clip record in g_stage |
| `func_0033A790` | `actor_build_remap` | function | game/game_337FF0 | read15 | builds the id remap table through the clip object's virtual 0x64 |
| `func_0033A8F0` | `actor_remap_index` | function | game/game_337FF0 | read15 | maps an index through the actor's remap table when it has one |
| `func_0033A910` | `actor_node_matrix` | function | game/game_337FF0 | read15 | matrix of a mapped node times the scene's two matrices; 0 when done |
| `func_0033AA10` | `camera_node_project` | function | game/game_337FF0 | read15 | projects a point through camera node index to the 640x448 screen (gamesmall1) |
| `func_0033AB80` | `actor_set_ref` | function | game/game_337FF0 | read15 | sets reference index of the actor's array, filling it from its clip first |
| `func_0033AC60` | `actor_show_entry` | function | game/game_337FF0 | read15 | makes the actor show what another entry shows: its reference and track time (types8) |
| `func_0033ADA0` | `actor_bone_select_add` | function | game/game_337FF0 | read15 | makes an igModelViewMatrixBoneSelect for a matrix index and adds it to the entry's list |
| `func_0033AEB0` | `actor_part_detach` | function | game/game_337FF0 | read15 | counts down the clips a part keys and removes it from the scene's group |
| `func_0033B490` | `actor_fade_color` | function | game/game_337FF0 | read15 | starts the actor's counter towards an RGBA colour over a time |
| `func_0033B6F0` | `actor_fade_to` | function | game/game_337FF0 | read15 | starts the actor's counter towards a target over a time |
| `func_0033B840` | `actor_make_lists` | function | game/game_337FF0 | read15 | makes two int lists from its scene, kept with flag 0x40000000 when not empty |
| `func_0033B8E0` | `actor_scene_add_light_enables` | function | game/game_337FF0 | read15 | scene walk callback: each light enable of an igLightStateSet goes to the light set D_004869B8 |
| `func_0033B9D0` | `actor_scene_hang_light_transforms` | function | game/game_337FF0 | read15 | scene walk callback: hangs an igLightSet's transform under a time transform on the tagged lights |
| `func_0033BBF0` | `actor_remove_lights` | function | game/game_337FF0 | read15 | removes the light set's kind-2 lights tagged with the actor's unkF6 |
| `func_0033BC90` | `entryref_init` | function | game/game_337FF0 | read15 | stores a stage entry, its index and its clip in a reference |
| `func_0033BD50` | `request_destroy_owned` | function | game/game_337FF0 | read15 | destroys the object a request owns (flag 0x800) |
| `func_0033BE70` | `stage_loader_job_run` | function | game/game_337FF0 | read15 | the stage's loader-thread job callback (game_objects_create installs it) |
| `func_0033C190` | `shaderbuf_add` | function | game/game_337FF0 | read15 | adds a shader and its _isTransparent byte to the buffers |
| `func_0033C210` | `shaderbuf_set_transparent` | function | game/game_337FF0 | read15 | sets each collected shader's _isTransparent byte |
| `func_0033C2C0` | `shaderbuf_restore_transparent` | function | game/game_337FF0 | read15 | puts back each collected shader's saved _isTransparent byte |
| `UnkSlot33D` | `Image2DRect` | type | - | read15 | the 0x6C-byte textured rectangle of an image2d object (func_0033D8E0) |
| `func_0033D730` | `image2d_rect_init` | function | game/game_33D360 | read15 | the constructor func_0033ED40/func_0033F3A0 pass to the array new (func_001003A0); resets through func_0033D810 |
| `func_00339030` | `actor_show_part` | function | game/game_337FF0 | read15 | func_003396E0 calls it for each set bit of 0xFE (read4: board_show_part) |
| `func_003391A0` | `actor_hide_part` | function | game/game_337FF0 | read15 | func_003396E0 calls it for each clear bit of 0xFE (read4: board_hide_part) |
| `UnkSingleton` | `Image2DBank` | type | - | read15 | the 0x102C-byte singleton D_005032D0: base, 24 image2d slots and a pointer to each (func_0033C4A0) |
| `UnkBattleVars.unk182` | `playTimeState` | field | - | fieldren1 | read1: play-time clock state, 0 stopped, 1 running, 2 full (func_002B6C80; handbook 3.13 "Play time") |
| `UnkBattleVars.unk183` | `playHours` | field | - | fieldren1 | read1: play-time hours (func_002B6C80 carries into it; script_op_card_save_battle copies it to the save entry 0x0B) |
| `UnkBattleVars.unk184` | `playMinutes` | field | - | fieldren1 | read1: play-time minutes (func_002B6C80) |
| `UnkBattleVars.unk185` | `playSeconds` | field | - | fieldren1 | read1: play-time seconds, one per 30 frames (func_002B6C80) |
| `UnkBattleHead.unk183` | `playHours` | field | - | fieldren1 | read1: copy of UnkBattleVars 0x183 (script_op_card_save_battle reads it as the hours) |
| `UnkBattleHead.unk184` | `playMinutes` | field | - | fieldren1 | read1: copy of UnkBattleVars 0x184 |
| `UnkBattleHead.unk185` | `playSeconds` | field | - | fieldren1 | read1: copy of UnkBattleVars 0x185 |
| `SaveEntry.unk06` | `status` | field | - | fieldren1 | read1: the save entry status byte (func_002F3180; card_* entry checks) |
| `CardManager.unk010` | `recordIndex` | field | - | fieldren1 | read11: the card record index, file = unk010 / 3, record unk010 % 3 (game_2E7D50 card opcodes) |
| `UnkActorInfo.unk08` | `hp` | field | - | fieldren1 | read9 and read12: current HP (the attack settle lowers it; AI rates it) |
| `UnkActorBase.unk1C4` | `attackIndex` | field | - | fieldren1 | read12: the index in skills of the attack being used (battle_script_attack; header comment) |
| `AttackSideState.unk0E` | `hitChance` | field | - | fieldren1 | read9: the hit chance battle_attack_roll_hits rolls against |
| `AttackSideState.unk15` | `knockedOut` | field | - | fieldren1 | read9: set when the side is knocked out by the attack (battle_attack_settle) |
| `Board.ids` | `entrySlots` | field | - | fieldren1 | read4: game_2CB350 board view of BoardView.ids |
| `func_0038C470` | `card_data_get` | function | game/game_38C400 | read16 | returns &D_00417800[index] for card ids 0..312, else NULL; proposed Card_getBase |
| `D_00417800` | `g_card_data` | data | data_416C18 | read16 | 313 records of 0x1C bytes indexed by card id: element (func_0038D180), cost (func_00391660) |
| `UnkCardBase` | `CardData` | type | - | read16 | the record of g_card_data (D_00417800), one per card id |
| `func_0038D180` | `actor_set_card` | function | game/game_38C400 | read16 | stores the card id in info, element from the card data, recomputes stats, fills HP by mode; proposed Actor_setCard |
| `func_0038D3B0` | `actor_clamp_stats` | function | game/game_38C400 | read16 | raises stats to minimums 10/1/20 and caps info HP unk08 at unk138; proposed Actor_clampStats |
| `func_0038DE80` | `actor_element_bonus` | function | game/game_38C400 | read16 | scale * D_004206D0[id][side] (or func_0036AA20 with the board), 0 for a matching effect element |
| `func_003915E0` | `actor_effect_start` | function | game/game_38C400 | read16 | sets the effect values info 0x16-0x1D and the counter 0x1C (2 * e) that func_00391620 counts down |
| `func_00391620` | `actor_effect_tick` | function | game/game_38C400 | read16 | counts info 0x1C down, clears the effect kind 0x18 at 0; steps 37/38 of jtbl_004243C0 |
| `func_00390F30` | `actor_effect_apply` | function | game/game_38C400 | read16 | applies the effect kind 0x18 / amount 0x1A to the actor's stats while the counter 0x1C is non-zero |
| `func_00391510` | `actor_level_reached` | function | game/game_38C400 | read16 | info level >= the card record's minLevel (D_0041AB90) or game flag 0x464 |
| `func_00391660` | `actor_can_pay_cost` | function | game/game_38C400 | read16 | player points (D_004906A8) >= g_card_data cost, with info bit 3 of 0x10 set (role of that bit unknown) |
| `func_00393150` | `actor_can_evolve` | function | game/game_38C400 | read16 | gamefresh12's reading: evolve bit clear, level reached (or flag 0x464), card type 4 and its count |
| `func_00393370` | `actor_cell_rule_result` | function | game/game_38C400 | read16 | result id of the first D_00423CA0 rule for the actor's card met by level and per-side cell counts, else -1 |
| `D_00423CA0` | `g_card_cell_rules` | data | data_416C18 | read16 | 19 rules of 0x14 bytes: card id, result id, level, per-side cell minimums (func_00393370, func_00393540) |
| `UnkCellRule` | `CardCellRule` | type | - | read16 | the record of D_00423CA0 |
| `func_00393A00` | `actor_set_level` | function | game/game_38C400 | read16 | info level = level clamped to 1..9; proposed Actor_setLevel |
| `func_00393B60` | `battle_card_parts_missing` | function | game/game_38C400 | read16 | true when any of the card's five 0xF08 part records lacks bit 0, live or saved copy by flag 0x445 |
| `func_0039AFA0` | `actor_add_exp` | function | game/game_38C400 | read16 | adds amount (min 1) to 0x15C capped at 100 below level 9, else 0; proposed Actor_addExp |
| `func_00399DE0` | `battle_effect_damage_list` | function | game/game_38C400 | read16 | type-1 card record: per target, power 0x168 (shared for form 3, battle_attack_calc for form 4) capped at target HP |
| `func_0039A180` | `battle_effect_heal_list` | function | game/game_38C400 | read16 | type-2 card record: per target, power 0x168 (shared for form 3) capped at max HP 0x138 minus info HP 0x08 |
| `func_0039B390` | `battle_card_add` | function | game/game_38C400 | read16 | fills a free slot of D_0048FF78 (flags 1, id, level) and takes an item record for it (func_0039B4A0) |
| `func_0039B130` | `battle_card_remove` | function | game/game_38C400 | read16 | frees the slot's item record (func_0039B190) and clears the slot's flags; pairs with func_0039B390 in ... |
| `func_0039B190` | `battle_item_free` | function | game/game_38C400 | read16 | clears present on item record index (live or saved copy by flag 0x445) and frees its part record |
| `func_0039B2B0` | `battle_part_free` | function | game/game_38C400 | read16 | clears present on part record index (live or saved copy by flag 0x445) |
| `func_0039B4A0` | `battle_item_take` | function | game/game_38C400 | read16 | takes the first free of the 50 item records for a card and a part record for it; gamefresh10's reading |
| `func_0039B770` | `battle_part_take` | function | game/game_38C400 | read16 | takes the first free of a card's five part records, 5 when all are taken; gamefresh10's reading |
| `func_0039B9F0` | `battle_card_set_level` | function | game/game_39B9F0 | read16 | sets level and byte 3 of an in-use D_0048FF78 slot, as func_0039B390 fills them |
| `func_0039F910` | `battle_player_timer_update` | function | game/game_39B9F0 | read16 | grows the active player's float 0x18 by g_frame_time and steps the count 0x15 per D_00417640 period (gamefresh3) |
| `func_00396DE0` | `actors_clear_marks` | function | game/game_38C400 | read16 | every actor: info 0x11 bit 2 cleared with the colour restored over 30 frames, func_003916E0(actor, 0), bit 1 cleared ... |
| `script_op_424320_25` | `script_op_return` | function | game/game_39B9F0 | read16 | under flag 0x4DD pops g_script_data.stack[--depth] into code with pos 0, or script_start(2) at depth 0 |
| `script_op_424320_6` | `script_op_item_pick` | function | game/game_39B9F0 | read16 | pad steps D_00504054 through card ids 0..0x114; 0x4000 stores it in the first free item record and jumps |
| `script_op_424320_2` | `script_op_pad_edit_points` | function | game/game_39B9F0 | read16 | pad adds/takes 1 or 10 on a player's points D_004906A8 (or its cap at 0x2 with 0x800), clamps, jumps on 0x6000 ... |
| `func_00393540` | `actor_cell_rule_met` | function | game/game_38C400 | read16 | true when a D_00423CA0 rule for the actor's card is met (level, func_00393B60 on its result, per-side cell counts; flag ... |
| `func_00396F00` | `actor_card_mask_allows` | function | game/game_38C400 | read16 | true when the card record's mask (D_0041AB90 byte 3) is 0 or has the bit of other->unk136 |
| `func_003A4A20` | `byte_rect_contains` | function | game/game_39B9F0 | read16 | left <= x <= right and top <= y <= bottom on an UnkByteRect |
| `func_003A4FC0` | `hit_area_init` | function | game/game_39B9F0 | read16 | stores the rectangle and the count twice, clears the list at 0x0C and 0x30; returns the area |
| `func_00396AC0` | `actor_can_act` | function | game/game_38C400 | read16 | live actor, info 0x11 bit 0 clear and its player's points >= actor 0x140; func_00396850 dims the actors it refuses ... |
| `func_00396850` | `actor_dim_if_cannot_act` | function | game/game_38C400 | read16 | when func_00396AC0 refuses a live actor: info 0x11 bit 2 set and its entry coloured 0x0F grey over arg1 frames ... |
| `func_0039A4C0` | `battle_effect_defeats_any` | function | game/game_38C400 | read16 | type-1 card record: true when its damage (as battle_effect_damage_list) reaches the HP of a listed actor of the other ... |
| `func_0036EB00` | `anim2d_mgr_create` | function | game/game_36EB00 | read17 | creates D_00503A40 once (operator_new 0xC4, func_003771E0) and fills its file id tables |
| `func_0036EB50` | `anim2d_mgr_destroy` | function | game/game_36EB00 | read17 | deletes D_00503A40 (func_00377260) and clears it |
| `func_00370540` | `anim2d_file_tables_init` | function | game/game_36EB00 | read17 | fills D_00503A50/B50/D50/E50 with table 3 and base i << 8; the ids become (table, index) file requests |
| `sound_construct` | `anim2d_res_construct` | function | game/game_36EB00 | read17 | was sound_construct (game4): constructor of the 0x10-byte resource; no audio, its object is a layer2d unit, image2d ... |
| `func_003706C0` | `anim2d_res_delete` | function | game/game_36EB00 | read17 | deleting destructor of the resource: sound_stop, then func_0014F780 when flags > 0 |
| `sound_clear` | `anim2d_res_clear` | function | game/game_36EB00 | read17 | was sound_clear (game4): file id 0, kind 0xFF, slot -1, count 0 |
| `sound_stop` | `anim2d_res_release` | function | game/game_36EB00 | read17 | was sound_stop (game4): frees the object through layer2d_unit_free, func_00340150 (image2d) or func_003774C0 ... |
| `sound_play` | `anim2d_res_acquire` | function | game/game_36EB00 | read17 | was sound_play (game4): finds the resource's loaded file in the file queue D_005056F0 (func_003B8C70), creates the ... |
| `sound_start_bank01` | `anim2d_res_create_2d` | function | game/game_36EB00 | read17 | was sound_start_bank01 (game4): creates the object from file data as an image2d object (image2d_load_or_copy, mode bit ... |
| `sound_start_bank2` | `anim2d_res_create_anim` | function | game/game_36EB00 | read17 | was sound_start_bank2 (game4): creates the object as an animation of D_00503A40 (func_00377530 free slot, func_00377390) |
| `func_00370970` | `anim2d_res_texture_bytes` | function | game/game_36EB00 | read17 | unit model width * height * bpp / 8, image2d_texture_bytes, or func_003764C0 for an animation |
| `func_00370D30` | `anim2d_res_request_load` | function | game/game_36EB00 | read17 | queues the resource's file (func_003B8AF0) at a priority with func_00373130/func_003732D0 as callback |
| `func_00373130` | `anim2d_res_on_loaded` | function | game/game_36EB00 | read17 | file queue callback: anim2d_res_create_2d once no earlier loaded request waits and textures stay under 0x200000 |
| `func_003731F0` | `anim2d_res_on_loaded_mark` | function | game/game_36EB00 | read17 | as func_00373130, and sets the resource's flags bit 0 |
| `func_003732D0` | `anim2d_res_on_loaded_anim` | function | game/game_36EB00 | read17 | file queue callback for kind 2: creates the nested animation, then queues its resources |
| `func_00373750` | `anim2d_can_acquire_all` | function | game/game_36EB00 | read17 | dry run of sound_play (arg1 1) over the animation's resources and sub-animations; 0 at the first that can't |
| `func_00371350` | `anim2d_inst_create_2d` | function | game/game_36EB00 | read17 | creates an instance as a copy of a kind 0 or 1 resource's object (layer2d_unit_create, image2d_load_or_copy) |
| `func_00371580` | `anim2d_inst_create_anim` | function | game/game_36EB00 | read17 | creates an instance as a copy of a kind 2 resource's animation (func_00377530, func_00377390) |
| `func_003716B0` | `anim2d_inst_apply_key` | function | game/game_36EB00 | read17 | sends a key to func_0036F750, func_0036FD50 or func_003701D0 by the instance's kind |
| `func_0036F750` | `anim2d_key_apply_unit` | function | game/game_36EB00 | read17 | key types on a g_layer2d unit (layer2d_unit_set_color, _set_alpha, _scroll_u/v, _show) |
| `func_0036FD50` | `anim2d_key_apply_image` | function | game/game_36EB00 | read17 | key types on an image2d object of D_005032D0 (image2d_set_flags, image2d_set_color) |
| `func_003701D0` | `anim2d_key_apply_anim` | function | game/game_36EB00 | read17 | key types on a nested animation (func_002B04E0/0540/0160/0210, func_00373B40) |
| `func_00371840` | `anim2d_inst_array_grow` | function | game/game_36EB00 | read17 | grows an instance array to count, constructing the new entries |
| `func_00371980` | `anim2d_inst_array_free` | function | game/game_36EB00 | read17 | deletes every instance (freeing its object by kind) and the array |
| `voice_compare_priority` | `anim2d_inst_compare_id` | function | game/game_36EB00 | read17 | was voice_compare_priority (game4): active first, then byte 0x05, the id func_00376EA0 looks instances up by |
| `voice_compare_order` | `anim2d_inst_compare_order` | function | game/game_36EB00 | read17 | was voice_compare_order (game4): active first, then byte 0x06 descending (set by key type 10) |
| `func_00371B20` | `anim2d_inst_find_id` | function | game/game_36EB00 | read17 | bsearch with anim2d_inst_compare_id for the active instance of id byte 0x05 |
| `func_00371CA0` | `anim2d_inst_find_order` | function | game/game_36EB00 | read17 | bsearch with voice_compare_order on byte 0x06 |
| `func_00371F40` | `anim2d_key_read` | function | game/game_36EB00 | read17 | reads one key from the stream by format (0, 3, 4, 6, 7) through jtbl_00459410; returns the position after it |
| `func_0036EB90` | `anim2d_key_read_format0` | function | game/game_36EB00 | read17 | format 0 reader picked by func_00371F40 |
| `func_0036ECD0` | `anim2d_key_read_format3` | function | game/game_36EB00 | read17 | format 3 reader picked by func_00371F40 |
| `func_0036EE80` | `anim2d_key_read_format7` | function | game/game_36EB00 | read17 | format 7 reader picked by func_00371F40 |
| `func_0036EFB0` | `anim2d_key_read_format4` | function | game/game_36EB00 | read17 | format 4 reader picked by func_00371F40 |
| `func_0036F370` | `anim2d_key_read_format6` | function | game/game_36EB00 | read17 | format 6 reader picked by func_00371F40 |
| `func_00372060` | `anim2d_key_step` | function | game/game_36EB00 | read17 | applies a key once (key_store_slot), then counts its time down by g_frame_time / (60 / rate) * speed |
| `func_003722A0` | `anim2d_key_run_res` | function | game/game_36EB00 | read17 | key on an instance of the animation's own resources: 0 frees, 1 creates from resource arg.b[0], others go to ... |
| `func_00372750` | `anim2d_key_run_group` | function | game/game_36EB00 | read17 | as func_003722A0 for a resource group (0x110) |
| `func_00372D30` | `anim2d_key_run_sub` | function | game/game_36EB00 | read17 | as func_003722A0 for the sub-animations (0x108) |
| `func_00373530` | `anim2d_key_array_grow` | function | game/game_36EB00 | read17 | func_00371840's twin for key arrays |
| `func_00373660` | `anim2d_key_compare` | function | game/game_36EB00 | read17 | qsort order for keys: active first, then (type != 0, format, byte 0x05, type) |
| `func_00370FA0` | `anim2d_inst_get_corners` | function | game/game_36EB00 | read17 | reads the instance's four corners (layer2d_unit_get_corners or image2d_get_corners) |
| `D_00503A40` | `g_anim2d` | data | data_46E620 | read17 | the 2D animation manager: 32 animation slots, 8 script variables at 0x84, 8 floats at 0xA4 |
| `D_00503A50` | `g_anim2d_res_tables` | data | data_46E620 | read17 | file table per id high byte for kind 0/1 resources (all 3, func_00370540) |
| `D_00503B50` | `g_anim2d_res_bases` | data | data_46E620 | read17 | file index base per id high byte for kind 0/1 resources (i << 8) |
| `D_00503D50` | `g_anim2d_sub_tables` | data | data_46E620 | read17 | file table per id high byte for nested animations |
| `D_00503E50` | `g_anim2d_sub_bases` | data | data_46E620 | read17 | file index base per id high byte for nested animations |
| `UnkKeyMgr` | `Anim2DMgr` | type | - | read17 | D_00503A40's type in game_36EB00, game_373860 and keymgr.h |
| `UnkKeyItem` | `Anim2D` | type | - | read17 | an animation of D_00503A40 (the "sound object"); game_36EB00, game_373860, keymgr.h |
| `UnkSound` | `Anim2DRes` | type | - | read17 | game_36EB00: a resource (file id, object kind and slot, use count) |
| `UnkKeySound` | `Anim2DRes` | type | - | read17 | keymgr.h's view of the same 0x10-byte resource |
| `UnkSoundHandle` | `Anim2DResSlot` | type | - | read17 | the resource's object slot word (low half 0xFFFF when none) |
| `UnkKeySoundHandle` | `Anim2DResSlot` | type | - | read17 | keymgr.h's view of the same slot word |
| `UnkVoice` | `Anim2DInst` | type | - | read17 | an on-screen instance of a resource that keys act on |
| `script_op_sound` | `script_op_anim2d` | function | game/game_2B7750 | read17 | was script_op_sound (game_2B7750): dispatcher of the 35 opcodes on the animations of D_00503A40 |
| `script_op_415250_1` | `script_op_anim2d_free` | function | game/game_2B7750 | read17 | frees animation op[0] (func_003774C0) when it exists |
| `script_op_sound_start` | `script_op_anim2d_start` | function | game/game_2BB7A0 | read17 | was script_op_sound_start (game20): func_003768F0(0x8000) and func_00373860(1) on animation op[0]; no audio |
| `script_op_sound_enable` | `script_op_anim2d_enable` | function | game/game_2BB7A0 | read17 | was script_op_sound_enable (game20): func_00373860 sets or clears flag 2 of animation op[0] |
| `script_op_sound_link` | `script_op_anim2d_set_parent` | function | game/game_2BB7A0 | read17 | was script_op_sound_link (game20): sets animation op[0]'s parent (0x34) to a layer2d unit, an image2d object or another ... |
| `script_op_415250_17` | `script_op_anim2d_clear_parent` | function | game/game_2BB7A0 | read17 | clears animation op[0]'s parent at 0x34 |
| `script_op_sound_setdata` | `script_op_anim2d_set_var` | function | game/game_2BB7A0 | read17 | was script_op_sound_setdata (game20): sets variable op[0] of D_00503A40 (keys write them too, key_store_slot) |
| `script_op_sound_testdata_jump` | `script_op_anim2d_test_var_jump` | function | game/game_2BB7A0 | read17 | was script_op_sound_testdata_jump (game20): compares variable op[0] by compare code, jumps when true |
| `script_op_415250_26` | `script_op_anim2d_wait_var` | function | game/game_2BB7A0 | read17 | waits (0x80) while variable op[0] compares true |
| `script_op_415250_32` | `script_op_anim2d_exists_jump` | function | game/game_2BB7A0 | read17 | script_jump_table(0 or 1, 3) by whether animation op[0] exists |
| `script_op_415250_33` | `script_op_anim2d_test_time_jump` | function | game/game_2BB7A0 | read17 | compares animation op[0]'s play time (0x4C) with a u16, jumps when true |
| `script_op_415250_34` | `script_op_anim2d_wait_time` | function | game/game_2BB7A0 | read17 | waits (0x80) while animation op[0]'s play time compares true |
| `script_op_415250_9` | `script_op_anim2d_move` | function | game/game_2BB7A0 | read17 | moves animation op[0] to screen (x, y), z 318, over time (func_002B03F0) |
| `script_op_415250_10` | `script_op_anim2d_scale` | function | game/game_2BB7A0 | read17 | scales animation op[0] to x / base, y / base over time (func_002AFF50) |
| `script_op_415250_11` | `script_op_anim2d_rotate` | function | game/game_2BB7A0 | read17 | turns animation op[0] to z / 1000 over time (func_002B0870) |
| `script_op_415250_15` | `script_op_anim2d_move_to_actor` | function | game/game_2BB7A0 | read17 | moves animation op[0] to an actor's projected 640x448 screen position plus an offset |
| `script_op_415250_20` | `script_op_anim2d_set_speed` | function | game/game_2BB7A0 | read17 | sets animation op[0]'s speed (0xA0) to 100 / op[1..2] |
| `script_op_415250_21` | `script_op_anim2d_fade_color` | function | game/game_2BB7A0 | read17 | colornode_set_color on animation op[0]'s colour at 0xA4 (205/255 of r, g, b) |
| `script_op_415250_29` | `script_op_anim2d_borrow_object` | function | game/game_2BB7A0 | read17 | gives resource op[1] of animation op[0] an existing unit or image2d object found by model id, marked borrowed (flags ... |
| `func_00337D00` | `scene_lighting_off` | function | game/game_32E630 | cdraft3 | per render-list node: drops the lighting-state attributes and hangs a light state set "lighting off" with the global ... |
| `func_0036CF60` | `cam_anim_set_flags` | function | game/game_3654B0 | read18 | sets the flags of a camera animation slot |
| `func_002B2810` | `cam_move_target` | function | game/game_2AFC10 | read18 | moves the camera's look-at target |
| `func_002B2860` | `cam_set_distance` | function | game/game_2AFC10 | read18 | sets the camera's orbit distance (0x84) |
| `func_002B28A0` | `cam_add_distance` | function | game/game_2AFC10 | read18 | adds to the camera's orbit distance |
| `func_002B4920` | `cam_stop_anims` | function | game/game_2B2C00 | read18 | stops the camera animations |
| `D_004869B8` | `g_light_set` | data | data_46E620 | read18 | the scene light set the light opcodes edit |
| `func_00326870` | `scene_set_clear_color` | function | game/game_3239B0 | read18 | sets the screen clear colour |
| `func_002BFC30` | `cam_state_copy` | function | game/game_2BFB00 | read18 | copies a camera's pose (func_002BFCB0), look-at target (0x74) and distance (0x84); restores g_camera's saved copy at ... |
| `func_002BFC80` | `vec4_copy` | function | game/game_2BFB00 | read18 | copies four floats from src to dst and returns dst |
| `func_002BFCB0` | `pose_copy` | function | game/game_2BFB00 | read18 | copies a pose's 12 floats, its flags at 0x30 and its matrix at 0x34 (func_001D9F90), returns dst |
| `script_op_415300_21` | `script_op_camera_anim_flags` | function | game/game_2BFB00 | read18 | func_0036CF60(op[0..3], (s8)op[4]): sets, adds or clears the flags of the current node's g_cam_anims entry |
| `script_op_415300_22` | `script_op_camera_anim_wait` | function | game/game_2BFB00 | read18 | returns 0x80 (wait) until the current node's g_cam_anims clip index (0x04) reaches op[0] |
| `script_op_415300_23` | `script_op_camera_turn_corner` | function | game/game_2BFB00 | read18 | turns g_camera's y angle to one of four diagonals (operand 0x10/0x20/0x40/other) over 60 frames, mode 5 then 11 ... |
| `script_op_415300_28` | `script_op_camera_move_to_state` | function | game/game_2BFB00 | read18 | reads camera state op[0]'s view (cam_anim_get_view) and moves the masked fields of g_camera there over a time; handbook ... |
| `script_op_415300_30` | `script_op_camera_select_node` | function | game/game_2BFB00 | read18 | func_002B4B90(g_camera_nodes, op[0]) only |
| `script_op_415300_34` | `script_op_camera_move_target` | function | game/game_2BFB00 | read18 | func_002B2810(g_camera, point from three s16 operands, time, mode): moves the look-at target at 0x74 |
| `script_op_415300_35` | `script_op_camera_turn` | function | game/game_2BFB00 | read18 | m2c: angles in thousandths of a radian (absolute, or added to the current with low mask bits), wrapped the short way ... |
| `script_op_415300_36` | `script_op_camera_set_distance` | function | game/game_2BFB00 | read18 | func_002B2860(g_camera, s16 op[0..1], time, mode): animates the distance at 0x84 |
| `script_op_415300_37` | `script_op_camera_set_fov` | function | game/game_2BFB00 | read18 | func_002B2C00: animates the node angle at 0x150 (operand in degrees), the first argument of the projection rebuild ... |
| `script_op_415300_38` | `script_op_camera_stop` | function | game/game_2BFB00 | read18 | func_002B4920(g_camera): drops every running animation of the camera's bytes and clears flags 0x102 |
| `script_op_415300_42` | `script_op_camera_anim_time` | function | game/game_2BFB00 | read18 | op[0] 0: sets the current g_cam_anims entry's position (0x90) to op frames in ns; 1: its end (func_0036CFD0) |
| `script_op_415300_43` | `script_op_camera_anim_speed` | function | game/game_2BFB00 | read18 | sets the current g_cam_anims entry's speed (0xA8, game_3654B0's field name) to operand * 10 |
| `script_op_415300_45` | `script_op_camera_shift_target` | function | game/game_2BFB00 | read18 | func_002B2810 to g_camera's target (0x74) plus an s16 offset in tenths |
| `script_op_415300_46` | `script_op_camera_mode_store` | function | game/game_2BFB00 | read18 | stores op[0] in g_board byte 0x46 (next camera mode) |
| `script_op_415300_47` | `script_op_camera_mode_apply` | function | game/game_2BFB00 | read18 | copies g_board 0x46 to 0x45; with op[0] != 0 calls camera_set_state(mode, 0) |
| `script_op_415300_48` | `script_op_camera_store_var` | function | game/game_2BFB00 | read18 | stores a camera node's y angle (thousandths of a radian, made positive) or distance (0x84) in g_script_vars[op[0]] |
| `script_op_415300_49` | `script_op_camera_target_actor` | function | game/game_2BFB00 | read18 | func_002B2810 to actor op[0]'s position plus an s16 offset, 0.4 higher |
| `script_op_415300_51` | `script_op_camera_apply_preset` | function | game/game_2BFB00 | read18 | cam_anim_find_camera(op[0]): by op[1] bits sets the node angle (degrees), 0x154 and 0x158 from the preset |
| `script_op_415300_52` | `script_op_camera_turn_side` | function | game/game_2BFB00 | read18 | turns g_camera's y angle to one of four diagonals by op[0] 0-3 (func_002B0870, time, mode) |
| `script_op_415300_53` | `script_op_camera_add_distance` | function | game/game_2BFB00 | read18 | func_002B28A0(g_camera, time, mode, s16 delta): the distance at 0x84 relative |
| `script_op_415300_54` | `script_op_camera_target_actor_cell` | function | game/game_2BFB00 | read18 | func_002B2810 to actor op[0]'s x/z, y = 0.4 + 1.25 * its cell height (types13) |
| `func_002C25C0` | `board_cell_height_at` | function | game/game_2BFB00 | read18 | the height byte of g_board's cell under a world position (func_002C2630) |
| `func_002C2630` | `board_cell_index_at` | function | game/game_2BFB00 | read18 | x / 10 + z / 10 * width of the current grid (sizes[size]): the cell index under a position |
| `func_002C1730` | `cam_set_focus_actors` | function | game/game_2BFB00 | read18 | stores the stage entries (actor 0x74) of up to two actors in g_camera 0x2C0/0x2C1, which game_36DCC0's states read |
| `func_002C26E0` | `script_op_camera_node` | function | game/game_2BFB00 | read18 | dispatcher of jtbl_004153F0 by g_script_subop: its handlers reset, switch on, shape, flag and colour the camera nodes |
| `script_op_4153F0_0` | `script_op_camera_reset_nodes` | function | game/game_2BFB00 | read18 | for all six nodes: no points, flags 0x10000, on only for node 0, state 5 for the others |
| `script_op_4153F0_1` | `script_op_camera_enable` | function | game/game_2BFB00 | read18 | func_002B2B40(g_camera, op[0] != 0) |
| `script_op_4153F0_2` | `script_op_camera_set_points` | function | game/game_2BFB00 | read18 | func_002B31D0(g_camera, op[0] 2D points of s16 pairs, time, mode) |
| `script_op_4153F0_3` | `script_op_camera_set_flags` | function | game/game_2BFB00 | read18 | sets or clears (op[2]) the 16 bits op[0..1] in the high half of g_camera's flags (func_002B2B70) |
| `func_002C3210` | `script_op_light` | function | game/game_2BFB00 | read18 | dispatcher of jtbl_00415410 by g_script_subop: handlers 6 and 8 act on the light set D_004869B8, 7 sets the clear ... |
| `script_op_415410_6` | `script_op_light_remove` | function | game/game_2BFB00 | read18 | func_00326140(D_004869B8, op[0]) removes a light; 0xFF removes all 64 but g_board 0x40's |
| `script_op_415410_7` | `script_op_set_clear_color` | function | game/game_2BFB00 | read18 | func_00326870 writes the RGB operand to g_scene's clear colour |
| `script_op_415410_8` | `script_op_light_set_color` | function | game/game_2BFB00 | read18 | func_003255E0 on light g_board 0x40 of D_004869B8 with the RGB operand |
| `UnkCamState` | `CamPose` | type | - | read18 | g_camera's pose, look-at target (0x74) and distance (0x84); current at 0x000, saved at 0x234 (game_2BFB00 only) |
| `UnkCamPreset` | `CamPreset` | type | - | read18 | the record cam_anim_find_camera returns: an angle in degrees at 0x2C, the values for 0x154/0x158 (game_2BFB00 only) |
| `func_002C4400` | `entry_link_flags` | function | game/game_2C3500 | read19 | returns the flags word of a stage entry's link (the member at 0x120); bit 1 = the chained entry follows it |
| `func_002C4410` | `entry_link_next` | function | game/game_2C3500 | read19 | returns the entry a stage entry's link (0x120) points to, the word at 0x128 |
| `func_002C4210` | `entry_chain_track_setup` | function | game/game_2C3500 | read19 | Track slot 0x24 (the set-up of func_003323E0) on the entry and every entry chained after it (link bit 1) |
| `func_002C53C0` | `entry_chain_set_speed` | function | game/game_2C3500 | read19 | Track::setSpeed (slot 0x18) on the entry and every entry chained after it (link bit 1) |
| `func_002C5730` | `entry_chain_set_mode` | function | game/game_2C3500 | read19 | Track::setMode (slot 0x14) on the entry and every entry chained after it |
| `func_002C58A0` | `entry_chain_resume` | function | game/game_2C3500 | read19 | Track::resume (slot 0x2C) on the entry and every entry chained after it |
| `func_002C5BD0` | `entry_chain_pause` | function | game/game_2C3500 | read19 | Track::pause (slot 0x28) on the entry and every entry chained after it |
| `script_op_415410_14` | `script_op_light_direction` | function | game/game_2C3500 | read19 | points light g_board->unk40 of D_004869B8 along the normalised s16 vector op[0..5] (func_003257C0) |
| `script_op_415470_1` | `script_op_entry_stop` | function | game/game_2C3500 | read19 | stage_entry_stop_chain on every entry with the id, or only hides it (func_00338EA0 0) when its flag 0x1000000 is set |
| `script_op_415470_2` | `script_op_entry_show` | function | game/game_2C3500 | read19 | func_00338EA0 (show or hide, as script_op_board_slot_show) with op[2] on every entry with the id |
| `script_op_415470_3` | `script_op_entry_track_setup` | function | game/game_2C3500 | read19 | Track slot 0x24 (set-up) with mode op[2] & 0xF and the optional values op[3] flags, on the entries and their chains ... |
| `script_op_415470_4` | `script_op_entry_track_wait` | function | game/game_2C3500 | read19 | returns 0x80 while any entry with the id or chained after one has a running track (track_check_end) |
| `script_op_415470_5` | `script_op_entry_rename` | function | game/game_2C3500 | read19 | gives entries with id op[3..4] the id special_id_get(op[1..2]) and the reverse |
| `script_op_415470_6` | `script_op_entry_set_clip` | function | game/game_2C3500 | read19 | actor_set_clip(entry, op[2]) on every entry with the id, when op[2] < 11 |
| `script_op_415470_7` | `script_op_entry_show_part` | function | game/game_2C3500 | read19 | actor_show_part or actor_hide_part (op[3]) of part op[2] on every entry with the id |
| `func_002C4800` | `script_op_entry_move` | function | game/game_2C3500 | read19 | func_002B03F0 (pose move, as script_op_anim2d_move) towards the s16 op[2..7] over op[8..9] on every entry with the id |
| `script_op_415470_9` | `script_op_entry_scale` | function | game/game_2C3500 | read19 | func_002AFF50 (scale, as script_op_anim2d_scale) to op[2..7] / 256 over op[8..9] on every entry with the id |
| `script_op_415470_10` | `script_op_entry_rotate` | function | game/game_2C3500 | read19 | func_002B0870 (rotate, as script_op_anim2d_rotate) by the angles op[2..7] over op[8..9] on every entry with the id |
| `script_op_415470_11` | `script_op_entry_set_alpha` | function | game/game_2C3500 | read19 | func_0033A190 (alpha, as board_set_alpha) op[2] over op[3..4] on every entry with the id |
| `script_op_415470_12` | `script_op_entry_set_color` | function | game/game_2C3500 | read19 | func_00339E10 (colour, as board_set_color) with the bytes op[2..5] over op[6..7] on every entry with the id |
| `script_op_415470_13` | `script_op_entry_track_speed` | function | game/game_2C3500 | read19 | Track::setSpeed(op[2..3] / 256) on every entry with the id and its chain (entry_chain_set_speed) |
| `script_op_415470_14` | `script_op_entry_track_mode` | function | game/game_2C3500 | read19 | resumes the track, Track::setMode(op[2] & 0xF) on the entries and their chains, then func_00338610 by op[2] >> 4 |
| `script_op_415470_15` | `script_op_entry_track_run` | function | game/game_2C3500 | read19 | Track::resume (op[2] != 0) or pause on every entry with the id and its chain, like script_op_actor_track_run |
| `script_op_415470_17` | `script_op_entry_spawn` | function | game/game_2C3500 | read19 | creates a stage entry (stage_entry_create, step 0) and once built gives it id op[0], shows it, turns it by op[3..4] ... |
| `script_op_415470_18` | `script_op_entry_place_on_actor` | function | game/game_2C3500 | read19 | by op[2]: moves and turns the entries to actor op[3], or makes them follow it (entry_place_in_frame) or two actors ... |
| `script_op_415470_19` | `script_op_entry_follow_camera` | function | game/game_2C3500 | read19 | sets entry_place_at_camera as the follow routine of every entry with the id, offsets op[2..5] |
| `script_op_415470_20` | `script_op_entry_face_camera` | function | game/game_2C3500 | read19 | sets entry_face_camera or entry_take_camera_heading (op[2]) as the follow routine of every entry with the id |
| `script_op_415470_21` | `script_op_entry_copy` | function | game/game_2C3500 | read19 | creates an entry of the same owner as the first entry with id op[1] (actor_clip_owner, stage_entry_create), then turns ... |
| `script_op_415470_23` | `script_op_entry_fade_in_out` | function | game/game_2C3500 | read19 | steps: alpha 0 then 0x80 over a time (func_0033A190), wait for the animation (anim_find_in_range), hold on ... |
| `script_op_415470_24` | `script_op_entry_track_wait_unless` | function | game/game_2C3500 | read19 | script_op_415470_4's wait, skipped when the operand's bits are set in D_00486652 |
| `script_op_415470_25` | `script_op_entry_create` | function | game/game_2C3500 | read19 | stage_entry_create for an owner from the operands (step 0), then gives the built entry the id special_id_get(op[0..1]) |
| `script_op_415470_26` | `script_op_special_id_assign` | function | game/game_2C3500 | read19 | special_id_set(entry_find_free_id(), op[0..1]) |
| `script_op_415470_27` | `script_op_entry_follow_actor` | function | game/game_2C3500 | read19 | sets entry_copy_node_position, _matrix or _position_heading (op[3]) as the follow routine towards actor op[1]'s node ... |
| `script_op_415470_28` | `script_op_entry_move_to_node` | function | game/game_2C3500 | read19 | func_002B03F0 at once to node op[2] of actor op[1]'s entry (actor_node_matrix) plus op[3..8] / 10 |
| `script_op_415470_29` | `script_op_entry_load` | function | game/game_2C3500 | read19 | loads archive kind op[2], id op[3..4] (func_002B17D0) into a new stage entry over several steps and gives it the id ... |
| `script_op_415470_30` | `script_op_stage_stop_all` | function | game/game_2C3500 | read19 | stage_entry_stop_chain on all 256 stage slots; returns 0x81 |
| `script_op_4154F0_0` | `script_op_memfile_load` | function | game/game_2C3500 | read19 | loads an archive file (func_002B17D0) and registers it as a memory file (memfile_add); script_op_memfile's handler 0 |
| `script_op_4154F0_1` | `script_op_memfile_free` | function | game/game_2C3500 | read19 | memfile_free(g_stage, the string operand); script_op_memfile's handler 1 |
| `func_002C7CA0` | `script_op_marker` | function | game/game_2C3500 | read19 | dispatcher of jtbl_00415500 by g_script_subop; its handlers load, move and release the board markers and select actors |
| `script_op_415500_0` | `script_op_markers_load` | function | game/game_2C3500 | read19 | loads the four board-marker entries g_board_markers from archive group 0xB file op[0]; twin of script_op_markers_release |
| `script_op_415500_2` | `script_op_marker_to_center` | function | game/game_2C3500 | read19 | func_00326D20 puts g_board_markers at (width / 2, height / 2) of the current board |
| `script_op_415500_4` | `script_op_switch_on_cursor` | function | game/game_2C3500 | read19 | seven-way jump on the cursor hit test func_00328830 (script_op_jump_on_cursor has three) |
| `script_op_415500_6` | `script_op_marker_to_actor` | function | game/game_2C3500 | read19 | g_selected_actor from actor code op[0] (0xFF keeps it), then func_00328AE0 (as board_marker_step) and func_003270B0 |
| `script_op_415500_7` | `script_op_jump_on_cell_flags` | function | game/game_2C3500 | read19 | script_jump_table on whether cell (D_004FE920, D_004FE922) has a flag bit of op[0..1] |
| `script_op_415500_8` | `script_op_marker_to_cell` | function | game/game_2C3500 | read19 | func_00326D20 puts g_board_markers at cell (op[0], op[1]) |
| `script_op_415500_9` | `script_op_marker_to_attacker` | function | game/game_2C3500 | read19 | func_00328AE0 on the attacker (op[0] != 0) or the target, g_selected_actor cleared |
| `D_004935F8` | `g_markers_file` | data | data_46E620 | read19 | the loaded sub-file table of script_op_415500_0, freed when the markers are in |
| `UnkLink2C` | `EntryLink` | type | - | read19 | the member at 0x120 of a stage entry: flags, then the chained entry at 0x8 (game_35A5E0's UnkEntryLink) |
| `func_00330E70` | `track_apply_colors` | function | game/game_32E630 | cdraft4 | with flag 0x10 set: gives each colour or material attribute of the track's two attribute lists its colour from the 0x3C ... |
| `func_003320F0` | `anim_track_start` | function | game/game_32E630 | cdraft4 | AnimTrack slot 0x34: starts animation `index` of the track on its combiner at a time with a blend, rebases the track ... |
| `func_00331990` | `timed_track_update` | function | game/game_32E630 | cdraft4 | TimedTrack slot 0x30: advances the time by the frame time and speed, loops (mode 0) or stops and pauses (mode 1) at the ... |
| `func_003B8680` | `file_queue_free` | function | game/game_3B8680 | read20 | frees the request array and buffer block and clears the queue; 0 while a read runs, 1 done |
| `func_003B8750` | `file_queue_update` | function | game/game_3B8680 | read20 | func_003B8510's per-frame call on D_005056F0: runs a loaded request's callback, starts and polls reads ... |
| `func_003B8AF0` | `file_queue_add` | function | game/game_3B8680 | read20 | inserts a copy of a request by priority after the loaded ones, growing the array |
| `func_003B8C70` | `file_queue_take_loaded` | function | game/game_3B8680 | read20 | copies the loaded (state 2) request for a table and index into the caller's, removing it when arg2 is set |
| `func_003B8D80` | `file_queue_get_waiting` | function | game/game_3B8680 | read20 | copies the n-th loaded request whose callback is still set |
| `func_003B8E30` | `file_queue_find` | function | game/game_3B8680 | read20 | slot of the request for (table, index, owner), among loaded or all requests |
| `func_003B8EC0` | `file_queue_drop_all` | function | game/game_3B8680 | read20 | marks the request being read (state 1) dropped (3) and removes the rest; returns how many are left |
| `func_003B8F60` | `file_queue_compact` | function | game/game_3B8680 | read20 | moves loaded files down over the gaps in the buffer (func_0029BAB8), updating data addresses and bufUsed |
| `func_003B9350` | `file_req_unpack` | function | game/game_3B8680 | read20 | packed request (flags bit 0): allocates the unpacked size + 0x200 and decodes the file there (func_002B2500, a ... |
| `D_005056F0` | `g_file_queue` | data | data_46E620 | read20 | the FileQueue created by func_003B84C0 and stepped by func_003B8510; the 2D animations' resources load through it |
| `UnkFileReq` | `FileReq` | type | - | read20 | 0x20-byte request of the file queue (table, index, priority, buffer address, owner, callback) |
| `UnkFileQueue` | `FileQueue` | type | - | read20 | the queue at D_005056F0: request array, counts, shared load buffer |
| `func_003B9450` | `anim2d_key_message` | function | game/game_3B8680 | read20 | key_store_slot's fallback: dispatches a 2D animation key's message by number to the handlers (handbook 3.7) |
| `func_003B9880` | `anim2d_key_msg_window_flags` | function | game/game_3B8680 | read20 | message 0: sets bits of the battle's message window 2 or 3 from value bits 0-3 |
| `func_003B9FA0` | `anim2d_key_msg_fade_color` | function | game/game_3B8680 | read20 | message 9: sets the screen fade colour (packed RGBA in value) over t frames when time <= 0 |
| `func_003BA0B0` | `anim2d_key_msg_color` | function | game/game_3B8680 | read20 | message 11: sets the key item's colour (packed RGBA, scaled 205/255 and 128/255) through colornode_set_color |
| `func_003BA2D0` | `anim2d_key_msg_screen_rect` | function | game/game_3B8680 | read20 | messages 0x88-0x8D: a full-screen 640x448 rectangle in layer msg - 0x88 with value's colour |
| `func_003BA610` | `anim2d_key_msg_sound` | function | game/game_3B8680 | read20 | messages 0x10-0x1C: plays and stops sounds (func_002FF330, func_002FED90, func_002FF0F0, func_002FF500) |
| `func_003BA8C0` | `anim2d_key_msg_music` | function | game/game_3B8680 | read20 | messages 0x1D-0x1E: notes and tempo as sound_queue_command commands (handbook 3.7) |
| `func_003BAAB0` | `anim2d_key_msg_voice` | function | game/game_3B8680 | read20 | message 0x1F: plays or stops a voice when the voice switch (g_settings bit 1) is on |
| `func_003BABE0` | `movie_buffers_init` | function | game/game_3B8680 | read20 | allocates the movie player's five EE buffers and the IOP "audio buffer" and "zero buffer" (read2 ruling: <type>_init) |
| `func_003BAE40` | `movie_buffers_allocated` | function | game/game_3B8680 | read20 | 1 when every buffer of movie_buffers_init was allocated |
| `func_003BAEC0` | `movie_video_mode_set` | function | game/game_3B8680 | read20 | saves the video mode, sets 59.94 Hz mode 2 and the movie's projection, writes GS PMODE |
| `func_003BB040` | `movie_play` | function | game/game_3B8680 | read20 | the movie loop of func_002BACC0: feeds the IPU ring (func_003BB830), the sound stream (func_003BB970) and the IPU ... |
| `func_003BB830` | `movie_video_write` | function | game/game_3B8680 | read20 | copies a video packet into the IPU ring D_00509788 through the uncached mirror; 0 when there is no room |
| `func_003BB970` | `movie_audio_write` | function | game/game_3B8680 | read20 | copies an audio packet (after its 4-byte header) into the sound stream D_00505700; 0 when there is no room |
| `func_003BBA50` | `movie_ipu_feed` | function | game/game_3B8680 | read20 | starts toIPU DMA of up to 0x1000 bytes of the ring, waiting through movie_read_pump |
| `func_003BBBD0` | `movie_read_for` | function | game/game_3B8680 | read20 | pumps movie_read_pump until timer 0 has run D_00505768 ticks |
| `func_003BBC40` | `movie_hang` | function | game/game_3B8680 | read20 | endless loop; func_003BB040 registers it with func_00280FF8 like func_003BBA50 and func_003BBBD0 |
| `func_003BC7C0` | `text_read_field` | function | game/game_3B8680 | read20 | copies the next comma- or newline-separated field to out; returns the text after it, or NULL |
| `func_003BC850` | `text_next_line` | function | game/game_3B8680 | read20 | returns the start of the next line |
| `UnkAudioBufs` | `MovieBuffers` | type | - | read20 | the movie player's buffer set (movie_buffers_init, movie_buffers_destroy) |
| `UnkAudioPacket` | `MoviePacket` | type | - | read20 | a demultiplexed movie packet (data 0x08, size 0x0C) for movie_video_write/movie_audio_write |
| `D_00505700` | `g_movie_sound_stream` | data | data_46E620 | read20 | the SoundStream movie_audio_write fills and func_003BB040 starts and stops |
| `D_00505760` | `g_movie_read_fn` | data | data_46E620 | read20 | the read function movie_read_pump calls for 0x4000 bytes; set by func_003BB040 |
| `D_00505768` | `g_movie_pump_ticks` | data | data_46E620 | read20 | timer 0 ticks movie_read_for pumps for |
| `D_00505780` | `g_movie_read_buf` | data | data_46E620 | read20 | movie_read_pump's 0x4000-byte read buffer |
| `D_00509780` | `g_movie_read_left` | data | data_46E620 | read20 | unread bytes of g_movie_read_buf, right behind it |
| `D_00509788` | `g_movie_ring` | data | data_46E620 | read20 | base of the IPU ring (movie_video_write, movie_ipu_feed) |
| `D_00509790` | `g_movie_ring_size` | data | data_46E620 | read20 | size of the IPU ring |
| `D_00509798` | `g_movie_ring_write` | data | data_46E620 | read20 | write position of the IPU ring (movie_video_write) |
| `D_005097A0` | `g_movie_ring_dma` | data | data_46E620 | read20 | start of the part in flight to the IPU (movie_ipu_feed); movie_video_write stops there |
| `D_005097A8` | `g_movie_ring_send` | data | data_46E620 | read20 | next send position of the IPU ring (movie_ipu_feed) |
| `func_003BC390` | `board_grid_build_mesh` | function | game/game_3B8680 | read20 | func_00361BA0(g_board->grids[0]): per cell of width x depth (16-byte cells, height 0xC x 1.25) a top and walls down to ... |
| `func_003BC060` | `board_mesh_add_top` | function | game/game_3B8680 | read20 | board_grid_build_mesh: one call per cell (buf, x, z, height); writes its vertex data with D_00424BB0-B4 |
| `func_003BBD10` | `board_mesh_add_wall` | function | game/game_3B8680 | read20 | board_grid_build_mesh: (buf, x, z, height, neighbour height, side 0/1) where the neighbour (0 past the edge) is lower ... |
| `UnkActorBase.unk136` | `element` | field | - | renamefast1 | read10, read16: CardData.element; the leader record is read at 0x136 + 4 * element + tier (fieldren1's held row) |
| `UnkActorBase.unk138` | `maxHp` | field | - | renamefast1 | read16: full HP; info->hp * 100 against op * unk138 (game_2DF9B0), left * 100 / unk138 (game_2E1850), hp * 0x1400 / ... |
| `UnkActorBase.unk140` | `cost` | field | - | renamefast1 | read10: the card's cost (fieldren1's held row; game_34A070's tmp.stats.unk140 is its own view) |
| `UnkActorBase.unk168` | `power` | field | - | renamefast1 | read16: the actor's attack power (the effect lists, actor_clamp_stats) |
| `UnkActorInfo.unk18` | `effectFlags` | field | - | renamefast1 | read16: the timed effect at 0x16-0x1D, its kind; actor_element_bonus reads it as flags (element in bits 0-3, 0x40) |
| `UnkActorInfo.unk1A` | `effectAmount` | field | - | renamefast1 | read16: the timed effect's amount |
| `UnkActorInfo.unk1C` | `effectCounter` | field | - | renamefast1 | read16: the timed effect's counter |
| `Board.sizes` | `grids` | field | - | renamefast1 | read4: as BoardView.grids, the eight BoardGrid pointers (fieldren1's held row) |
| `Board.size` | `gridIndex` | field | - | renamefast1 | read4: as BoardView.gridIndex, the current grid (fieldren1's held row) |
| `UnkFileReq.unk0C` | `data` | field | - | renamefast1 | read17: passed as the loaded data to layer2d_unit_create (game_3B8680) |
| `script_op_event_window` | `script_op_thread` | function | game/game_2F5850 | read22 | its handlers start and end script threads (the 0x15C-byte saved interpreter states), not windows |
| `func_00373890` | `anim2d_set_layer` | function | game/game_373860 | read21 | sets 0x98 while active; func_00377720 pushes the animation into scene list 0x98 (scene_list_push's layer) |
| `func_003738B0` | `anim2d_set_sort_key` | function | game/game_373860 | read21 | sets 0x9C and stores it as the sort key of each active instance's object (unit 0x38, image2d 0x78, nested animations in ... |
| `func_00373AE0` | `anim2d_mgr_at` | function | game/game_373860 | read21 | whole body table[i]; func_003738B0 passes g_anim2d's items |
| `func_00373B30` | `layer2d_unit_at` | function | game/game_373860 | read21 | whole body table[i]; func_003738B0 passes g_layer2d's units |
| `func_00373B00` | `image2d_at` | function | game/game_373860 | read21 | &entries[i] (0xA8 bytes after a 0xC head); func_003738B0 passes D_005032D0 |
| `func_00373B20` | `layer2d_unit_set_key` | function | game/game_373860 | read21 | store_s32 at 0x38, Layer2DUnit.key (the sort key) |
| `func_00373AF0` | `image2d_set_key` | function | game/game_373860 | read21 | store_s32 at 0x78 of an image2d object; func_003738B0's kind 1 twin of func_00373B20 |
| `func_00373B40` | `anim2d_set_flags` | function | game/game_373860 | read21 | sets, clears or replaces the high half of flags 0x38 by mode (handbook game88); 0x1000000/0x2000000 passed to ... |
| `func_00373C20` | `anim2d_init` | function | game/game_373860 | read21 | read2's <type>_init: an unused animation's fields to defaults (rate 30, speed 1, grey colour, transforms reset) |
| `func_00373D60` | `anim2d_load` | function | game/game_373860 | read21 | func_00377390 builds an animation with it when no item has the data id yet (allocates the data and resource arrays) |
| `func_00374410` | `anim2d_copy` | function | game/game_373860 | read21 | copies data id, data block, camera bytes and resource arrays from another animation (func_00377390) |
| `func_00374520` | `anim2d_release` | function | game/game_373860 | read21 | ~Anim2D's body: frees instances, keys, data, unshared resources, then anim2d_init; the item stays allocated |
| `func_003746B0` | `anim2d_groups_dealloc` | function | game/game_373860 | read21 | the dealloc func_00100110 gets for the group array 0x110; whole body func_0014F780 |
| `func_003746C0` | `anim2d_res_dealloc` | function | game/game_373860 | read21 | the dealloc func_00100110 gets for the resource arrays 0x100 and 0x108; whole body func_0014F780 |
| `func_003746D0` | `anim2d_res_create_marked` | function | game/game_373860 | read21 | anim2d_res_create_2d on resource i of an active animation, then flags bit 0 (as anim2d_res_on_loaded_mark) |
| `func_00377570` | `anim2d_mgr_find_id` | function | game/game_373860 | read21 | index of the item whose data id (0xDC) is id, or -1; func_00377390 copies that item |
| `func_003775E0` | `anim2d_mgr_find_id_flags` | function | game/game_373860 | read21 | as func_00377570 and the item's flags share a bit with mask |
| `func_00374750` | `anim2d_pass_res` | function | game/game_373860 | read21 | hands the resource arrays to the other item of the same data id with flag 0x4000, which loses the flag |
| `func_00376EA0` | `anim2d_find_inst_id` | function | game/game_373860 | read21 | anim2d_inst_find_id on the animation's instances when data is loaded and id is 0-255 |
| `func_00376F00` | `anim2d_find_inst_order` | function | game/game_373860 | read21 | anim2d_inst_find_order likewise |
| `func_003747E0` | `anim2d_link_insts` | function | game/game_373860 | read21 | sets the parent (0x34) of each linked instance's object to the object of the instance whose id it names, else the ... |
| `func_00375870` | `anim2d_sort_insts` | function | game/game_373860 | read21 | qsort of the instances by anim2d_inst_compare_id and anim2d_link_insts while flags 0x800 is set |
| `func_00374A90` | `anim2d_step_keys` | function | game/game_373860 | read21 | reads keys from the data (anim2d_key_read), runs them on instances (anim2d_key_step, _run_res, _run_sub) and advances ... |
| `func_003758E0` | `anim2d_step_groups` | function | game/game_373860 | read21 | instances with flag 4: time 0xC wraps at the group's length and picks the member, whose unit model goes to the ... |
| `func_003760D0` | `anim2d_update` | function | game/game_373860 | read21 | one frame of an active animation: anim2d_step_keys, anim2d_sort_insts, anim2d_step_groups, func_00375A80 |
| `func_00376150` | `anim2d_draw` | function | game/game_373860 | read21 | scene_draw_object_lists' list type 5; draws the instances' units and image2d objects sorted with func_00376870 |
| `func_003764C0` | `anim2d_texture_bytes` | function | game/game_373860 | read21 | anim2d_res_texture_bytes calls it for nested animations; func_00377310 sums it over g_anim2d |
| `func_003768F0` | `anim2d_start` | function | game/game_373860 | read21 | rewinds a stopped animation (data position 0); with 0x8000 runs it through once in load-only mode first; then sets bits ... |
| `func_003769C0` | `anim2d_rewind` | function | game/game_373860 | read21 | time 0, data position back to data, frees the instances' objects and clears instances and keys, resets camera nodes |
| `func_00376D60` | `anim2d_free_insts` | function | game/game_373860 | read21 | frees the instance and key arrays and switches the marked camera nodes back on |
| `func_00376F60` | `anim2d_release_battle_obj` | function | game/game_373860 | read21 | releases the g_battle_mgr object at 0xCC (func_00305D00) in slot mode 0x20000000 and frees 0xD0 |
| `func_00377020` | `anim2d_alloc_inst` | function | game/game_373860 | read21 | first free instance, growing the array by 0x40 (anim2d_inst_array_grow) |
| `func_003770D0` | `anim2d_alloc_key` | function | game/game_373860 | read21 | first free key from index start, growing the array by 0x100 (anim2d_key_array_grow) |
| `func_00377180` | `anim2d_first_free_key` | function | game/game_373860 | read21 | index of the first key with bit 0 clear (keyCount when none) |
| `func_003771E0` | `anim2d_mgr_init` | function | game/game_373860 | read21 | clears the 32 items, the count, the 8 variables at 0x84 and the floats at 0xA4; returns the manager (anim2d_mgr_create) |
| `func_00377260` | `anim2d_mgr_delete` | function | game/game_373860 | read21 | deleting destructor: deletes every item, then the manager when flags > 0 (anim2d_mgr_destroy) |
| `func_00377310` | `anim2d_mgr_texture_bytes` | function | game/game_373860 | read21 | sum of func_003764C0 over the 32 items; anim2d_res_on_loaded keeps it under 0x200000 |
| `func_00377390` | `anim2d_mgr_load` | function | game/game_373860 | read21 | creates item i for a data id, copying the item that has it (func_00374410) or loading it (func_00373D60) |
| `func_00377430` | `anim2d_mgr_alloc` | function | game/game_373860 | read21 | allocates item i when free (0x118 bytes, func_00373C20) and counts it in |
| `func_003774C0` | `anim2d_mgr_free` | function | game/game_373860 | read21 | deletes item i and counts it out (script_op_anim2d_free) |
| `func_00377530` | `anim2d_mgr_find_free` | function | game/game_373860 | read21 | highest empty slot of the 32, -1 when full (handbook game34) |
| `func_003776C0` | `anim2d_mgr_update` | function | game/game_373860 | read21 | func_003760D0 on every item; called from game_systems_update |
| `func_00377720` | `anim2d_mgr_queue_draw` | function | game/game_373860 | read21 | scene_list_push of each item without flag 0x800000 on its layer (0x98) with its list node 0xB0 |
| `func_003777B0` | `actor_set_flags` | function | game/game_373860 | read21 | replaces, sets or clears actor flags by mode; script_op_actor_set_flags |
| `func_003777F0` | `actor_sync_entry` | function | game/game_373860 | read21 | copies the actor's position, scale and angles to its stage entry at once (func_002B03F0, func_002AFF50, func_002B0870) |
| `func_00377940` | `board_cell_point` | function | game/game_373860 | read21 | board_cell_pos of (x, y) with y + 0.2 and w 1 (z quirk in the handbook) |
| `func_003779B0` | `board_point_at` | function | game/game_373860 | read21 | board_cell_pos of the cell under pos (x / 10, z / 10), w 1 |
| `func_00377AD0` | `board_cell_from_pos` | function | game/game_373860 | read21 | func_00326BD0(pos.x, pos.z), the cell script_op_415750_21 measures distance with |
| `func_00377B20` | `actor_cell_index` | function | game/game_373860 | read21 | (s16)(x / 10) + (s16)(z / 10) * the current grid's width |
| `func_00377C00` | `actor_set_alpha` | function | game/game_373860 | read21 | func_0033A190 on the actor's stage entry; script_op_actor_set_alpha |
| `func_00377C20` | `actor_fade_alpha` | function | game/game_373860 | read21 | func_0033A190 with first, then alpha over b, c; script_op_actor_fade_remove passes 100, 0, 30 |
| `func_00377CD0` | `actor_facing_quarter` | function | game/game_373860 | read21 | the quarter turn 0-3 of the actor's heading plus pi + pi/4 |
| `func_00377D50` | `actor_clip_slot_set` | function | game/game_373860 | read21 | puts a clip (refs at 0x28 counted up) in actor slot i at 0x108, clearing the old one |
| `func_00377DB0` | `actor_clip_slot_clear` | function | game/game_373860 | read21 | clip_tick(clip, 0) on slot i unless it is the stage entry's own clip, then empties the slot |
| `UnkVoice373` | `Anim2DInst` | type | - | read21 | game_373860's view of game_36EB00's instance (flags, kind 0x04, parent id 0x07, object index 0x0A) |
| `UnkKeyRec` | `Anim2DRes` | type | - | read21 | the 0x10-byte resource at Anim2D 0x100 (flags at 0x07) |
| `UnkKeyXform` | `Anim2DXform` | type | - | read21 | the transform at Anim2D 0x00 and 0x60 (change bits 0x30, parent 0x34; func_002AFD20 resets it) |
| `func_002DE070` | `script_run` | function | game/game_2D9980 | read22 | decodes instructions (g_script_op_sizes) and calls their handlers from D_004158F0 until one returns 0x80 or more ... |
| `D_004158F0` | `g_script_ops` | data | data_3FE1E4 | read22 | handler table indexed by the opcode byte g_script_data.op in func_002DE070 |
| `func_002DE550` | `script_jump_switch` | function | game/game_2D9980 | read22 | adds the signed 16-bit entry n of an offset table at the current position (plus 2n) to g_script_pos; called by ... |
| `func_002DE600` | `script_vars_reset` | function | game/game_2D9980 | read22 | mode 0-4 clears all four variable blocks, frees all their buffers and clears, clears the current block, frees and ... |
| `func_002DE720` | `script_vars_switch` | function | game/game_2D9980 | read22 | moves g_script_vars by n blocks of 11 words through g_script_var_blocks with wrap-around, carrying word 8 |
| `func_002DE7A0` | `script_vars_alloc` | function | game/game_2D9980 | read22 | operator_new(size) into word `slot` of the current variable block, freeing the old one, marking bit `slot` of word 10 |
| `func_002DE860` | `script_vars_free` | function | game/game_2D9980 | read22 | frees every buffer the current variable block owns (mask word 10) and clears the words |
| `func_002DE910` | `script_thread_run` | function | game/game_2D9980 | read22 | loads a saved 0x15C-byte state into g_script_data, calls func_002DE070, saves it back; called for each thread by ... |
| `event_window_open` | `script_thread_new` | function | game/game_2D9980 | read22 | agrees with proposed-names (game25): allocates a 0x15C-byte saved interpreter state for `code` in slot i with a copy of ... |
| `event_window_close` | `script_thread_end` | function | game/game_2D9980 | read22 | sets bit 0 of the thread's flags (0x158), which func_002DEE10 frees after its pass |
| `func_002DEE10` | `script_threads_run` | function | game/game_2D9980 | read22 | saves g_script_data, runs func_002DE910 on each of the 255 threads without flag bits 0 or 1 (current index at 0x3FC) ... |
| `func_002DF200` | `script_thread_set_value` | function | game/game_2D9980 | read22 | stores a word at thread 0x94 (0xFE last, 0xFF current); its meaning is open |
| `func_002DF250` | `script_thread_value_reached` | function | game/game_2D9980 | read22 | 1 when thread 0x94 >= value or the thread is gone; the wait test of func_002DF200's word |
| `func_002DF2B0` | `script_thread_set_owner` | function | game/game_2D9980 | read22 | stores the owner byte at thread 0x98 |
| `func_002DF2F0` | `script_thread_get_owner` | function | game/game_2D9980 | read22 | returns the owner byte at thread 0x98 |
| `func_002DF330` | `script_thread_find_owner` | function | game/game_2D9980 | read22 | first thread other than the current one with this owner and flag bit 0 clear, -1 if none |
| `func_002DF3A0` | `script_thread_find_same` | function | game/game_2D9980 | read22 | first thread other than the current one with the same start (0x9C) as thread i, -1 if none |
| `func_002DF430` | `script_thread_find_free` | function | game/game_2D9980 | read22 | first empty slot from i to end, -1 if none |
| `g_event_windows` | `g_script_threads` | data | data_46E620 | read22 | the 0x40C-byte thread table func_002DEE10 runs (UnkScriptThreads); game16's window reading came from the opcodes that ... |
| `UnkScriptThread` | `ScriptThread` | type | - | read22 | saved interpreter state of a script thread: g_script_data's 0x9C bytes plus start, owner, variable blocks and flags |
| `UnkScriptThreads` | `ScriptThreads` | type | - | read22 | the 255 thread slots with the current and last indexes |
| `func_002DF480` | `script_op_halt` | function | game/game_2D9980 | read22 | returns 0x80 without advancing, so the script waits on it for good |
| `func_002DF490` | `script_op_goto` | function | game/game_2D9980 | read22 | sets g_script_pos to a 16-bit operand (absolute, unlike script_op_jump) |
| `func_002DF4E0` | `script_op_goto_far` | function | game/game_2D9980 | read22 | sets g_script_pos to a 32-bit operand |
| `func_002DF540` | `script_op_call` | function | game/game_2D9980 | read22 | pushes code + pos on g_script_data.stack and goes to a 32-bit position; overflow at 16 restarts script 2 |
| `func_002DF600` | `script_op_call_return` | function | game/game_2D9980 | read22 | pops the call stack into code with pos 0; underflow restarts script 2 (script_op_return is game_39B9F0's flagged form) |
| `func_002DF670` | `script_op_call_drop` | function | game/game_2D9980 | read22 | drops the top of the call stack |
| `func_002DF6A0` | `script_op_run_file_script` | function | game/game_2D9980 | read22 | loads script file op[1..2] of group 4 into buf0 (func_002B17D0, func_002B1F30) and runs its script op[0] & 0x7F, as a ... |
| `func_002DF8E0` | `script_op_run_script` | function | game/game_2D9980 | read22 | runs script op[0] & 0x7F of D_0044D070, as a call when bit 7 is clear, else emptying the stack |
| `D_0048FF24` | `g_script_file_id` | data | data_46E620 | read22 | id of the group-4 script file in buf0; func_002DF6A0 skips the load when it matches, bit 15 ids are relative to it |
| `D_0049B890` | `g_script_file_handle` | data | data_46E620 | read22 | load handle of func_002DF6A0's script file (func_002B17D0, polled by func_002B1F30) |
| `func_002DDAA0` | `script_op_actor_color` | function | game/game_2D9980 | read22 | sub-opcode dispatcher through jtbl_004158D8; all three handlers act on actor op[0]'s stage entry colour |
| `script_op_4158D8_0` | `script_op_actor_fade_color` | function | game/game_2D9980 | read22 | actor_fade_color twice: to op[1..4] at once, then to op[5..8] over op[9..10], offset by the board item's colour at 0x1C |
| `script_op_4157B0_26` | `script_op_actor_ring_place` | function | game/game_2D9980 | read22 | puts the eight actors of row op[0] (0, 10 or 20) on a circle of radius 80, starting at the cursor's direction; handbook ... |
| `script_op_4157B0_27` | `script_op_actor_ring_turn` | function | game/game_2D9980 | read22 | turns the turn player's ring of eight actors by 45 degrees from the pad (handbook gamenear3) |
| `script_op_4157B0_28` | `script_op_cursor_save` | function | game/game_2D9980 | read22 | stores the battle cursor index in the turn player's field unk13, unk11 or unk12 (op[0] 0-2) and makes actor index + 0 ... |
| `script_op_4157B0_29` | `script_op_cursor_restore` | function | game/game_2D9980 | read22 | sets the battle cursor from the turn player's field unk13, unk11 or unk12 (op[0]) |
| `script_op_4157B0_38` | `script_op_actor_wait_track` | function | game/game_2D9980 | read22 | 0x80 until track_check_end on actor op[0]'s entry track or g_script_data.timer reaches op[1..2] |
| `script_op_4157B0_44` | `script_op_actor_place_on_cell` | function | game/game_2D9980 | read22 | puts actor op[0] at cell (op[1], op[2]) centre, at the cell's height byte 0xC * 1.25, facing its side's angle ... |
| `script_op_4157B0_54` | `script_op_actor_flag_set` | function | game/game_2D9980 | read22 | flag_set or flag_clear (op[1]) of flag 0x160 + actor op[0] |
| `ScriptState.unk94` | `value` | field | - | read24 | the word a script thread sets and waits on (ScriptThread.value is the same word of a saved state) |
| `func_00365C60` | `board_actors_update_shadows` | function | game/game_3654B0 | read23 | places each board actor's second stage entry 0.2 above the cell under it, hides it over kind cells, sizes it by height ... |
| `func_00366400` | `board_cell_world_height` | function | game/game_3654B0 | read23 | 1.25f * cells[x + y * w].height as int |
| `func_00366460` | `board_edit_overlays_rebuild` | function | game/game_3654B0 | read23 | script_op_415F10_10 (debug editor): kind 8 refs 0x58/0x60/0x64/0x68 from cells flagged 0x8000/0x1000/0x2000 via ... |
| `func_00366960` | `board_cells_rect_set_flags` | function | game/game_3654B0 | read23 | ORs bits into (or ANDs with) the flags of a cell rectangle between two cell indices |
| `func_00366A90` | `board_marked_cells_raise` | function | game/game_3654B0 | read23 | cells with flag 0x2000 get height += amount within -99..99, copied to the shown grid |
| `func_00366EC0` | `board_marked_cells_set_id` | function | game/game_3654B0 | read23 | cells with flag 0x2000 get the id, board and shown grid |
| `func_00366F30` | `board_sort_cells_by_height` | function | game/game_3654B0 | read23 | bubble sort of cell indices by height; game23's board_sortCellsByHeight in snake case |
| `func_00366FC0` | `board_quad_color_none` | function | game/game_3654B0 | read23 | four RGBA colours all 0 |
| `func_00367010` | `board_quad_color_green` | function | game/game_3654B0 | read23 | four RGBA colours 0,F0,40,80 |
| `func_00367060` | `board_quad_color_green2` | function | game/game_3654B0 | read23 | four RGBA colours 0,F0,40,80 (same as func_00367010, other callers) |
| `func_003670B0` | `board_quad_color_blue` | function | game/game_3654B0 | read23 | four RGBA colours 0,40,F0,40 |
| `func_00367100` | `board_quad_color_dark_green` | function | game/game_3654B0 | read23 | four RGBA colours 0,60,0,40 |
| `func_00367150` | `board_quad_color_grey` | function | game/game_3654B0 | read23 | four RGBA colours 60,60,60,20 |
| `func_003671A0` | `board_digit_uv` | function | game/game_3654B0 | read23 | uv of the tens or units digit in a 128-wide texture, 13-px cells, widths D_00416570 |
| `func_00367350` | `board_hex_digit_uv` | function | game/game_3654B0 | read23 | uv of nibble 0-3 of a 16-bit value in the same digit texture |
| `func_003674E0` | `board_highlight_build` | function | game/game_3654B0 | read23 | returns the highlight geometry board_highlight_rebuild/show hand to g_scene (handbook Highlights) |
| `func_003690F0` | `board_flagged_cells_build` | function | game/game_3654B0 | read23 | geometry of the cells whose flags have the mask, sorted by height, digit uvs; debug editor overlays |
| `func_00369D30` | `board_cell_geometry_update` | function | game/game_3654B0 | read23 | per-cell geometry (group84): vertex height 1.25 * cell height, alpha from func_00366360 or flag 0x42D (gamefree15) |
| `func_0036A5B0` | `board_cell_tile_at` | function | game/game_3654B0 | read23 | tile number (tileIndex) of cell (x, y) |
| `func_0036A610` | `board_cell_solid_at` | function | game/game_3654B0 | read23 | func_0036BE80 on cell (x, y)'s id |
| `func_0036A6A0` | `board_cell_side_value` | function | game/game_3654B0 | read23 | D_0041BE60[tile][side] + g_cell_bonus[cell][side] |
| `func_0036A710` | `board_cell_side_value_add` | function | game/game_3654B0 | read23 | adds to g_cell_bonus[cell][side] keeping the sum within 0..100 |
| `func_0036A820` | `board_cell_side_value_at` | function | game/game_3654B0 | read23 | func_0036A6A0 by (x, y) |
| `func_0036A8B0` | `board_cell_side_value_add_at` | function | game/game_3654B0 | read23 | func_0036A710 by (x, y) |
| `func_0036AA20` | `board_tile_side_bonus` | function | game/game_3654B0 | read23 | D_004206D0[tile][side] + D_00492458[side], 0 when none, kept >= 0 |
| `func_0036AAD0` | `board_timer_step` | function | game/game_3654B0 | read23 | called per board timer while its count is above 1 (script_op_4243C0_78); changes cell values (func_0036A710/A8B0) |
| `func_0036BE80` | `board_tile_solid` | function | game/game_3654B0 | read23 | TileDef.solid of the cell id's tile |
| `func_0036C000` | `board_tile_kind` | function | game/game_3654B0 | read23 | TileDef.kind of the cell id's tile |
| `func_0036C050` | `board_cell_kind` | function | game/game_3654B0 | read23 | TileDef.kind of g_board cell index's tile |
| `func_0036C0B0` | `board_cell_kind_at` | function | game/game_3654B0 | read23 | TileDef.kind of g_board cell (x, y)'s tile |
| `func_0036C1C0` | `board_cell_effect_start` | function | game/game_3654B0 | read23 | script_op_board_cell_effect's work at a cell, with g_camera (not read in detail) |
| `func_0036C6F0` | `cam_anims_reset` | function | game/game_3654B0 | read23 | zeroes all 6 g_cam_anims, clip slots -1, index -1 |
| `func_0036C770` | `cam_anim_set_clip` | function | game/game_3654B0 | read23 | puts a stage clip and its animation in a clip slot of the current node's g_cam_anims entry |
| `func_0036CD80` | `cam_anim_clear_clips` | function | game/game_3654B0 | read23 | frees one clip slot or all 16 (index < 0); camera_set_state(0, 0) when it was playing |
| `func_0036CED0` | `cam_anim_is_done` | function | game/game_3654B0 | read23 | pos past end (or start when speed < 0), flag 8 clear; game23's camAnim_isDone in snake case |
| `func_0036CFD0` | `cam_anim_set_end` | function | game/game_3654B0 | read23 | end = seconds frames at 60/s in ns, within length |
| `func_0036D560` | `cam_anim_step` | function | game/game_3654B0 | read23 | pos += frame time * speed / 1000; loops (flag 1), clamps, chains to next slot (flag 8) |
| `func_0036D760` | `cam_anim_play` | function | game/game_3654B0 | read23 | starts a clip slot with speed and flags, camera handler func_0036DA40; game23's camAnim_play in snake case |
| `func_0036D8E0` | `cam_anim_start` | function | game/game_3654B0 | read23 | cam_anim_play with speed 1000 and flags 0 |
| `func_0036DA40` | `camera_state_anim` | function | game/game_3654B0 | read23 | camera handler set by cam_anim_play: steps (func_0036D560) and applies the node's animation; like ... |
| `D_004206D0` | `g_tile_side_bonus` | data | data_416C18 | read23 | per tile type, per side bonus read by func_0036AA20/func_0036AA70 and actor_element_bonus |
| `D_0041BE60` | `g_tile_side_value` | data | data_416C18 | read23 | per tile, per side base value of a cell (func_0036A6A0), g_cell_bonus adds to it |
| `D_00492458` | `g_side_bonus` | data | data_46E620 | read23 | per side amount func_0036AA20 adds to g_tile_side_bonus; cleared with g_cell_bonus by script_op_4243C0_78 |
| `func_0036C930` | `cam_anim_load_clips` | function | game/game_3654B0 | read23 | multi-step: starts stage clips (stage_start_clip_data), waits, fills free g_cam_anims clip slots with their animations |
| `script_op_416000_0` | `script_op_vars_reset` | function | game/game_2F5850 | read24 | calls script_vars_reset(op[0]) and nothing else |
| `script_op_416000_1` | `script_op_vars_next` | function | game/game_2F5850 | read24 | script_vars_switch(1): the next variable block, wrapping |
| `script_op_416000_2` | `script_op_vars_prev` | function | game/game_2F5850 | read24 | script_vars_switch(-1): the previous variable block, wrapping |
| `script_op_416000_3` | `script_op_var_set` | function | game/game_2F5850 | read24 | stores a 16-bit operand (or flags read as a number, or a variable it names) in variable op[0] |
| `script_op_416000_5` | `script_op_var_add_range` | function | game/game_2F5850 | read24 | adds a signed operand to a variable, then clamps (mode bit 0) or wraps (bit 1) it into a range |
| `script_op_416000_7` | `script_op_jump_on_var` | function | game/game_2F5850 | read24 | script_jump_table(var - low, 7) when the variable is in range: a jump table on a variable |
| `script_op_416000_9` | `script_op_var_count_bits` | function | game/game_2F5850 | read24 | stores the number of set bits of an operand in a variable |
| `script_op_416000_10` | `script_op_jump_on_var_mask` | function | game/game_2F5850 | read24 | as script_op_416000_7, counting only the entries whose bit is set in a 32-bit mask |
| `script_op_416000_11` | `script_op_var_scroll_to` | function | game/game_2F5850 | read24 | moves the range [var, var + size) so it holds a value, inside bounds (a list cursor) |
| `script_op_416000_12` | `script_op_var_read_mem` | function | game/game_2F5850 | read24 | reads a byte, halfword or word (signed or not) at an index of the address a variable holds into a variable |
| `func_002F6620` | `script_op_mem_print_pools` | function | game/game_2F5850 | read24 | main-table opcode 0x1F (D_004158F0 entry); calls mem_print_pools and returns 1 |
| `script_op_416040_0` | `script_op_thread_start` | function | game/game_2F5850 | read24 | script_thread_new(slot op[0], code at a signed offset); slot 0xFF takes script_thread_find_free(0x80, 0xFE) |
| `script_op_416040_1` | `script_op_thread_end` | function | game/game_2F5850 | read24 | script_thread_end(op[0]) and returns 0x81 |
| `script_op_416040_2` | `script_op_thread_set_value` | function | game/game_2F5850 | read24 | script_thread_set_value(op[0], op[1]) |
| `script_op_416040_3` | `script_op_thread_wait_value` | function | game/game_2F5850 | read24 | returns 0x80 until script_thread_value_reached(op[0], op[1]) |
| `script_op_416040_4` | `script_op_thread_set_owner` | function | game/game_2F5850 | read24 | script_thread_set_owner(op[0], actor_resolve_code(op[1], 0)) |
| `script_op_416040_5` | `script_op_thread_wait_owner` | function | game/game_2F5850 | read24 | returns 0x80 while script_thread_find_owner finds another live thread with thread op[0]'s owner |
| `script_op_416040_6` | `script_op_thread_end_owner` | function | game/game_2F5850 | read24 | script_thread_end on script_thread_find_owner(actor_resolve_code(op[0])) when one is found |
| `script_op_416040_7` | `script_op_thread_start_5D` | function | game/game_2F5850 | read24 | script_thread_new in slot 0x5D (owner 0x1F) unless it exists or D_00503068 bit 0 |
| `script_op_416040_8` | `script_op_thread_start_5E` | function | game/game_2F5850 | read24 | script_thread_new in slot 0x5E (owner 0x1F) unless it exists |
| `script_op_416040_9` | `script_op_jump_on_thread_same` | function | game/game_2F5850 | read24 | absolute jump when script_thread_find_same(op[0]) finds a thread (plus an owner test whose purpose is open) |
| `script_op_416040_11` | `script_op_jump_on_thread` | function | game/game_2F5850 | read24 | moves g_script_data.code to a signed offset when slot op[1] holds a thread (op[0] != 0) or is empty (op[0] == 0) |
| `script_op_416070_0` | `script_op_song_start` | function | game/game_2F5850 | read24 | queues commands 0x06, 0x07, the group and song (op[0], op[1]) and volume op[2] unless func_002FDD20 says it plays; sets ... |
| `script_op_416070_4` | `script_op_sound_play` | function | game/game_2F5850 | read24 | queues command 0x08/0x09 for sound op[1..2] of bank op[0] |
| `script_op_416070_6` | `script_op_sound_stop` | function | game/game_2F5850 | read24 | stops sound op[0..1] of bank op[2] on the first channel that holds it (a streamed one fading over op[3]) |
| `script_op_416070_10` | `script_op_voice_play` | function | game/game_2F5850 | read24 | queues command 0x0C (a voice) for id op[0..1] when g_settings bit 1 is set |
| `script_op_416070_18` | `script_op_sound_play_at` | function | game/game_2F5850 | read24 | func_00303D40 with sound op[2..3] of bank op[4], a position from op[5..10] and volume op[11] |
| `script_op_416070_21` | `script_op_channel_play` | function | game/game_2F5850 | read24 | plays the sound of g_sound_channels[op[1]] at volume op[2] (stream or not) |
| `script_op_416070_22` | `script_op_channel_stop` | function | game/game_2F5850 | read24 | stops the sound of g_sound_channels[op[1]], fading over op[2] |
| `func_002F8620` | `script_op_battle_obj` | function | game/game_2F5850 | read24 | dispatcher of jtbl_00416100 by g_script_subop, whose handlers in game_2F8650 act on the battle manager's objects |
| `func_00340C20` | `ss_module_register` | function | game/game_340C20 | read25 | app_register_modules calls it; queues the four ss* registerClass thunks; game2's ssModule_register in read1's ... |
| `func_00340C60` | `ss_module_init` | function | game/game_340C20 | read25 | one-time static flag each arkRegister of the file runs first; game2's ssModule_init, snake case as particle_module_init |
| `func_00340C90` | `registerClass__15ssTimeTransformFv` | function | game/game_340C20 | read25 | func_0015E780(func_00340CA0), as registerClass__13ParticleArrayFv |
| `func_00340CA0` | `arkRegister__15ssTimeTransformFv` | function | game/game_340C20 | read25 | func_0015E830 with "ssTimeTransform", abstract, igGroup parent, size 0x2C |
| `func_00340DD0` | `getClassMeta__15ssTimeTransformFv` | function | game/game_340C20 | read25 | returns D_00503300, registering first |
| `func_00340E20` | `arkRegisterFields__15ssTimeTransformFv` | function | game/game_340C20 | read25 | fields _bias, _scale, _duration at 0x20-0x28 |
| `func_00340E90` | `instantiateVtable__21ssExBlendFunctionAttrFv` | function | game/game_340C20 | read25 | temporary object, reads its vtable; vtable D_0046E2F0, passed to func_0015E830 by func_00340FA0 |
| `func_00340F90` | `registerClass__21ssExBlendFunctionAttrFv` | function | game/game_340C20 | read25 | func_0015E780(func_00340FA0) |
| `func_00340FA0` | `arkRegister__21ssExBlendFunctionAttrFv` | function | game/game_340C20 | read25 | func_0015E830 with "ssExBlendFunctionAttr", igBlendFunctionAttr parent, size 0x28 |
| `func_003410D0` | `getClassMeta__21ssExBlendFunctionAttrFv` | function | game/game_340C20 | read25 | returns D_00503320, registering first |
| `func_00341130` | `arkRegisterFields__21ssExBlendFunctionAttrFv` | function | game/game_340C20 | read25 | field _haveVertexColor at 0x24 |
| `func_003411A0` | `instantiateVtable__25ssCustomAnimationCombinerFv` | function | game/game_340C20 | read25 | temporary object, reads its vtable (D_0046E400); passed by func_00341420 |
| `func_00341260` | `__dt__19igAnimationCombinerFv` | function | game/game_340C20 | read25 | game2 proposal kept: stores igAnimationCombiner's, igAnimationSystem's, igNamedObject's vtables in turn, releasing ... |
| `func_00341410` | `registerClass__25ssCustomAnimationCombinerFv` | function | game/game_340C20 | read25 | func_0015E780(func_00341420) |
| `func_00341420` | `arkRegister__25ssCustomAnimationCombinerFv` | function | game/game_340C20 | read25 | func_0015E830 with "ssCustomAnimationCombiner", igAnimationCombiner parent, size 0x40 |
| `func_00341560` | `getClassMeta__25ssCustomAnimationCombinerFv` | function | game/game_340C20 | read25 | returns D_00503330, registering first |
| `func_003415C0` | `arkRegisterFields__25ssCustomAnimationCombinerFv` | function | game/game_340C20 | read25 | field-setup slot: no fields, sets _writeProxy to igAnimationCombiner's getClassMeta, registers the cleanup |
| `func_00341A10` | `getMeta__25ssCustomAnimationCombinerFv` | function | game/game_340C20 | read25 | returns D_00503330; slot 0x50 of vtable D_0046E400 (game2) |
| `func_00341640` | `instantiateVtable__19ssBlendFunctionAttrFv` | function | game/game_340C20 | read25 | temporary object, reads its vtable (D_0046E380); passed by func_00341790 |
| `func_00341780` | `registerClass__19ssBlendFunctionAttrFv` | function | game/game_340C20 | read25 | func_0015E780(func_00341790) |
| `func_00341790` | `arkRegister__19ssBlendFunctionAttrFv` | function | game/game_340C20 | read25 | func_0015E830 with "ssBlendFunctionAttr", igBlendFunctionAttr parent, size 0x30 |
| `func_003418D0` | `getClassMeta__19ssBlendFunctionAttrFv` | function | game/game_340C20 | read25 | returns D_00503338, registering first |
| `func_00341920` | `arkRegisterFields__19ssBlendFunctionAttrFv` | function | game/game_340C20 | read25 | fields _alpha (1.0), _haveVertexColor, _linkMaterial; sets igBlendFunctionAttr's _abstractProxy |
| `D_00503300` | `_Meta__15ssTimeTransform` | data | data_46E620 | read25 | game2 proposal: passed to func_0015E830 with "ssTimeTransform" |
| `D_00503320` | `_Meta__21ssExBlendFunctionAttr` | data | data_46E620 | read25 | game2 proposal: passed with "ssExBlendFunctionAttr" |
| `D_00503330` | `_Meta__25ssCustomAnimationCombiner` | data | data_46E620 | read25 | game2 proposal: passed with "ssCustomAnimationCombiner" |
| `D_00503338` | `_Meta__19ssBlendFunctionAttr` | data | data_46E620 | read25 | game2 proposal: passed with "ssBlendFunctionAttr" |
| `D_00503308` | `ssTimeTransform_k_bias` | data | data_46E620 | read25 | index slot of field _bias (igImage_k_bitsDepth style) |
| `D_00503310` | `ssTimeTransform_k_scale` | data | data_46E620 | read25 | index slot of field _scale |
| `D_00503318` | `ssTimeTransform_k_duration` | data | data_46E620 | read25 | index slot of field _duration |
| `D_00503328` | `ssExBlendFunctionAttr_k_haveVertexColor` | data | data_46E620 | read25 | index slot of field _haveVertexColor |
| `D_00503340` | `ssBlendFunctionAttr_k_alpha` | data | data_46E620 | read25 | index slot of field _alpha |
| `D_00503348` | `ssBlendFunctionAttr_k_haveVertexColor` | data | data_46E620 | read25 | index slot of field _haveVertexColor |
| `D_00503350` | `ssBlendFunctionAttr_k_linkMaterial` | data | data_46E620 | read25 | index slot of field _linkMaterial |
| `D_0046E2F0` | `__vt__21ssExBlendFunctionAttr` | data | game/game_340C20_vtables | read25 | game2 proposal: vtable func_00340E90 stores; getMeta slot 0x50 func_00340680 |
| `D_0046E380` | `__vt__19ssBlendFunctionAttr` | data | game/game_340C20_vtables | read25 | game2 proposal: vtable func_00341640 stores; getMeta slot func_00340C10 |
| `D_0046E400` | `__vt__25ssCustomAnimationCombiner` | data | game/game_340C20_vtables | read25 | game2 proposal: vtable func_003411A0 stores; getMeta slot func_00341A10 |
| `func_00312150` | `math_angles_to_direction` | function | game/game_312140 | read25 | rotates the base vector D_004FE090 by the three angles' matrix (func_001DA4B0) and normalises it; the inverse of ... |
| `func_00312240` | `math_direction_to_angles` | function | game/game_312140 | read25 | handbook 3.5: pitch asin(y / length), yaw acos against D_004FE090, z 0, w 1 (game/orient.h) |
| `func_00312F30` | `node_link_blend_materials` | function | game/game_312140 | read25 | walks the tree; an igAttrSet's ssBlendFunctionAttr with _haveVertexColor gets the set's igMaterialAttr as _linkMaterial ... |
| `func_003130B0` | `datapump_info_get_duration` | function | game/game_312140 | read25 | handbook: _timeDuration of the last pump's _dpi->_source, found by field name |
| `func_00315820` | `attrlist_add_blend_function` | function | game/game_312140 | read25 | ssBlendFunctionAttr from flag bits 29-30 (pair table D_004419E0) added to owner->0x20, blend state on when mode & 1 ... |
| `func_00315A60` | `attrlist_add_blend_state` | function | game/game_312140 | read25 | igBlendStateAttr (slot 0x78 mode) added to owner->0x20 when owner is set; returns it |
| `func_00315B30` | `attrlist_add_texture_state` | function | game/game_312140 | read25 | igTextureStateAttr (slot 0x78 arg) added to owner->0x20 |
| `func_00315BC0` | `attrlist_add_texture_bind` | function | game/game_312140 | read25 | igTextureAttr with image index _texId, an igTextureBindAttr for it added to owner->0x20 (nothing for -1); returns the ... |
| `func_00315D10` | `attrlist_add_lighting_state` | function | game/game_312140 | read25 | igLightingStateAttr (slot 0x78 value) added to owner->0x20 when owner is set |
| `func_00315DB0` | `attrlist_add_depth_write_state` | function | game/game_312140 | read25 | igDepthWriteStateAttr (slot 0x78 enabled) added to owner->0x20; returns it |
| `func_00315E80` | `attrlist_add_depth_state` | function | game/game_312140 | read25 | igDepthStateAttr (slot 0x78 enabled) added to owner->0x20 |
| `func_00315F20` | `attrlist_add_cull_face` | function | game/game_312140 | read25 | igCullFaceAttr (slot 0x7C 1, slot 0x78 0) added to owner->0x20; returns it |
| `func_00315FF0` | `attrlist_add_material_mode` | function | game/game_312140 | read25 | igMaterialModeAttr (mode at 0x0C) added to owner->0x20 |
| `func_00316510` | `attrlist_get` | function | game/game_312140 | read25 | owner->0x20 (attribute list) element index |
| `func_00316710` | `vtx_write_points_2d` | function | game/game_312140 | read25 | locks positions and colours of a vertex array, writes count x/y points at z and packed RGBA colours from start |
| `func_003168A0` | `vtx_write_points` | function | game/game_312140 | read25 | as func_00316710 with x/y/z points |
| `func_00316CA0` | `vtx_write_rect` | function | game/game_312140 | read25 | four corner positions of a rectangle at z and four packed colours from start; returns 4 (scene_add_quad ... |
| `func_00316EE0` | `group_wrap_children` | function | game/game_312140 | read25 | handbook 3.18: moves node's children under target (func_00214250/func_00214590), then adds target under node; returns ... |
| `func_00317000` | `group_take_children` | function | game/game_312140 | read25 | handbook 3.18: moves every child of source under group (func_00214250, func_002143F0); returns group |
| `func_003173F0` | `group_get_child` | function | game/game_312140 | read25 | child index of the list at 0x1C (igGroup's children, as UnkGroupView) |
| `func_00317410` | `group_child_count` | function | game/game_312140 | read25 | count of the list at 0x1C, 0 when none |
| `func_00317430` | `group_cast` | function | game/game_312140 | read25 | object if it is an igGroup (ig_object_is_of_type), else NULL; out-of-line copy of the file's UnkGroup_cast |
| `func_00317480` | `objlist_get` | function | game/game_312140 | read25 | data[index] of an Alchemy object list |
| `func_00317860` | `object_get_name` | function | game/game_312140 | read25 | an igNamedObject's _name string, or the empty string D_004418E8 |
| `func_00317B10` | `node_visit_tree_with_matrix` | function | game/game_312140 | read25 | depth-first walk calling visit(child, world matrix, arg) on children of a type; NULL when visit stops it |
| `func_00317CB0` | `node_get_world_matrix` | function | game/game_312140 | read25 | multiplies the igTransform matrices from node up through its parents (slot 0x58), animated at frame when >= 0 |
| `UnkHolder` | `VtxWriter` | type | - | read25 | the vertex writer of vtxwriter_lock/put_quad/unlock: stream pointers, strides and three locks |
| `UnkVtxPos` | `VtxPos` | type | - | read25 | x, y, z floats written as vertex positions (func_003168A0) |
| `UnkVtxColor` | `VtxColor` | type | - | read25 | r, g, b, a bytes packed into a vertex colour word (game_312140, game_2B2C00) |
| `UnkListOwner` | `AttrSetView` | type | - | read25 | igAttrSet view: igGroup children list at 0x1C, attribute list at 0x20 (attrlist_find_type on UnkAttrSet_cast) |
| `func_003170D0` | `node_visit_tree` | function | game/game_312140 | read25 | depth-first: visit(child, arg) on each child of type meta (any when NULL), recursing into igGroups; NULL when visit ... |
| `func_003161F0` | `attrlist_find_type_inherited` | function | game/game_312140 | read25 | attrlist_find_type on node when it is an igAttrSet, else on its first parent (slot 0x58), recursing up (m2c draft; the ... |
| `script_op_416260_0` | `script_op_choice` | function | game/game_2F9AF0 | cdraft5 | walks a list of choices (signed length, pad mask, flag byte, optional game flag and sound) until one whose pad mask is ... |
| `script_op_4162D0_8` | `script_op_screen_light_set_rect` | function | game/game_2FC0B0 | read26 | op[2] and four 16-bit operands passed as a rectangle to light_set_rect (screen lights of game_31DE60; script_op_light_* ... |
| `script_op_4162D0_9` | `script_op_screen_light_set_color` | function | game/game_2FC0B0 | read26 | RGBA operands to light_set_color |
| `script_op_4162D0_10` | `script_op_screen_light_set_colors` | function | game/game_2FC0B0 | read26 | four RGBA operands to light_set_colors |
| `script_op_4162D0_11` | `script_op_screen_light_set_alpha` | function | game/game_2FC0B0 | read26 | alpha operand to light_set_alpha |
| `script_op_4162D0_12` | `script_op_screen_light_set_blend` | function | game/game_2FC0B0 | read26 | (code[3] + 1) << 29 to light_set_blend |
| `script_op_4162D0_14` | `script_op_screen_light_setup` | function | game/game_2FC0B0 | read26 | light_set_rect, light_set_color, light_set_blend and light_set_list on one light with no animation |
| `script_op_4162D0_15` | `script_op_screen_light_set_pass` | function | game/game_2FC0B0 | read26 | signed byte operand to light_set_pass |
| `func_002FCA90` | `snd_volume_ramps_update` | function | game/game_2FC0B0 | read26 | status 0x82/0x83 of D_0049BE9C[0..1] and D_0049BF38 to the up/down ramp steps |
| `func_002FCB60` | `snd_driver_song_ramp_up` | function | game/game_2FC0B0 | read26 | 16.16 level towards target over frames, sent as RPC 0x04080000 song volume |
| `func_002FCC80` | `snd_driver_song_ramp_down` | function | game/game_2FC0B0 | read26 | as snd_driver_song_ramp_up downwards; at level 0 status 0x85 and func_002FEAB0 |
| `func_002FCDD0` | `snd_voice_song_ramp_up` | function | game/game_2FC0B0 | read26 | 16.16 level towards target, written to the voices by func_002FCF60 |
| `func_002FCE80` | `snd_voice_song_ramp_down` | function | game/game_2FC0B0 | read26 | as snd_voice_song_ramp_up downwards; at level 0 status 0x85 and func_002FEB30 |
| `func_002FCF60` | `snd_voice_song_apply_volume` | function | game/game_2FC0B0 | read26 | sceSdRemote VOLL/VOLR of voiceL/voiceR from the level, stereo by g_settings bit 0 |
| `func_002FDAF0` | `snd_load_queue_add` | function | game/game_2FC0B0 | read26 | fills the first free of eight 0x40-byte load slots of D_0049BB80, counts D_0049BD80 |
| `func_002FDBD0` | `snd_rpc_call` | function | game/game_2FC0B0 | read26 | sceSifCallRpc on D_0049D700 with cmd, reply in D_0049D6C0 (proposed-names sendSoundCommand, game24; snake_case and kept ... |
| `func_002FDD20` | `snd_song_is_playing` | function | game/game_2FC0B0 | read26 | status 0x81 and group/song match on D_0049BF34 (group < 0x80) or D_0049BF38; song opcodes wait on it |
| `func_002FDDB0` | `snd_init` | function | game/game_2FC0B0 | read26 | loads LIBSD, SDRDRV, MODMIDI, MODSEIN, MODHSYN, SNDCTLTX IRX modules, sceSifBindRpc, resets queue and songs; called ... |
| `func_002FE4D0` | `snd_update` | function | game/game_2FC0B0 | read26 | per-frame: func_003041B0, ramps, loads, one queued command; called from the main loop func_002B6C80 |
| `func_002FE6B0` | `snd_effect_on` | function | game/game_2FC0B0 | read26 | sceSdRemote EVOLL/EVOLR 0x1428/0x2850 and VMIXEL/VMIXER on both cores; the movie opcode func_002BACC0 calls both |
| `func_002FE770` | `snd_effect_off` | function | game/game_2FC0B0 | read26 | EVOL and VMIXEL/VMIXER 0, VMIXL/VMIXR all voices |
| `func_002FE830` | `snd_channel_free` | function | game/game_2FC0B0 | read26 | channel 0x80 frees the driver song's IOP blocks, else g_sound_channels[ch] = 0xFFFF and its blocks freed |
| `func_002FEAB0` | `snd_driver_song_stop` | function | game/game_2FC0B0 | read26 | RPC 0x01070000 then snd_channel_free(0x80) |
| `func_002FEB30` | `snd_voice_song_stop` | function | game/game_2FC0B0 | read26 | RPC 0x040F0000 with its index, status 0x80, frees its four IOP heap blocks |
| `func_002FEC40` | `snd_voice_songs_stop` | function | game/game_2FC0B0 | read26 | func_002FEB30 on D_0049BF34 and the record after it |
| `func_002FED90` | `snd_sound_play` | function | game/game_2FC0B0 | read26 | takes a free one of the eight started-sound entries, RPC 0x04120000 and 0x01130000; script_op_sound_play's non-stream ... |
| `func_002FF0F0` | `snd_sound_stop` | function | game/game_2FC0B0 | read26 | RPC 0x01140000 for each entry matching id/bank, entry freed; script_op_sound_stop |
| `func_002FF220` | `snd_sound_stop_all` | function | game/game_2FC0B0 | read26 | RPC 0x01140000 for every used entry |
| `func_002FF330` | `snd_channel_play_scaled` | function | game/game_2FC0B0 | read26 | volume 0.0-1.0 as 127 * volume, time 0x3C, to func_002FF370 |
| `func_002FF370` | `snd_channel_play` | function | game/game_2FC0B0 | read26 | RPC 0x04180000 word 0 = 0 on the channel whose g_sound_channels id is id \| 0x8000 |
| `func_002FF500` | `snd_channel_stop` | function | game/game_2FC0B0 | read26 | RPC 0x04180000 word 0 = 2 at once (time 0xFFFF) or 1 with a fade time |
| `func_002FF680` | `snd_channel_stop_all` | function | game/game_2FC0B0 | read26 | RPC 0x04180000 word 0 = 2 for every channel that holds a sound |
| `func_002FF960` | `snd_voice_is_playing` | function | game/game_2FC0B0 | read26 | RPC 0x011B0000 reply non-zero; the message window waits on it for speech (queue kind 0x0C) |
| `func_002FFA10` | `snd_voice_cancel_queued` | function | game/game_2FC0B0 | read26 | turns queued 0x0C (voice) commands into 0x0F |
| `func_002FFAC0` | `snd_voice_stop` | function | game/game_2FC0B0 | read26 | clears D_0049D6A8's timer and sends RPC 0x011D0000; called with the voice opcodes and message windows |
| `func_002FFB40` | `snd_buffer_free` | function | game/game_2FC0B0 | read26 | frees the 0x50000-byte IOP heap block D_0049D6A0 (func_00289DA8) |
| `func_002FFB80` | `snd_buffer_alloc` | function | game/game_2FC0B0 | read26 | SifAllocIopHeap(0x50000) into D_0049D6A0 when none |
| `func_002FFBC0` | `snd_voice_count_queued` | function | game/game_2FC0B0 | read26 | counts queued commands with top byte 0x0C |
| `func_00300310` | `snd_driver_song_play` | function | game/game_2FC0B0 | read26 | song byte of the running command, its IOP block D_0049BF50[song], RPC 0x01050000, status 0x81 |
| `D_0049BB80` | `g_snd` | data | data_46E620 | read26 | the sound system's state: load slots, command queue, songs, started sounds, channels (UnkSoundBank) |
| `D_0049BE9C` | `g_snd_voice_songs` | data | data_46E620 | read26 | two 0x4C-byte song records played on SPU2 voices from the EE (sceSdRemote), group < 0x80 |
| `D_0049BF34` | `g_snd_voice_song` | data | data_46E620 | read26 | points at the current one of g_snd_voice_songs; script_op_416070_24 waits on its status |
| `D_0049BF38` | `g_snd_driver_song` | data | data_46E620 | read26 | song record of groups from 0x80, controlled by RPC to the IOP driver |
| `D_0049BF46` | `g_snd_driver_song_status` | data | data_46E620 | read26 | D_0049BF38 + 0x0E; script_op_416070_23 waits on it |
| `D_0049BD80` | `g_snd_load_count` | data | data_46E620 | read26 | number of used load slots (at most 8, func_002FDAF0) |
| `D_0049BD87` | `g_snd_queue_count` | data | data_46E620 | read26 | queued sound commands (at most 0x3F); proposed-names g_cmd_count (game13) is too wide: the ring holds only sound ... |
| `D_0049BD88` | `g_snd_queue_write` | data | data_46E620 | read26 | ring write pointer (sound_queue_command) |
| `D_0049BD8C` | `g_snd_queue_read` | data | data_46E620 | read26 | ring read pointer (func_002FE630); proposed g_cmd_read (game13) |
| `D_0049BD90` | `g_snd_queue` | data | data_46E620 | read26 | 64 queued sound command words; proposed g_cmd_ring (game13) |
| `D_0049BE90` | `g_snd_queue_current` | data | data_46E620 | read26 | the command being run, copied from the read pointer; also the ring's end |
| `D_0049D700` | `g_snd_rpc_client` | data | data_46E620 | read26 | sceSifCallRpc/sceSifCheckStatRpc client of every driver call |
| `D_0049D6C0` | `g_snd_rpc_buffer` | data | data_46E620 | read26 | send word and 0x40-byte reply buffer of the driver calls |
| `D_0049D6A0` | `g_snd_buffer` | data | data_46E620 | read26 | 0x50000-byte IOP heap block, freed around movies by func_002BACC0 |
| `UnkVolume` | `SndSong` | type | - | read26 | group, song, volume ramp and status of a song (D_0049BE9C, D_0049BF38) |
| `UnkSoundBank` | `SndState` | type | - | read26 | the type of D_0049BB80 in game_2FC0B0 |
| `UnkLoadSlot` | `SndLoad` | type | - | read26 | 0x40-byte queued load slot, eight at D_0049BB80 |
| `func_002FD6E0` | `snd_voice_song_fill` | function | game/game_2FC0B0 | read26 | copies 16-byte ADPCM blocks (flag byte 1) into a 0x8000-byte buffer, right half +0x10000, via 0x20000000; called by ... |
| `func_002B7750` | `line2d_intersect` | function | game/game_2B7750 | read27 | crossing point of two 2D lines given as direction and point (guarded C); 0 when parallel |
| `func_002B7880` | `color_lerp_mmi` | function | game/game_2B7750 | read27 | MMI per-byte from + ((to - from) * t >> 8) over the 8 bytes of two packed colours (asm) |
| `func_002B7870` | `color_lerp` | function | game/game_2B7750 | read27 | whole body func_002B7880(from, to, t); called by func_002B52D0 |
| `func_002B78D0` | `heap_init` | function | game/game_2B7750 | read27 | zeroes 0x2C bytes, slot table given or allocated (count * 8), aligned base, last -1, top = base (m2c draft) |
| `func_002B7CB0` | `heap_compact_slots` | function | game/game_2B7750 | read27 | moves the used slots to the front of the slot table, clears the rest (heap_alloc calls it when the table is full) |
| `func_002B7ED0` | `heap_insert_slot` | function | game/game_2B7750 | read27 | opens a free slot at index by shifting the used run above it up one; 0 when the table is full (m2c draft) |
| `func_002B8150` | `heap_find_slot` | function | game/game_2B7750 | read27 | index of the slot whose data is the address, searching from the middle of 0..last; -1 when none (m2c draft) |
| `func_002B8280` | `heap_get_stats` | function | game/game_2B7750 | read27 | fills used-block count, total free bytes and largest gap (tail included) (m2c draft) |
| `func_002B7FB0` | `heap_move_down` | function | game/game_2B7750 | read27 | copies a block down to the end of the used block below it, 16 bytes at a time; returns the new address |
| `D_0048FD30` | `g_heap_error` | data | data_46E620 | read27 | s16 error code of the block heap: 1 no room, 2 slot table full, 5 past the end (heap_alloc, heap_free, func_002B7FB0) |
| `script_op_415180_0` | `script_op_layer2d_load` | function | game/game_2B7750 | read27 | creates g_layer2d unit op[0] + 0x20 from model (group, id), loading the file over steps (func_002B17D0) unless loaded |
| `script_op_415180_1` | `script_op_layer2d_set_flags` | function | game/game_2B7750 | read27 | layer2d_unit_set_flags with the u16 op[1..2] as the high half and mode op[3] |
| `script_op_415180_2` | `script_op_layer2d_free` | function | game/game_2B7750 | read27 | layer2d_unit_free of unit op[0] + 0x20 unless op[0] is 0xFF |
| `script_op_415180_3` | `script_op_layer2d_load_range` | function | game/game_2B7750 | read27 | as script_op_415180_0 for units op[0]..op[1], one file for all; the handle goes in register 0 (D_0048FDB4) (m2c draft) |
| `script_op_415180_4` | `script_op_layer2d_free_range` | function | game/game_2B7750 | read27 | layer2d_unit_free of each unit from u16 op[0..1] to u16 op[2..3] (+ 0x20) |
| `script_op_415180_5` | `script_op_layer2d_setup` | function | game/game_2B7750 | read27 | layer2d_unit_setup with record, layer (0xFF keeps the unit's), x, y, scale and flags from the operands |
| `script_op_415180_6` | `script_op_layer2d_show` | function | game/game_2B7750 | read27 | layer2d_unit_show(unit, op[1]) |
| `script_op_415180_7` | `script_op_layer2d_rotate` | function | game/game_2B7750 | read27 | func_002B0870 to z / 1000 over time, as script_op_anim2d_rotate |
| `script_op_415180_8` | `script_op_layer2d_move` | function | game/game_2B7750 | read27 | func_002B03F0 to (x, y, 318) over time, -0x8000 taking registers 0/1, as script_op_anim2d_move |
| `script_op_415180_9` | `script_op_layer2d_scale` | function | game/game_2B7750 | read27 | func_002AFF50 to (x / 256, y / 256) over time, 0xFFFF taking registers 0/1, as script_op_anim2d_scale |
| `script_op_415180_10` | `script_op_layer2d_fade_alpha` | function | game/game_2B7750 | read27 | layer2d_unit_set_color on all 4 channels with the alpha op[4] over frames, then flag bits 0x60000000 |
| `script_op_415180_11` | `script_op_layer2d_fade_color` | function | game/game_2B7750 | read27 | layer2d_unit_set_color on channel op[1] with 205/255 of r, g, b and alpha over frames, as script_op_anim2d_fade_color |
| `script_op_415180_12` | `script_op_layer2d_set_record` | function | game/game_2B7750 | read27 | unit->record = op[1], dirty bits 1 and 2 |
| `script_op_415180_13` | `script_op_layer2d_set_key` | function | game/game_2B7750 | read27 | store_s32(&unit->key, (s8)op[1]) |
| `script_op_415180_14` | `script_op_layer2d_set_layer` | function | game/game_2B7750 | read27 | unit->layer = op[1] |
| `script_op_415180_15` | `script_op_layer2d_add_wave` | function | game/game_2B7750 | read27 | layer2d_unit_new_wave, unit_wave_set_shape(x, y), unit_wave_set_phase(-pi, pi, frames) |
| `script_op_415180_16` | `script_op_layer2d_set_text` | function | game/game_2B7750 | read27 | func_003048C0(slot, text at a relative offset) when the unit exists; func_00304940 (its pair) clears a text table entry |
| `script_op_415180_17` | `script_op_layer2d_clear_text` | function | game/game_2B7750 | read27 | func_00304940(slot), which clears the slot's entry of the text table D_004FDBD0 (handbook game1) |
| `script_op_415180_20` | `script_op_layer2d_attach_image2d` | function | game/game_2B7750 | read27 | sets the unit up with record op[1] and parents its pose and 4 channels to entry op[2] of D_005032D0 |
| `script_op_415180_21` | `script_op_layer2d_copy_model` | function | game/game_2B7750 | read27 | unit op[1] takes unit op[0]'s model and record (layer2d_unit_set_model), sprite id -1 |
| `script_op_415180_22` | `script_op_layer2d_load_series` | function | game/game_2B7750 | read27 | units op[0..1]..op[2..3] from consecutive model ids of one file, resumed over frames in registers 0-3 (m2c draft) |
| `script_op_415180_23` | `script_op_layer2d_set_model_id` | function | game/game_2B7750 | read27 | gives the unit's model the id (group, id) when no model has it yet (layer2d_find_slot_by_model_id < 0) (m2c draft) |
| `script_op_415180_24` | `script_op_layer2d_exists_jump` | function | game/game_2B7750 | read27 | jumps to the s16 op[2..3] when unit op[0..1] exists, as script_op_anim2d_exists_jump |
| `script_op_415180_26` | `script_op_layer2d_attach_stage_entry` | function | game/game_2B7750 | read27 | flag bits 4-6 to 4 and type = stage_find_id(op[2]), as layer2d_unit_attach_obj does with 2 for battle objects |
| `script_op_415180_27` | `script_op_layer2d_detach` | function | game/game_2B7750 | read27 | clears flag bits 4-6 and type (the attachment layer2d_unit_attach_obj and script_op_415180_26 set) |
| `D_004935B8` | `g_script_layer2d_load` | data | data_46E620 | read27 | file load handle script_op_415180_0 keeps between its steps (func_002B17D0, func_002B1F30, func_002B1EA0) |
| `script_op_bank` | `script_op_image2d` | function | game/game_2B7750 | read27 | every handler of jtbl_004151F0 works on an entry of D_005032D0, the image2d bank (image2d_bank_create, read15) |
| `script_op_4151F0_0` | `script_op_image2d_load` | function | game/game_2B7750 | read27 | loads an image2d object into bank entry op[0] from a file (file queue or func_002B17D0 over steps) (m2c draft) |
| `script_op_4151F0_1` | `script_op_image2d_free_range` | function | game/game_2B7750 | read27 | func_00340150 (frees an entry, image2d_bank_update) on entries op[0]..op[1] below 24 |
| `script_op_4151F0_2` | `script_op_image2d_set_visible` | function | game/game_2B7750 | read27 | image2d_set_visible(entry op[0], op[1]) |
| `script_op_4151F0_3` | `script_op_image2d_set_key` | function | game/game_2B7750 | read27 | store_s32(&entry->key, (s8)op[1]) |
| `script_op_4151F0_4` | `script_op_image2d_set_level` | function | game/game_2B7750 | read27 | image2d_set_level(entry op[0], u16 op[1..2]) |
| `script_op_4151F0_7` | `script_op_image2d_rotate` | function | game/game_2B7750 | read27 | func_002B0870 to z / 1000 over time, as script_op_415180_7 |
| `script_op_4151F0_8` | `script_op_image2d_move` | function | game/game_2B7750 | read27 | func_002B03F0 to (x, y, 318) over time, as script_op_415180_8 |
| `script_op_4151F0_9` | `script_op_image2d_scale` | function | game/game_2B7750 | read27 | func_002AFF50 to (x / 256, y / 256) over time, as script_op_415180_9 |
| `script_op_4151F0_10` | `script_op_image2d_fade_color` | function | game/game_2B7750 | read27 | image2d_set_color on channel op[1] with 205/255 of r, g, b over frames, as script_op_415180_11 |
| `script_op_4151F0_11` | `script_op_image2d_set_flags` | function | game/game_2B7750 | read27 | image2d_set_flags with the u16 op[1..2] as the high half and mode op[3] |
| `script_op_4151F0_14` | `script_op_image2d_wait_animating` | function | game/game_2B7750 | read27 | waits (returns 0x80) while image2d_is_animating(entry op[0]) is 0, i.e. until an animation runs on it |
| `script_op_4151F0_16` | `script_op_image2d_set_script` | function | game/game_2B7750 | read27 | entry op[0]'s script position (0xA4) to a relative offset, 0x9C and 0xA0 cleared |
| `script_op_4151F0_17` | `script_op_image2d_clear_script` | function | game/game_2B7750 | read27 | entry op[0]'s script position (0xA4) to NULL, 0x9C and 0xA0 cleared |
| `D_004935C0` | `g_script_image2d_load` | data | data_46E620 | read27 | file load handle script_op_4151F0_0 keeps between its steps |
| `func_002BAC90` | `script_op_movie` | function | game/game_2B7750 | read27 | dispatcher of jtbl_00415240, whose 4 entries are all func_002BACC0 |
| `func_002BACC0` | `script_op_movie_play` | function | game/game_2B7750 | read27 | plays cdrom0:\MOVIE\MOV0nn.PSS (movie_buffers_init, movie_play), stopping the game's sounds around it (m2c draft) |
| `D_00505770` | `g_movie_buffers` | data | data_46E620 | read27 | the MovieBuffers func_002BACC0 creates (movie_buffers_init) for one movie and destroys after it |
| `script_op_415250_0` | `script_op_anim2d_load` | function | game/game_2B7750 | read27 | allocates g_anim2d item op[0] (anim2d_mgr_alloc), loads its file over steps (handle at 0xE0) and builds it ... |
| `UnkHeapSlot` | `HeapBlock` | type | - | read27 | a slot of the block heap: data address and size (0 data is free) |
| `UnkBlockHeap` | `BlockHeap` | type | - | read27 | the heap func_002B78D0 sets up: slot table, aligned base, end, last used slot, top |
| `UnkBank` | `Image2DBank` | type | - | read27 | view of D_005032D0, game_337FF0's Image2DBank |
| `sound_queue_command` | `snd_queue_command` | function | game/game_2FC0B0 | read26 | the sound driver's prefix is snd_ (ruling read26) |
| `sound_queue_free` | `snd_queue_free` | function | game/game_2FC0B0 | read26 | the sound driver's prefix is snd_ (ruling read26) |
| `sound_queue_dispatch` | `snd_queue_dispatch` | function | game/game_2FC0B0 | read26 | the sound driver's prefix is snd_ (ruling read26) |
| `D_005032D0` | `g_image2d_bank` | data | data_46E620 | read15 | the bank of 24 image-based 2D objects (read15); every script_op_image2d_* handler works on it (read27) |
| `func_00302410` | `snd_cmd_wait` | function | game/game_300F70 | read28 | counts the delay word D_0049BD84 (loaded from D_0049BE90) down, drops the queued command when it runs out |
| `func_00302530` | `snd_cmd_song_volume` | function | game/game_300F70 | read28 | sends D_0049BE90 (at most 0x7F) as the song volume (0x4080000) and the stereo bit (0x11E0000), drops the command |
| `func_003026B0` | `snd_cmd_song` | function | game/game_300F70 | read28 | switches on byte 1 of the command word: start (func_00302FC0), pause toggle 0x81/0x84, stop 0x85 (handbook 6.1) |
| `func_00302BD0` | `snd_cmd_wait_song_ramp` | function | game/game_300F70 | read28 | drops the queued command only once the song state D_0049BF46 is no longer 0x82/0x83 (ramping up/down) |
| `func_003039A0` | `snd_cmd_wait_voice_set_ramp` | function | game/game_300F70 | read28 | as sound_cmd_wait_song_ramp on the current voice set D_0049BF34's status |
| `func_00300F70` | `snd_cmd_wait_ramp` | function | game/game_300F70 | read28 | picks sound_cmd_wait_voice_set_ramp or sound_cmd_wait_song_ramp by bit 7 of D_0049D6BA |
| `func_00302C70` | `snd_cmd_voice_set_volume` | function | game/game_300F70 | read28 | sets the current voice set's volume (at most 0x7F) on its left and right voices, stereo or mono by g_settings bit 0 |
| `func_00303A40` | `snd_cmd_select_voice_set` | function | game/game_300F70 | read28 | points D_0049BF34 at voice set 0 or 1 of D_0049BB80 (handbook 6.1: two voice sets at D_0049BE9C) |
| `func_00303F10` | `vec3_dot` | function | game/game_300F70 | read28 | returns a.x*b.x + a.y*b.y + a.z*b.z (handbook 3.4) |
| `func_00303F40` | `vec4_sub` | function | game/game_300F70 | read28 | out = a - b component by component, returns out |
| `UnkEntry` | `Layer2DText` | type | - | read28 | 16-byte entry {id of a g_layer2d unit, flags, text}; layer2d_unit_free drops it with func_00304940 |
| `D_004FDBD0` | `g_layer2d_texts` | data | data_46E620 | read28 | the 64 UnkEntry records keyed by g_layer2d unit id (handbook 3.18) |
| `func_003049C0` | `layer2d_text_find` | function | game/game_300F70 | read28 | returns the in-use entry of g_layer2d_texts with that unit id, or NULL |
| `func_00304970` | `layer2d_text_alloc` | function | game/game_300F70 | read28 | returns the first entry without the in-use bit, or NULL |
| `func_00304940` | `layer2d_text_remove` | function | game/game_300F70 | read28 | clears the entry of a unit id; layer2d_unit_free calls it |
| `func_003048C0` | `layer2d_text_attach` | function | game/game_300F70 | read28 | reuses or takes an entry, clears it, stores the unit id and the script text and marks it in use |
| `func_003059B0` | `layer2d_text_set_active` | function | game/game_300F70 | read28 | clears flag bit 1 when active, sets it otherwise; func_00304800 skips entries with bit 1 |
| `func_00304A20` | `layer2d_text_update` | function | game/game_300F70 | read28 | the per-entry update func_00304800 runs while the entry's unit exists (body asm, details open) |
| `func_00304800` | `layer2d_texts_update` | function | game/game_300F70 | read28 | per frame from game_systems_update: updates each active entry, drops it when its text or unit is gone |
| `func_00309B40` | `layer2d_get_model` | function | game/game_300F70 | read28 | returns layer->models[i] (Layer2D 0x1400); func_00306850 and anim2d_texture_bytes pass g_layer2d |
| `func_00309B50` | `layer2d_unit_set_dirty` | function | game/game_300F70 | read28 | sets bits 1 and 2 of a Layer2DUnit's dirty word (0x30); func_00306850 passes g_layer2d units |
| `func_00309AE0` | `rgba_set` | function | game/game_300F70 | read28 | stores r, g, b, a in four bytes |
| `UnkMgr3A88` | `BattleMgr` | type | - | read28 | the 0x3A88-byte manager at g_battle_mgr: 84 objects, 64 side records, message table (handbook 3.4) |
| `UnkMgrObj` | `BattleObj` | type | - | read28 | the manager's 0x1470-byte object: position, flags 0x38, message number 0x3C, layer 0x3F, unit key list 0x13A8 |
| `func_00305AD0` | `battle_mgr_init` | function | game/game_300F70 | read28 | constructor of the manager (three MsgBufs, memset, message table), read2 ruling for _init |
| `func_00305B40` | `battle_mgr_delete` | function | game/game_300F70 | read28 | deleting destructor: removes the 64 objects, the message table and the three MsgBufs, frees when flags > 0 |
| `func_00305A30` | `battle_mgr_create` | function | game/game_300F70 | read28 | deletes g_battle_mgr if any and stores a new constructed one; game_systems_create calls it |
| `func_00305A90` | `battle_mgr_destroy` | function | game/game_300F70 | read28 | deletes g_battle_mgr and clears it; script_op_scene_rebuild calls it |
| `func_00305DA0` | `battle_mgr_update` | function | game/game_300F70 | read28 | per frame from game_systems_update: updates the 64 objects and the message windows unless bit 0 of 0x3880 |
| `func_00305E40` | `battle_mgr_obj_index` | function | game/game_300F70 | read28 | returns the slot index of an object in the manager (the loop the edge and text functions inline) |
| `func_00305EC0` | `battle_obj_init` | function | game/game_300F70 | read28 | constructor of the 0x1470-byte object: MsgBuf 0x194, IntList 0x13A8, memset, message number 0x3C, depth 318, white ... |
| `func_00305FD0` | `battle_obj_delete` | function | game/game_300F70 | read28 | deleting destructor: stops its animation, removes its message window, frees its units, destroys its lists |
| `func_00305BF0` | `battle_obj_create` | function | game/game_300F70 | read28 | recreates object n with message number msgNum, sets its layer, opens message window n and a side record for n <= 48 ... |
| `func_00305D00` | `battle_obj_remove` | function | game/game_300F70 | read28 | hides and deletes object n, removes message window n and side record n (script_op_obj_delete) |
| `func_00306430` | `battle_obj_free_units` | function | game/game_300F70 | read28 | layer2d_unit_free on every key of the object's list at 0x13A8, then deletes the list nodes and clears the head |
| `func_003060A0` | `battle_obj_show` | function | game/game_300F70 | read28 | sets or clears flag bit 0 and shows or hides the object's units and its message window's glyphs |
| `func_003061A0` | `battle_obj_move_to` | function | game/game_300F70 | read28 | animates the object to (x, y, 318) over time; script_op_obj_move_to calls it |
| `func_00306210` | `battle_obj_clear_texts` | function | game/game_300F70 | read28 | creates or clears the manager's two MsgBufs at the object's index (0x3888, 0x3988) |
| `func_00306310` | `battle_obj_set_text` | function | game/game_300F70 | read28 | copies size bytes to the object's text at 0x1A4 and sets flag 4 |
| `func_00306350` | `battle_obj_load_msg` | function | game/game_300F70 | read28 | loads message 0x3C of group 0xF into the object's text (battle_obj_set_text), sets flag 4 |
| `func_003063C0` | `battle_obj_set_msg` | function | game/game_300F70 | read28 | stores the message number, loads it and sets flag 2 |
| `func_00306490` | `battle_obj_update` | function | game/game_300F70 | read28 | per-object update from battle_mgr_update: message reload (flag 8), actor follow (flag 0x10), then func_003066B0 and ... |
| `func_00309B60` | `battle_obj_set_layer` | function | game/game_300F70 | read28 | moves the object's units by the change of its layer byte 0x3F (script_op_obj_set_layer) |
| `func_00309BE0` | `battle_obj_scale_to` | function | game/game_300F70 | read28 | animates the scale at 0x78 to (x, y, 1) over time with the anim-end callback |
| `func_00309C40` | `battle_obj_set_flags` | function | game/game_300F70 | read28 | mode < 0 assigns the flags word 0x38, mode > 0 ors the bits in, 0 clears them |
| `func_00309C80` | `battle_obj_fade_to` | function | game/game_300F70 | read28 | fades the alpha byte 0xBD to value over time, at once when time is 0 |
| `func_00309D50` | `battle_obj_left` | function | game/game_300F70 | read28 | x less half its message window's width when flag 0x10000 (centred) is set |
| `func_00309DE0` | `battle_obj_top` | function | game/game_300F70 | read28 | y less half its message window's height when flag 0x20000 (centred) is set |
| `func_00309E70` | `battle_obj_right` | function | game/game_300F70 | read28 | window width plus battle_obj_left |
| `func_00309F50` | `battle_obj_bottom` | function | game/game_300F70 | read28 | window height plus battle_obj_top |
| `func_0030A030` | `battle_obj_on_anim_end` | function | game/game_300F70 | read28 | animation-end callback: sets flag 4 and the changed bits 1 and 2 |
| `func_002B4C50` | `anim_init` | function | game/game_2B2C00 | read29 | clears the bit map (memset D_0048F840) and sets up D_0048F810 with heap_init over D_00487810; called by func_002B6B30 |
| `func_002B4CC0` | `anim_bit_alloc` | function | game/game_2B2C00 | read29 | takes the next free bit of the 0x200-bit map from its cursor, -1 when full |
| `func_002B4E30` | `anim_start` | function | game/game_2B2C00 | read29 | core of anim_value_start: allocates a tracked node (anim_bit_alloc, heap_alloc) for a value, target, type, steps, mode ... |
| `func_002B52D0` | `anim_node_update` | function | game/game_2B2C00 | read29 | steps one node: adds the frame time to the elapsed time (0x18) against the duration (0x14), interpolates by type ... |
| `func_002B5E80` | `anim_find_value` | function | game/game_2B2C00 | read29 | the tracked node whose value address equals the argument, or NULL |
| `func_002B5F50` | `anim_stop_value` | function | game/game_2B2C00 | read29 | frees the node of one value address (bit and heap block); 1 if found |
| `func_002B6000` | `anim_stop_in_range` | function | game/game_2B2C00 | read29 | frees every node whose value address lies in [start, end) with interrupts off; returns the count |
| `func_002B6100` | `anim_update_in_range` | function | game/game_2B2C00 | read29 | anim_node_update on every node whose value lies in [start, end); the main loop func_002B6C80 calls it |
| `func_002B62B0` | `anim_node_overlaps` | function | game/game_2B2C00 | read29 | whether another node animates an address inside this node's value |
| `func_002B6340` | `anim_node_set_callback` | function | game/game_2B2C00 | read29 | sets the node's callback (0x1C) and its argument (0x20) when the node is not NULL |
| `func_002B6360` | `anim_set_callback` | function | game/game_2B2C00 | read29 | anim_node_set_callback on every node of a value address |
| `func_002B63C0` | `anim_node_wrap_angle` | function | game/game_2B2C00 | read29 | reads from (0x30) and to (0x34) with value_read type 8 and moves to within pi of from |
| `func_002B6480` | `anim_node_wrap_angles` | function | game/game_2B2C00 | read29 | the same for three angles at 0x30/0x40 |
| `func_002B6520` | `anim_set_elapsed_in_range` | function | game/game_2B2C00 | read29 | sets the elapsed time (0x18, anim_node_update) of every node in [start, end) |
| `D_0048F810` | `g_anim_heap` | data | data_46E620 | read29 | block heap of the tracked nodes (anim_init; every anim_* walks its slots) |
| `D_00487810` | `g_anim_heap_buffer` | data | data_46E620 | read29 | 0x8000 bytes given to heap_init by anim_init (slot table, then nodes from 0x1000) |
| `UnkTrackNode` | `AnimNode` | type | - | read29 | the tracked node of one animated value (anim_start, anim_node_update) |
| `UnkBitMap` | `AnimBitMap` | type | - | read29 | the 0x200-bit node map and its cursor at D_0048F840 (anim_bit_alloc) |
| `func_002B2C00` | `camera_node_set_fov` | function | game/game_2B2C00 | read29 | animates 0x150, the fov argument of the perspective func_001DAB70 in func_002B3060; script_op_camera_set_fov calls it |
| `func_002B2C70` | `camera_node_set_near` | function | game/game_2B2C00 | read29 | sets 0x154, the nearZ argument of func_001DAB70, and marks the projection dirty (flag 8) |
| `func_002B2C90` | `camera_node_set_far` | function | game/game_2B2C00 | read29 | sets 0x158, the farZ argument of func_001DAB70, and marks the projection dirty |
| `func_002B3060` | `camera_node_get_projection` | function | game/game_2B2C00 | read29 | rebuilds the projection (0x88) with func_001DAB70 when flag 8 is set and returns it |
| `func_002B2CB0` | `camera_node_move_offset` | function | game/game_2B2C00 | read29 | sets or animates the 2D screen offset pair at 0x160 (script_op_4153F0_6) |
| `func_002B2D90` | `camera_node_set_offset_x` | function | game/game_2B2C00 | read29 | animates 0x160, the x that func_002B2DF0 turns into the GS screen offset |
| `func_002B2DC0` | `camera_node_set_offset_y` | function | game/game_2B2C00 | read29 | animates 0x164, the y of the same offset |
| `func_002B2DF0` | `camera_node_apply_screen_offset` | function | game/game_2B2C00 | read29 | sets the GS screen offset from 0x160/0x164 (or the shake, flag 0x200) |
| `func_002B2F40` | `camera_reset_screen_offset` | function | game/game_2B2C00 | read29 | sets the GS screen offset back to the centre (0x6C00, 0x7200) |
| `func_002B3000` | `camera_node_set_points_offset_x` | function | game/game_2B2C00 | read29 | animates 0x168, the screen x offset func_002B3F50 uses while drawing the points |
| `func_002B3030` | `camera_node_set_points_offset_y` | function | game/game_2B2C00 | read29 | animates 0x16C, the y of the same offset |
| `func_002B30C0` | `camera_node_copy_slot` | function | game/game_2B2C00 | read29 | camera_node_copy from node index of g_camera_nodes |
| `func_002B31D0` | `camera_node_set_points` | function | game/game_2B2C00 | read29 | callee of script_op_camera_set_points: gives the node its 2D points (count, time, mode); NULL and 0 free them |
| `func_002B3540` | `camera_node_move_point_x` | function | game/game_2B2C00 | read29 | sets or animates the x of point index (points 0x17C, count 0x180), flag 0x20 |
| `func_002B3650` | `camera_node_move_point_y` | function | game/game_2B2C00 | read29 | the same for the y |
| `func_002B3760` | `camera_node_free_points` | function | game/game_2B2C00 | read29 | stops and frees the points, drops 0x174/0x178, clears flags 4 and 0x20 |
| `func_002B3840` | `camera_node_write_points` | function | game/game_2B2C00 | read29 | writes the closed point loop into the vertex array at 0x174 (vtx_write_points_2d) |
| `func_002B38F0` | `camera_node_update` | function | game/game_2B2C00 | read29 | per-frame node work (handbook 13, gamemid3); camera_nodes_update calls it for each node |
| `func_002B3AD0` | `camera_node_aim` | function | game/game_2B2C00 | read29 | view matrix from the position along the rotated forward axis (func_001DAFD0); mode 3 |
| `func_002B3E70` | `camera_node_set_color` | function | game/game_2B2C00 | read29 | sets or fades the colour at 0x184 (script_op_4153F0_4), flag 0x20 |
| `func_002B3F50` | `camera_node_draw_points` | function | game/game_2B2C00 | read29 | flag 4: draws the node's point strip from its vertex array with the 0x168 offset |
| `func_002B4710` | `camera_node_get_shake` | function | game/game_2B2C00 | read29 | the screen-shake offset swinging between 0x190 and 0x19C (handbook 3.6, game53) |
| `func_002B4890` | `camera_node_apply_shake` | function | game/game_2B2C00 | read29 | moves the node matrix by camera_node_get_shake (flag 0x100) |
| `func_002B49A0` | `camera_nodes_delete` | function | game/game_2B2C00 | read29 | destroys the six nodes and frees the slots when flag > 0 (ruling read2) |
| `func_002B4A40` | `camera_nodes_update` | function | game/game_2B2C00 | read29 | camera_node_update on each node unless hidden; game_systems_update calls it |
| `func_002B4AE0` | `camera_nodes_create` | function | game/game_2B2C00 | read29 | replaces slot index with a new 0x2D0-byte node and returns it |
| `func_002B4B90` | `camera_nodes_select` | function | game/game_2B2C00 | read29 | makes node n (created if missing) g_camera and the current number; returns it |
| `func_002B6590` | `app_register_classes` | function | game/game_2B2C00 | read29 | main calls it first: registerClass of 177 Alchemy classes |
| `func_002B6B30` | `game_init` | function | game/game_2B2C00 | read29 | main calls it once: clock, game_systems_create, anim_init, script, sound, actors, board |
| `func_002B6C80` | `game_frame` | function | game/game_2B2C00 | read29 | main calls it every frame before func_002A9E20: pads, scripts, anim_update_in_range, sound, actors, play time |
| `func_002B7580` | `rand_init` | function | game/game_2B2C00 | read29 | fills the 97-entry table rand_n draws from |
| `D_0048FC60` | `g_rand_table` | data | data_46E620 | read29 | 97 15-bit values from rand_init, drawn by rand_n |
| `D_0048FD28` | `g_rand_index` | data | data_46E620 | read29 | index of rand_n into g_rand_table (96 after rand_init) |
| `func_002B76D0` | `prev_power_of_two` | function | game/game_2B2C00 | read29 | largest power of two not above n; the mirror of next_power_of_two |
| `script_op_4155F0_77` | `script_op_actor_move_local` | function | game/game_2D2310 | read30 | func_002B0600 moves actor op[1] by the s16 offset op[2..7] turned into its own frame (func_002AFEB0 matrix ... |
| `script_op_4155F0_79` | `script_op_actor_turn` | function | game/game_2D2310 | read30 | func_0032D640 turns actor op[0] to op[1..2] / 1000 rad, relative to its entry's y angle unless op[3..4] is set ... |
| `script_op_4155F0_81` | `script_op_actor_view_angle` | function | game/game_2D2310 | read30 | mode 2 stores 1000 * func_0032B480(actor, node op[2]) (the actor's heading seen from a camera node) wrapped to [0, 2pi) ... |
| `script_op_4155F0_82` | `script_op_actors_spawn_from_file` | function | game/game_2D2310 | read30 | loads file (kind, id) through func_002B17D0 and spawns actor base + n for each record n (stage_entry_create_data ... |
| `script_op_415750_4` | `script_op_actor_turn_by_pad` | function | game/game_2D2310 | read30 | turns the current actor to the next quarter turn left or right when buttons 0x480 or 0x820 are just pressed in ... |
| `script_op_415750_5` | `script_op_actor_copy_transform` | function | game/game_2D2310 | read30 | copies one of cur/prev/saved (op[1] high nibble) into another (low nibble) on each actor op[0] names |
| `script_op_415750_14` | `script_op_actor_save_transform` | function | game/game_2D2310 | read30 | copies g_selected_actor's cur transform to saved, clears unk1F8 |
| `script_op_415750_16` | `script_op_actor_list_sort` | function | game/game_2D2310 | read30 | lists present actors (filters by op[0] bits) in a 32-byte script-vars buffer and qsorts it with comparator ... |
| `func_002D51F0` | `actor_list_cmp_slot` | function | game/game_2D2310 | read30 | qsort comparator of D_004157A8: slot bytes ascending |
| `func_002D5220` | `actor_list_cmp_camera_distance` | function | game/game_2D2310 | read30 | qsort comparator of D_004157A8: 0xFF last, then actors by squared x/z distance to the current camera node |
| `script_op_415750_17` | `script_op_actor_list_next` | function | game/game_2D2310 | read30 | selects the next slot of script_op_actor_list_sort's buffer into g_selected_actor; jumps when the list ends |
| `script_op_415750_18` | `script_op_actor_list_end` | function | game/game_2D2310 | read30 | switches back from the list's script-vars buffer and resets it (script_vars_reset(3)) |
| `script_op_415750_19` | `script_op_actor_select` | function | game/game_2D2310 | read30 | g_selected_actor = actor_resolve_code(op[0]) |
| `script_op_415750_20` | `script_op_actor_select_find` | function | game/game_2D2310 | read30 | g_selected_actor = first actor of code op[0] (after the selected one when op[1] is set); jump entry 0 when found, 1 ... |
| `script_op_415750_21` | `script_op_slot_list_nearest` | function | game/game_2D2310 | read30 | walks D_004933B0 (reset, next into g_selected_actor) and sorts it by board Manhattan distance from an actor (handbook) |
| `script_op_4157B0_0` | `script_op_actor_clone` | function | game/game_2D2310 | read30 | creates an entry from actor op[5]'s model and spawns an actor on it with its card, attack index and pose ... |
| `script_op_4157B0_1` | `script_op_actor_select_next_other` | function | game/game_2D2310 | read30 | g_selected_actor = next shown actor that is not the current actor / attacker / target (by flags 0x49A, 0x481, 0x4A3) ... |
| `script_op_4157B0_2` | `script_op_cam_anim_from_actor` | function | game/game_2D2310 | read30 | cam_anim_set_clip of slot op[3] from a clip of actor op[0]'s entry list (random entry when op[4] < 0); op[4] 0 clears ... |
| `script_op_4157B0_3` | `script_op_actor_effect` | function | game/game_2D2310 | read30 | actor_effect_add or actor_effect_remove on actor op[0] by op[4] |
| `script_op_4157B0_4` | `script_op_actor_entry_set_id` | function | game/game_2D2310 | read30 | gives id op[3] to a copy of an entry of actor op[0]'s list (or the entry itself under flag 0x4AC); off clears that id ... |
| `script_op_4157B0_7` | `script_op_actor_read_clip` | function | game/game_2D2310 | read30 | registers 0-2 = op[0], actor op[1]'s clip owner (actor_clip_owner), its side |
| `script_op_4157B0_8` | `script_op_actor_shake` | function | game/game_2D2310 | read30 | rolls actor op[0] through the six angles of D_004158A0 one per step (func_002B0870), vibrating the pad at step 0 |
| `script_op_4157B0_9` | `script_op_actor_second_entry_show` | function | game/game_2D2310 | read30 | sets or clears actor flag 0x400 and shows or hides the entry at actor +0x204 (func_00338EA0), placed on the actor |
| `script_op_4157B0_12` | `script_op_card_list_sort` | function | game/game_2D2310 | read30 | lists the side's present cards in D_004933B0 and sorts slots 1.. by key D_004934ED through a stack actor (sort_add ... |
| `script_op_4157B0_13` | `script_op_card_list_pick` | function | game/game_2D2310 | read30 | sets the card of list entry D_004934D0.index on its actor (0x115 for the leaders) and makes it the current actor ... |
| `script_op_4157B0_15` | `script_op_actor_card_reload` | function | game/game_2D2310 | read30 | resets actor op[1]'s card record bits, level and exp and re-applies the card (actor_set_card) in one of four modes op[0] |
| `script_op_4157B0_16` | `script_op_card_list_show` | function | game/game_2D2310 | read30 | actor_show of the slot at D_004933B0[D_004934D0.index] |
| `script_op_4157B0_17` | `script_op_jump_no_unplaced_cards` | function | game/game_2D2310 | read30 | jumps by op[0..1] when no present card of the side lacks a present actor |
| `script_op_4157B0_18` | `script_op_actor_read_card` | function | game/game_2D2310 | read30 | registers 0-3 = 1, the slot's card id (+0x200 for side 1), owner \| 0x80, slot |
| `script_op_4157B0_19` | `script_op_item_list_sort` | function | game/game_2D2310 | read30 | as script_op_card_list_sort for the 50 g_battle_state.items |
| `script_op_4157B0_20` | `script_op_item_list_toggle` | function | game/game_2D2310 | read30 | selects or unselects the listed item (flag1) against the player's count and cost limits, with a jump per outcome |
| `script_op_4157B0_22` | `script_op_list_sort_key_step` | function | game/game_2D2310 | read30 | steps the list sort key D_004934ED up, down (wrapping 0-4) or resets it |
| `script_op_4157B0_23` | `script_op_actor_add_card_model` | function | game/game_2D2310 | read30 | card model entry (clip 0x160-0x166 by kind) chained after the actor's entry (handbook gamefresh23) |
| `script_op_4157B0_24` | `script_op_jump_no_items_selected` | function | game/game_2D2310 | read30 | jumps by op[0..1] when none of the 50 items has flag1 |
| `script_op_4157B0_25` | `script_op_attack_pose_save` | function | game/game_2D2310 | read30 | op 0 saves attacker's and target's position, angles and scale in D_004937D0/D_00493830/D_00493800; otherwise restores ... |
| `D_004157A8` | `g_actor_list_compare` | data | data_3FE1E4 | read30 | the two qsort comparators of script_op_actor_list_sort (func_002D51F0, func_002D5220) |
| `D_004158A0` | `g_actor_shake_angles` | data | data_3FE1E4 | read30 | six angles in degrees (-4, 3, -2, ...) script_op_actor_shake steps through |
| `D_00493678` | `g_spawn_file` | data | data_46E620 | read30 | file data script_op_actors_spawn_from_file reads its records from (func_002B1EA0) |
| `D_00493680` | `g_spawn_index` | data | data_46E620 | read30 | record index of script_op_actors_spawn_from_file |
| `D_00493688` | `g_spawn_entry` | data | data_46E620 | read30 | stage entry index of the record script_op_actors_spawn_from_file is building |
| `D_004937C0` | `g_card_model_clip` | data | data_46E620 | read30 | clip id script_op_actor_add_card_model picks |
| `D_004937C8` | `g_card_model_entry` | data | data_46E620 | read30 | stage entry index script_op_actor_add_card_model creates |
| `D_004937D0` | `g_attack_saved_pos` | data | data_46E620 | read30 | attacker and target positions saved by script_op_attack_pose_save |
| `D_00493800` | `g_attack_saved_scale` | data | data_46E620 | read30 | attacker and target scales saved by script_op_attack_pose_save |
| `D_00493830` | `g_attack_saved_angles` | data | data_46E620 | read30 | attacker and target angles saved by script_op_attack_pose_save |
| `UnkAngles` | `ShakeAngles` | type | - | read30 | the six shake angles of g_actor_shake_angles |
| `UnkPair` | `ActorListCompare` | type | - | read30 | the two comparators of g_actor_list_compare |
| `func_002E2FB0` | `script_op_attack` | function | game/game_2E2C60 | read31 | main-table dispatcher of the attack sub-table jtbl_00415E10 (args[0]), like script_op_ai for jtbl_00415E80 |
| `script_op_4410D0_117` | `script_op_battle_sound_from_attacker` | function | game/game_2E2C60 | read31 | sets g_battle_sound (bank 0xFE of script_op_sound_play) to bank 0x83, sound 0x100 + attacker's card id; variant 0 |
| `script_op_4410D0_119` | `script_op_battle_sound_from_attacker_alt` | function | game/game_2E2C60 | read31 | as script_op_4410D0_117 with the second byte (alt) 1 |
| `script_op_4410D0_118` | `script_op_goto_if_actor_card` | function | game/game_2E2C60 | read31 | sets the position to op[3..4] when actor code op[0]'s info->id is op[1..2] |
| `script_op_4410D0_127` | `script_op_count_live_actors` | function | game/game_2E2C60 | read31 | counts actors with flags bit 0 in slots 0-15 and 16-31 into players[0/1] byte 0x0F |
| `script_op_415E10_7` | `script_op_attack_call_by_actor` | function | game/game_2E2C60 | read31 | pushes the address after a 0xFFFF-ended offset table and jumps by the attacker's or target's slot entry (handbook ... |
| `script_op_415E10_11` | `script_op_attack_timer_wait` | function | game/game_2E2C60 | read31 | op[0] set: returns 0x80 until g_attack.timer reaches op[1..2]; clear: resets the timer |
| `script_op_415E10_12` | `script_op_jump_if_attack_flag0` | function | game/game_2E2C60 | read31 | relative jump by op[0..1] when g_attack_flags bit 0 is set |
| `script_op_415E10_19` | `script_op_attack_remove_actor` | function | game/game_2E2C60 | read31 | actor_remove of op[0] (0xFF the target), at once for owner 3, else at step 0 with sound 0x201 |
| `script_op_415E10_21` | `script_op_attack_each` | function | game/game_2E2C60 | read31 | walks g_attack.order: target each listed actor in turn, compute and roll the attack, save or restore the side states |
| `script_op_415E10_22` | `script_op_attack_switch_attr` | function | game/game_2E2C60 | read31 | jumps through the offset table after the opcode by func_0032C5C0(current actor's attack id, 0x11) |
| `script_op_415E10_23` | `script_op_jump_unless_attack_hit` | function | game/game_2E2C60 | read31 | relative jump by op[0..1] when attackerState word 0x0A is 0 or its hit bit is clear |
| `script_op_415E80_1` | `script_op_ai_set_kind` | function | game/game_2E2C60 | read31 | writes AISettings.kind (or byte1 for kinds 0x15+) of actor op[0]; kind 3 takes the actor's cell as anchor |
| `script_op_415E80_2` | `script_op_ai_set_kind_anchor` | function | game/game_2E2C60 | read31 | writes AISettings.kind, x and z of actor op[0] from op[1..3] |
| `script_op_415E80_3` | `script_op_ai_set_kind_arg` | function | game/game_2E2C60 | read31 | writes AISettings.kind and arg of actor op[0] from op[1..2] |
| `script_op_415E80_5` | `script_op_jump_if_ai_kind` | function | game/game_2E2C60 | read31 | relative jump by op[0..1] when actor op[2]'s AISettings.kind is op[3] |
| `script_op_415E80_10` | `script_op_ai_set_level` | function | game/game_2E2C60 | read31 | writes AISettings.level (6 after script_op_ai_reset) of actor op[0] |
| `script_op_415E80_12` | `script_op_ai_find_on_board` | function | game/game_2E2C60 | read31 | goto when func_003BEF40(g_battle_ai, op[0..2]) succeeds over the whole board |
| `script_op_415E80_13` | `script_op_ai_find_in_cell` | function | game/game_2E2C60 | read31 | as script_op_415E80_12 on the one cell op[5..6], clamped to the board |
| `script_op_415E80_14` | `script_op_ai_find_in_rect` | function | game/game_2E2C60 | read31 | as script_op_415E80_12 on the rectangle op[5..8], clamped to the board |
| `script_op_415E80_15` | `script_op_ai_find_near_actor` | function | game/game_2E2C60 | read31 | as script_op_415E80_12 within op[6] cells of actor op[5] |
| `script_op_415E80_16` | `script_op_ai_lists_clear` | function | game/game_2E2C60 | read31 | empties actor op[0]'s two order lists (0xFF) and clears their counts and end values |
| `script_op_415E80_18` | `script_op_ai_list_set_end` | function | game/game_2E2C60 | read31 | writes orderA/valueA (or orderB/valueB with bit 7 of op[1]) when that list is not empty |
| `func_002E7CA0` | `script_op_goto_if_flag_and_pad_held` | function | game/game_2E2C60 | read31 | g_script_ops entry: goto args[0..1] when flag args[2..3] is set and every button of mask args[4..5] is in g_pad_held |
| `func_002E7C10` | `script_op_goto_if_flag_and_pad_bit0` | function | game/game_2E2C60 | read31 | g_script_ops entry: goto args[0..1] when g_pad_held bit 0 is set and flag args[2..3] is set |
| `D_0049BF58` | `g_battle_sound` | data | data_46E620 | read31 | bank and sound of script_op_sound_play's bank 0xFE, set by script_op_4410D0_117/119 |
| `D_00509842` | `g_ai_order_count` | data | data_46E620 | read31 | count of 8-byte orders at D_005097C0; script_op_ai_add_order appends, script_op_ai_reset clears |
| `UnkBattleSound` | `BattleSound` | type | - | read31 | the type of g_battle_sound (bank, alt, sound) |
| `script_op_415E10_8` | `script_op_attack_face_actors` | function | game/game_2E2C60 | read31 | only calls func_00326A50, which turns g_attack.attacker and .target towards each other (func_002B0870) |
| `script_op_415E80_8` | `script_op_ai_pick_actor` | function | game/game_2E2C60 | read31 | steps the AI stages, sets g_current_actor from the first of four choosers that answers, goto op[0..1] when none |
| `script_op_415E80_9` | `script_op_ai_tuning_menu` | function | game/game_2E2C60 | read31 | pad rows: pick a live actor, move four percentages 0-200 (D_00509844-D_0050984A) that scale its AI scores |
| `script_op_415E80_0` | `script_op_ai_turn` | function | game/game_2E2C60 | read31 | steps the AI stages, picks side 1 actor and action, sets g_current_actor/g_attack, jumps by the action kind (bits 12-15) |
| `func_0034A070` | `script_op_attacker_name` | function | game/game_34A070 | read32 | g_battle_screen_ops entry: box sized to g_attack.attacker's monster name (msg group 2, card id or the 0x115 tier name) ... |
| `func_0034A210` | `script_op_target_name` | function | game/game_34A070 | read32 | same as func_0034A070 for g_attack.target |
| `func_0034B050` | `script_op_player_name_line` | function | game/game_34A070 | read32 | g_battle_player's name window: width of the name (D_00490680/D_004906D4 or message), side colour bytes, two counters ... |
| `func_0034C2E0` | `script_op_name_entry_text` | function | game/game_34A070 | read32 | text width of player 0's name D_00490680 and the caret (0x2D) while it is under 0x108 pixels and menu value 5 is 0 |
| `func_0034C400` | `script_op_name_entry_cursor` | function | game/game_34A070 | read32 | cursor on the 17-column letter grid D_00416BC0 at menu values 1 (column) and 2 (row); a blank (0x20) cell takes a ... |
| `func_0034D630` | `script_op_player_first_actor_level` | function | game/game_34A070 | read32 | level and exp line of g_board_actors[g_battle_player * 16] (word 0x156 1 set to 2) |
| `func_0034D8A0` | `script_op_player_field_actor_list` | function | game/game_34A070 | read32 | rows for slots 1-10 of g_battle_player's side that are on the board (flags bit 0), padded to ten |
| `func_0034DB50` | `script_op_selected_actor_exp` | function | game/game_34A070 | read32 | exp (info->exp + 0x15C) of g_board_actors[g_selected_actor] with an x offset by its digit count, and 100 |
| `func_0034DCB0` | `script_op_selected_actor_card` | function | game/game_34A070 | read32 | command 3, card id and level of g_board_actors[g_selected_actor] |
| `func_0034DD40` | `script_op_selected_next_level_change` | function | game/game_34A070 | read32 | copies the selected actor one level up and reports the card record when actor_level_reached flips (gamefresh19) |
| `func_0034DFD0` | `script_op_level_up_stats` | function | game/game_34A070 | read32 | the selected actor's stats at its level and the next side by side with up/down/same arrows (gamebig2) |
| `func_003500B0` | `script_op_selected_actor_status` | function | game/game_34A070 | read32 | the status line (level, exp, four values, element glyphs) of g_selected_actor after refreshing its stats (gamemid1) |
| `func_00350380` | `script_op_status_preview_cell` | function | game/game_34A070 | read32 | the status line for a level-1 copy of the selected actor as the card actor_cell_rule_result picks at its position ... |
| `func_003506F0` | `script_op_status_preview_card` | function | game/game_34A070 | read32 | the status line for a level-1 copy of the selected actor as card D_005051A8 (gamemid1) |
| `func_00352C20` | `script_op_status_preview_list_card` | function | game/game_34A070 | read32 | the status line for a level-1 stack actor of the selected list card D_004934B0[D_004933B0[...]] (gamemid1) |
| `func_00351630` | `script_op_menu_cursor_frames` | function | game/game_34A070 | read32 | cursor frames of the menu D_005051C0 by page D_005051C4, side D_005051CC and column D_005051CD (gamebig2) |
| `func_00353DC0` | `script_op_side_player_name` | function | game/game_353BD0 | read32 | the name of player vars.side (g_battle_state + 0x8A0 + 0x54n) as text when switch 0x445 is 2, else the halfword 1 |
| `func_00357000` | `script_op_side_colour_name` | function | game/game_353BD0 | read32 | the side's two colour glyphs (g_element_glyph, D_00424260), then the name as func_00353DC0 |
| `func_00354A60` | `script_op_ring_text` | function | game/game_353BD0 | read32 | ring of five or six letter-table entries around the first side's base, flag 0x4DC (gamebig3) |
| `func_00355E80` | `script_op_ring_text_ids` | function | game/game_353BD0 | read32 | func_00354A60's ring with a text id after each letter (0x328-0x331) (gamebig3) |
| `func_00355070` | `script_op_battle_item_status` | function | game/game_353BD0 | read32 | stack actor of battle item menu.values[1] * 10 + values[2] and its status (gamebig3) |
| `func_0034B490` | `script_op_card_list_window` | function | game/game_34A070 | read32 | five visible rows of the card list D_004933B0 (cursor D_004934D2, top D_004934D4, count D_004934D6), "n / count" ... |
| `func_0034A710` | `script_op_item_list_window` | function | game/game_34A070 | read32 | func_0034B490's list window over part slots (stack actor per row via func_0038D180, slot bit at g_battle_state + 0x2D8 ... |
| `func_00355D00` | `script_op_settings_marks` | function | game/game_353BD0 | read32 | marker 0x16 left or right for g_settings bits 0-2 (stereo, voice switch, bit 2) |
| `func_0034BAF0` | `script_op_item_list_window_at_cursor` | function | game/game_34A070 | read32 | func_0034A710's window with each row's stack actor placed at the board cursor cell D_004FE920/D_004FE922 (func_0038FC80) |
| `func_00359E30` | `script_op_element_relation` | function | game/game_353BD0 | read32 | two bytes from D_00416CB0 relating the current actor's element to actor D_00505220's (0 0, 0 1 or 1 0) |
| `func_00359F40` | `script_op_element_relation_reverse` | function | game/game_353BD0 | read32 | func_00359E30 with the two actors swapped |
| `func_0035A050` | `script_op_attack_preview` | function | game/game_353BD0 | read32 | battle_attack_calc and battle_attack_roll of the current actor on D_00505220: element glyphs, damage, target HP and ... |
| `func_00353810` | `script_op_status_preview_part` | function | game/game_34A070 | read32 | the status line for a stack actor of the listed part D_004934B8[menu.index] (card part / 5, level and exp from ... |
| `func_00352410` | `script_op_player_name` | function | game/game_34A070 | read32 | player 0's name D_00490680 as text when switch 0x445 is 2, else the halfword 1 |
| `func_00353000` | `script_op_money_after_pay` | function | game/game_34A070 | read32 | five digits of players[0].money - menu.amount |
| `func_00353B10` | `script_op_money_after_receive` | function | game/game_34A070 | read32 | five digits of players[0].money + menu.amount |
| `func_00351B60` | `script_op_menu_cursor_pos` | function | game/game_34A070 | read32 | x, y of side D_005051CC's entry of menu D_005051C0 on a four-wide grid (0x78 spacing) |
| `func_00351BF0` | `script_op_menu_column_pos` | function | game/game_34A070 | read32 | x of column D_005051CD (0xF4 + 0x98n), y 0x8C |
| `func_00378280` | `battle_side_clear` | function | game/game_378090 | read33 | memsets the side's 0x78-byte record, clears the object's 0x1464; proposed BattleSide_clear |
| `func_003782D0` | `battle_side_set_color` | function | game/game_378090 | read33 | script_op_416240_1 passes op[5..8] as UnkColor, stored at side+0x1C with two u16 at 0x14/0x16 |
| `func_00378300` | `battle_side_set_sound` | function | game/game_378090 | read33 | stores a sound id in side->unk6C[i]; script_op_side_setup sets 0xFFFF (none) |
| `func_00378330` | `battle_side_play_sound` | function | game/game_378090 | read33 | snd_channel_play_scaled(side->unk6C[i]) unless 0xFFFF; script_op_416240_2 plays 0 on confirm |
| `func_00378390` | `battle_side_move_cursor` | function | game/game_378090 | read33 | reads g_pad and moves the side's cursor; default mover of script_op_416240_2 |
| `func_00379360` | `fogset_set_color` | function | game/game_378090 | read33 | sets FogSet colour 0x0C and the igFogAttr colour, or anim_value_start over arg2 frames |
| `func_00379400` | `fogset_set_range` | function | game/game_378090 | read33 | sets FogSet near/far and igFogAttr setRange, or animates both with fogset_range_done as callback |
| `func_003794E0` | `fogset_range_done` | function | game/game_378090 | read33 | animation callback of fogset_set_range: sets FogSet flags bit 0 (copy pending) |
| `func_003794F0` | `fogset_apply` | function | game/game_378090 | read33 | copies near/far and colour into the igFogAttr when the state is enabled, clears bit 0; proposed Fade_apply (type is ... |
| `func_00379550` | `fogset_attach_node` | function | game/game_378090 | read33 | func_00214250 (add child) of node under g_fog_set's attr set; returns the set as the root (func_002A9CD0) |
| `func_00379590` | `fogset_detach_node` | function | game/game_378090 | read33 | takes the set's first child back out (func_00214590) after the traversal in func_002A9CD0 |
| `func_0037B090` | `script_op_battle_screen` | function | game/game_378090 | read33 | clears or creates text buffer pair args[1] and calls g_battle_screen_ops[args[0]] with them |
| `func_0037B1A0` | `script_op_menu` | function | game/game_378090 | read33 | dispatcher of jtbl_00417480: choice and settings menus (timed choice, ring choice, settings toggles) |
| `script_op_4171B0_4` | `script_op_side_sync_menu` | function | game/game_378090 | read33 | copies a side's cursor, count and scroll to or from g_actor_set.menu by mode op[1] |
| `script_op_4171B0_11` | `script_op_side_cursor_to_value` | function | game/game_378090 | read33 | menu.values[op1] = sides[op0]->unk0A |
| `script_op_4171B0_12` | `script_op_side_cursor_from_value` | function | game/game_378090 | read33 | sides[op0] cursor and base = menu.values[op1] |
| `script_op_4171B0_13` | `script_op_actor_menu_skip_flagged` | function | game/game_378090 | read33 | advances menu.index past actors of D_004933B0 with flags bit 0, then clamps the 5-row scroll |
| `script_op_4171B0_16` | `script_op_attack_set_result_flags` | function | game/game_378090 | read33 | flags 0x4CD-0x4D0 from attacker damage >= half target max HP or knock-out, card 0x115 apart |
| `script_op_417480_0` | `script_op_ring_set_cursor` | function | game/game_378090 | read33 | side 0 cursor from operand (and reg 7), msg 0x31F and script_op_ring_text redraw |
| `script_op_417480_1` | `script_op_choice_timed` | function | game/game_378090 | read33 | handbook 3.1: two-way choice with a 900-frame countdown, confirm stores option bits, then table jump |
| `script_op_417480_2` | `script_op_ring_choice` | function | game/game_378090 | read33 | side 0 cursor over 5 or 6 ring entries (flag 0x4DC), 900-frame timeout, ring text redraws, table jump |
| `script_op_417480_4` | `script_op_settings_menu` | function | game/game_378090 | read33 | three-row cursor on side184 toggles g_settings bits 0-2 (bit 0 also snd_queue_command), script_op_settings_marks redraw |
| `script_op_4174A0_0` | `script_op_stage_page_to_side` | function | game/game_378090 | read33 | side cursor = g_battle_state.vars.stage, count and rows 5 |
| `script_op_4174A0_1` | `script_op_stage_page_from_side` | function | game/game_378090 | read33 | vars.stage = side cursor; vars.unk149 = stage * 5 - 5 (first entry of the page) |
| `script_op_4174A0_2` | `script_op_stage_page_set` | function | game/game_378090 | read33 | vars.stage = operand |
| `script_op_4174A0_3` | `script_op_stage_page_select` | function | game/game_378090 | read33 | pad cycles the side cursor through six pages whose flag 0x35A + page is set, table jumps |
| `script_op_4174A0_4` | `script_op_stage_entry_to_side` | function | game/game_378090 | read33 | handbook 3.1: side cursor = vars.unk149 % 5 when its flag is set, else the page's first entry |
| `script_op_4174A0_5` | `script_op_stage_entry_from_side` | function | game/game_378090 | read33 | vars.unk149 = side cursor + stage * 5 - 5 |
| `script_op_4174A0_6` | `script_op_stage_entry_jump` | function | game/game_378090 | read33 | jumps through the 16-bit table after the opcode, indexed by vars.unk149 |
| `script_op_4174A0_7` | `script_op_stage_entry_jump_if_flag` | function | game/game_378090 | read33 | jumps by the operand when flag 0x321 + vars.unk149 is set (and game flags 0x445 are 0) |
| `script_op_4174A0_9` | `script_op_stage_entry_set` | function | game/game_378090 | read33 | vars.unk149 = operand |
| `script_op_4174A0_10` | `script_op_stage_page_jump` | function | game/game_378090 | read33 | jumps through the 16-bit table after the opcode, indexed by vars.stage |
| `script_op_4174A0_11` | `script_op_roll_chances` | function | game/game_378090 | read33 | two operand percentages into g_chance, each rolled with rand_n(100) into its failed bit |
| `UnkChance` | `Chance` | type | - | read33 | local to game_378090: g_chance's seven-bit percentage and failed bit |
| `UnkFadeColor` | `FogColor` | type | - | read33 | local to game_378090: the four f32 colour passed to fogset_set_color |
| `func_003AD4E0` | `script_op_scripted_hit` | function | game/game_3AC190 | read34 | dispatcher of jtbl_00424590 by g_script_subop; its handlers keep the wait entries D_005053B0 and run hits from a stack ... |
| `script_op_424590_0` | `script_op_hit_waits_clear` | function | game/game_3AC190 | read34 | clears flags and word 0xC of the 32 entries of D_005053B0 and both side bits of D_005055B2 |
| `script_op_424590_1` | `script_op_hit_wait_add` | function | game/game_3AC190 | read34 | first free entry of D_005053B0 gets bit 0 and the code pointer op + s16 operand; sets bit 0 of D_005055B0 |
| `script_op_424590_2` | `script_op_hit_waits_join` | function | game/game_3AC190 | read34 | 0x80 (wait) while a used entry lacks bit 1; then clears D_005055B0 and returns 0x81 |
| `script_op_424590_3` | `script_op_hit_waits_run` | function | game/game_3AC190 | read34 | for each used entry not yet run (bit 3) hits the live actor on its cell with stack actor id + 0x12D; first hit becomes ... |
| `script_op_424590_4` | `script_op_hit_waits_mark` | function | game/game_3AC190 | read34 | adds an entry (bits 0-2, cell, op[0] id) for each live actor whose element bit is in op[1] standing on a cell with id ... |
| `script_op_424590_5` | `script_op_hit_side_jump` | function | game/game_3AC190 | read34 | jumps by the s16 operand (returns 0x81) when D_005055B2's side bit op[2] is set (2: both) |
| `script_op_424590_6` | `script_op_target_turn` | function | game/game_3AC190 | read34 | sets g_attack.target's rotation z to D_004245F0[g_script_step] degrees, one step a call over six steps (0x80 until step ... |
| `script_op_424590_7` | `script_op_selected_hit` | function | game/game_3AC190 | read34 | hits the selected actor D_00503230.selected with stack actor op[0] + 0x12D; on damage it becomes the target (handbook ... |
| `D_005053B0` | `g_hit_waits` | data | data_46E620 | read34 | 32 0x10-byte entries (flags, id, cell x/z, code pointer) of the scripted-hit opcodes |
| `D_005055B0` | `g_hit_waits_active` | data | data_46E620 | read34 | bit 0 set by script_op_424590_1/_4 when an entry is added, cleared by script_op_424590_2 |
| `D_005055B2` | `g_hit_sides` | data | data_46E620 | read34 | bit 0 when a scripted hit struck a side-0 actor, bit 1 for side 1 (script_op_424590_3, tested by _5) |
| `D_004245F0` | `g_target_turn_angles` | data | data_416C18 | read34 | six angles in degrees that script_op_424590_6 sets one by one |
| `func_003ADFA0` | `script_op_hit_area` | function | game/game_3AC190 | read34 | dispatcher of jtbl_00424610 by g_script_subop; every handler works on the area list D_005055B8 |
| `D_005055B8` | `g_hit_areas` | data | data_46E620 | read34 | 0x108-byte list of board areas (rect bytes 0x10-0x13); func_00328830 (game_3239B0) sets 0x104 to the area under the ... |
| `script_op_424610_0` | `script_op_hit_areas_init` | function | game/game_3AC190 | read34 | op[0] set: new 0x108-byte list through hit_area_clear into D_005055B8; else func_003A4B30(list, 1) |
| `script_op_424610_3` | `script_op_hit_area_jump_value` | function | game/game_3AC190 | read34 | jumps to op[3..4] when the current area's 0x04 equals op[1..2] (mode 0) or 0x04 * 100 / 0x06 is below (1) or above (2) ... |
| `script_op_424610_4` | `script_op_hit_area_mask_actors` | function | game/game_3AC190 | read34 | actor_mask_rect on g_actor_set.mask over the current area grown by op[0] cells, clamped to the board |
| `script_op_424610_7` | `script_op_hit_area_delete` | function | game/game_3AC190 | read34 | deletes the current area (func_003A4780, its deleting destructor) and clears the slot; op[0] set also calls ... |
| `script_op_424610_8` | `script_op_hit_area_select` | function | game/game_3AC190 | read34 | sets the list's current index from func_003A4E30 (mode 0), func_003A4EA0 (1) or op[1] itself (2) |
| `script_op_424610_10` | `script_op_hit_area_move_stage_id` | function | game/game_3AC190 | read34 | moves every stage entry with id special_id_get(op[0..1]) to the centre of the current area (func_002B03F0) |
| `script_op_4243C0_75` | `script_op_move_stage_id_random_cell` | function | game/game_3AC190 | read34 | moves every stage entry with id special_id_get(op[0..1]) to a random board cell with flag 0x40 (handbook 3.1, gamefree4) |
| `script_op_4243C0_78` | `script_op_board_timers_step` | function | game/game_3AC190 | read34 | counts the board's 128 timers down or scans them for one at zero (handbook 3.15, gamefree13) |
| `D_00505620` | `g_board_timer_scan` | data | data_46E620 | read34 | index of the timer script_op_4243C0_78 scans next (-1 after the count-down) |
| `func_003AF810` | `script_op_board_cam` | function | game/game_3AC190 | read34 | dispatcher of jtbl_00424640 by g_script_subop; its handlers save, zoom and restore the board camera (modes 11/12 at ... |
| `script_op_424640_0` | `script_op_board_cam_zoom` | function | game/game_3AC190 | read34 | in board camera modes 11/12 saves the camera (camera_node_copy), tilts it 10 degrees and sets distance 120/170 over 30 ... |
| `script_op_424640_2` | `script_op_board_cam_forget` | function | game/game_3AC190 | read34 | clears bit 0x10 of g_board_marker_flags, so script_op_cam_restore leaves the camera as it is |
| `script_op_424640_3` | `script_op_board_cam_mode_save` | function | game/game_3AC190 | read34 | copies the board camera mode (g_board 0x45) to 0x47 |
| `script_op_424640_4` | `script_op_board_cam_mode_restore` | function | game/game_3AC190 | read34 | sets the board camera mode back from 0x47 and calls camera_set_state with it |
| `func_003B1040` | `script_op_exp` | function | game/game_3AC190 | read34 | dispatcher of jtbl_00424660 by g_script_subop; its handlers award and commit experience after an attack |
| `script_op_424660_0` | `script_op_attack_test_setup` | function | game/game_3AC190 | read34 | fakes an attack: attacker actor 0, target actor 1, hit with damage 10, both players' 0x1D/0x1E/0x20 = 50/100/1000; no ... |
| `script_op_424660_1` | `script_op_exp_award` | function | game/game_3AC190 | read34 | handbook 3.1 (gamefresh18): pending experience for the attacker or target through actor_add_exp |
| `script_op_424660_2` | `script_op_exp_jump_if_none` | function | game/game_3AC190 | read34 | jumps by op[1..2] when the attacker, target or selected actor has no pending experience (0x15C) or is not live |
| `script_op_424660_3` | `script_op_exp_jump_if_below_100` | function | game/game_3AC190 | read34 | selects attacker or target by op[0], jumps by op[1..2] when its info exp is below 100 |
| `script_op_424660_4` | `script_op_exp_commit` | function | game/game_3AC190 | read34 | adds the attacker's, target's or selected actor's pending experience (0x15C) to its info exp and clears it |
| `func_003B02E0` | `ray_probe_create` | function | game/game_3AC190 | read34 | game_init stores its 0xB0-byte object in D_00505628; it makes the igRay, igAABox, igIntersectTraversal and igProbe the ... |
| `func_003B0E10` | `ray_probe_cast` | function | game/game_3AC190 | read34 | fills D_00505628 with origin, direction and length, walks node through node_visit_tree_with_matrix and returns the hit ... |
| `D_00505628` | `g_ray_probe` | data | data_46E620 | read34 | the ray probe of func_003B02E0, filled and read by func_003B0E10 |
| `UnkWaitEntry` | `HitWait` | type | - | read34 | the 0x10-byte entries of D_005053B0 (flags, id, cell x/z, code pointer); only game_3AC190 |
| `UnkRayProbe` | `RayProbe` | type | - | read34 | the ray probe object D_00505628 filled by func_003B0E10; only game_3AC190 |
| `script_op_4594B0_32` | `script_op_script_file_request` | function | game/game_385700 | read35 | asks func_002B17D0(0, 0x16, 900) for a file and keeps the handle in D_004FE87C, which script_op_4594B0_33 polls |
| `script_op_4594B0_33` | `script_op_script_file_run` | function | game/game_385700 | read35 | waits for D_004FE87C (func_002B1F30), copies the file's script to D_004FE900 and runs it on D_00502FF0 (func_0032ACF0) ... |
| `script_op_4594B0_34` | `script_op_attack_set_damage` | function | game/game_385700 | read35 | sets g_attack.attackerState.damage to op[1] percent off the target's hp or to op[1..2] capped at the hp (guarded C) |
| `script_op_4594B0_35` | `script_op_attack_apply_damage` | function | game/game_385700 | read35 | target info hp -= g_attack.attackerState.damage (guarded C) |
| `script_op_4594B0_36` | `script_op_shop_open` | function | game/game_385700 | read35 | allocates and clears D_004934B0, D_004934B4, D_004934B8, D_004934BC; flag 0x492 sets money to 500 |
| `script_op_4594B0_37` | `script_op_shop_close` | function | game/game_385700 | read35 | frees the four buffers script_op_4594B0_36 makes |
| `script_op_4594B0_41` | `script_op_shop_jump_unless_marked` | function | game/game_385700 | read35 | jumps by op[0..1] unless D_004934B4->unk1C (parts marked by script_op_4594B0_43) is above 0 |
| `script_op_4594B0_42` | `script_op_parts_list_free` | function | game/game_385700 | read35 | lists the present parts without bit 12 (not in a slot) into D_004934B8 and resets the menu to that count (guarded C) |
| `script_op_4594B0_43` | `script_op_shop_toggle_sell` | function | game/game_385700 | read35 | toggles bit 1 of the listed part's D_004934BC entry, adding or taking its func_0039B000 price from menu.amount; refuses ... |
| `script_op_4594B0_44` | `script_op_shop_sell_marked` | function | game/game_385700 | read35 | removes every part marked in D_004934BC (and its slot) and adds menu.amount to players[0].money, capped at 99999 ... |
| `script_op_4594B0_45` | `script_op_menu_jump_unless_moved` | function | game/game_385700 | read35 | jumps when menu.index equals the index kept at menu.unk10, else stores it there and steps on |
| `script_op_4594B0_46` | `script_op_jump_if_parts_under_10` | function | game/game_385700 | read35 | jumps when flag 0x463 is set and the three part counts of D_004934B4 add up to less than 10 |
| `script_op_4594B0_47` | `script_op_jump_if_no_slotted_part` | function | game/game_385700 | read35 | jumps when no present part has bit 12 (in a slot); the offset's high byte is shifted by 2, not 8 |
| `script_op_4594B0_48` | `script_op_parts_menu_open` | function | game/game_385700 | read35 | allocates and clears D_004934B4, D_004934B8, D_004934BC (script_op_4594B0_36 without the card list) |
| `script_op_4594B0_49` | `script_op_parts_menu_close` | function | game/game_385700 | read35 | frees the three buffers script_op_4594B0_48 makes |
| `script_op_4594B0_50` | `script_op_parts_count_by_element` | function | game/game_385700 | read35 | resets the menu and counts the present parts per card element into D_004934B4, slotted (bit 12) and free apart (guarded ... |
| `script_op_4594B0_52` | `script_op_menu_cycle_element` | function | game/game_385700 | read35 | pad 0x400/0x800 step menu.values[0] through 0-7 (the element filter of script_op_4594B0_64); jumps when it changed |
| `script_op_4594B0_53` | `script_op_menu_cycle_slot_row` | function | game/game_385700 | read35 | pad 0x400/0x800 step menu.values[1] through 0-4 with sound 0; values[1] is the slot row of script_op_4594B0_54 |
| `script_op_4594B0_54` | `script_op_slot_put_part` | function | game/game_385700 | read35 | puts the listed part D_004934B8[menu.index] into item slot values[2] + values[1] * 10, freeing the slot's old part ... |
| `script_op_4594B0_55` | `script_op_slot_jump_on_confirm` | function | game/game_385700 | read35 | on pad 0x1000 jumps (sound 1) when the slot at the cursor is filled (op[2] 0) or a part is listed at the cursor, else ... |
| `script_op_4594B0_56` | `script_op_jump_if_side_under_half` | function | game/game_385700 | read35 | jumps when twice the placed actors of side op[0] (slots 1-15 or 17-31) is below players[side].unk0F (guarded C) |
| `script_op_4594B0_57` | `script_op_jump_if_side_room` | function | game/game_385700 | read35 | jumps when players[side].unk0F - 1 minus side op[0]'s placed actors is at least op[1] |
| `script_op_4594B0_58` | `script_op_jump_on_play_hours` | function | game/game_385700 | read35 | compares g_battle_state.vars.playHours with op[2..3] by mode op[4] (== >= <= > <, bit 7 inverts) and jumps (guarded C) |
| `script_op_4594B0_59` | `script_op_jump_on_slot_card_count` | function | game/game_385700 | read35 | counts the item slots holding card op[2..3] and compares with op[5] by mode op[4], then jumps (guarded C) |
| `script_op_4594B0_60` | `script_op_jump_on_part_count` | function | game/game_385700 | read35 | counts card op[2..3]'s present parts and compares with op[5] by mode op[4], then jumps (guarded C) |
| `script_op_4594B0_64` | `script_op_card_list_by_element` | function | game/game_385700 | read35 | lists the msg 9/8 card ids of element menu.values[0] into D_004934B8 (0xFFFF when no part is owned), with owned and ... |
| `script_op_4594B0_65` | `script_op_list_card_to_regs` | function | game/game_385700 | read35 | puts op[0], the listed card D_004934B8[menu.index] and the side into regs 0-2, or jumps when the entry is 0xFFFF |
| `script_op_4594B0_67` | `script_op_actors_save_layout` | function | game/game_385700 | read35 | stores each board actor's in-use bit, cell x/z and first two int-list values in its info (guarded C) |
| `script_op_4594B0_68` | `script_op_actors_restore_layout` | function | game/game_385700 | read35 | re-places the actors saved by script_op_4594B0_67 at their cells with their scale and int list (guarded C) |
| `script_op_4594B0_69` | `script_op_jump_if_leader_knocked_out` | function | game/game_385700 | read35 | jumps when the attack knocked out card 0x115 (the leader) on side 0, or side 1 in mode 2 (op[0] 0x81) (guarded C) |
| `script_op_4594B0_70` | `script_op_jump_if_one_card_left` | function | game/game_385700 | read35 | jumps when the attack knocked out a non-leader and one of the other side's ten card slots stays in use (guarded C) |
| `script_op_4594B0_71` | `script_op_menu_jump_if_empty` | function | game/game_385700 | read35 | jumps by op[0..1] when menu.count is 0 |
| `script_op_4594B0_73` | `script_op_jump_on_player_kind_mode` | function | game/game_385700 | read35 | ten-way jump by the player kind (byte 0x10 of the player record) and D_005051AA |
| `script_op_4594B0_74` | `script_op_jump_on_player_kind` | function | game/game_385700 | read35 | five-way jump by the player kind (byte 0x10 of the player record) |
| `script_op_4594B0_75` | `script_op_jump_unless_free_parts` | function | game/game_385700 | read35 | jumps by op[0..1] unless D_004934B4->unk1A (free parts) is above 0 |
| `script_op_4594B0_77` | `script_op_card_records_restore` | function | game/game_385700 | read35 | copies back what script_op_4594B0_0 set aside (card records, 0x2D8 items, 0xF08 parts) |
| `script_op_459650_0` | `script_op_actor_set_clear` | function | game/game_385700 | read35 | clears g_actor_set's mask and its two cursor bytes |
| `script_op_459650_1` | `script_op_actor_set_next` | function | game/game_385700 | read35 | from cursor menu.unk00, selects the next actor in the mask (g_selected_actor) or jumps when none |
| `script_op_459650_2` | `script_op_actor_set_advance` | function | game/game_385700 | read35 | menu.unk00 += 1, the cursor of script_op_459650_1 |
| `script_op_459650_3` | `script_op_actor_set_count_jump` | function | game/game_385700 | read35 | counts the mask bits into menu.unk01, compares with op[3] by op[2] (== >= <=) and jumps (guarded C) |
| `script_op_459650_4` | `script_op_actor_set_add_cells` | function | game/game_385700 | read35 | actor_mask_cells(&g_actor_set.mask, cell list, 1) |
| `script_op_459650_5` | `script_op_actor_set_remove_cells` | function | game/game_385700 | read35 | actor_mask_cells(&g_actor_set.mask, cell list, 0) |
| `script_op_459650_6` | `script_op_actor_set_add_rect` | function | game/game_385700 | read35 | actor_mask_rect(&g_actor_set.mask, op[0..3], 1) |
| `script_op_459650_7` | `script_op_actor_set_remove_rect` | function | game/game_385700 | read35 | actor_mask_rect(&g_actor_set.mask, op[0..3], 0) |
| `script_op_459650_8` | `script_op_actor_set_add_side` | function | game/game_385700 | read35 | sets the mask bits of side op[0]'s in-use actors (0, 1, 0xFF turn side, 0xFE other side) (guarded C) |
| `script_op_459650_9` | `script_op_actor_set_remove_side` | function | game/game_385700 | read35 | clears side op[0]'s 16 mask bits (0, 1, 0xFF turn side, 0xFE other side) |
| `script_op_459650_10` | `script_op_actor_set_pop` | function | game/game_385700 | read35 | takes the next mask bit out (from 0, or after D_00503230.selected) into D_00503230.selected; none: goes to op[1..2] ... |
| `script_op_459650_11` | `script_op_actor_set_add_around` | function | game/game_385700 | read35 | adds the actors in the square of half-size op[1] around actor op[0]'s cell (actor_mask_rect) (guarded C) |
| `script_op_459650_12` | `script_op_actor_set_jump_if_any_of` | function | game/game_385700 | read35 | jumps when the mask shares a bit with the 32-bit op[2..5] |
| `script_op_459650_13` | `script_op_actor_set_jump_if_has` | function | game/game_385700 | read35 | jumps when actor op[2]'s (actor_resolve_code) bit is in the mask |
| `script_op_459650_14` | `script_op_actor_set_jump_if_any` | function | game/game_385700 | read35 | jumps when the mask has any of bits 0-31 set |
| `D_004FE87C` | `g_script_file_request` | data | data_46E620 | read35 | load handle script_op_4594B0_32 makes and script_op_4594B0_33 polls |
| `D_004FE900` | `g_script_file_copy` | data | data_46E620 | read35 | 0x1000-byte buffer script_op_4594B0_33 copies the loaded script to, allocated on first use |
| `D_004934B0` | `g_shop_card_list` | data | data_46E620 | read35 | 0x5A0 bytes, 6-byte card items (card id first); allocated by script_op_4594B0_36, sorted by script_op_459650_33 |
| `D_004934B4` | `g_part_counts` | data | data_46E620 | read35 | UnkShopStats: part counts per element, slotted and free totals, marked count (script_op_4594B0_50, _43) |
| `D_004934B8` | `g_part_list` | data | data_46E620 | read35 | u16 list of part numbers (script_op_4594B0_42) or card ids (script_op_4594B0_64) shown by the menu |
| `D_004934BC` | `g_part_marks` | data | data_46E620 | read35 | one 6-byte entry per part (0x578); bit 1 marks the part for sale (script_op_4594B0_43, _44) |
| `UnkShopStats` | `PartCounts` | type | - | read35 | D_004934B4: part counts per element, slotted and free totals, marked count |
| `UnkShopEntry` | `PartMark` | type | - | read35 | entry of D_004934BC, one per part; flag bit 1 marks it for sale |
| `func_003B84C0` | `file_queue_create` | function | game/game_3B1960 | read36 | game_init's call: allocates 0x30 bytes and runs func_003B8540 into g_file_queue when it is 0 |
| `func_003B8510` | `file_queue_frame` | function | game/game_3B1960 | read36 | game_frame's call: file_queue_update(g_file_queue) when the queue exists |
| `func_003B8540` | `file_queue_init` | function | game/game_3B1960 | read36 | clears the 12 words of the new FileQueue and returns it; read2 ruling form (proposed Loader_ctor: the object is the ... |
| `func_003B8580` | `file_queue_alloc_buffer` | function | game/game_3B1960 | read36 | sets buf/bufBlock (0x1C/0x20) from mem_alloc_zeroed, size 0x24, pool 0x28, state 3; -1 when buf is already set |
| `UnkLoader` | `FileQueue` | type | - | read36 | the object at g_file_queue; same layout as game_3B8680's FileQueue |
| `script_op_424660_5` | `script_op_exp_level_up` | function | game/game_3B1960 | read36 | turns the attacker's, target's or selected actor's info exp into levels, 100 a level; flag 0x4C9 at level 9 |
| `script_op_424660_6` | `script_op_jump_if_leader_selected` | function | game/game_3B1960 | read36 | jumps by op[0..1] when g_selected_actor is 0 or 0x10 (the two leaders) |
| `script_op_424660_14` | `script_op_exp_clear` | function | game/game_3B1960 | read36 | sets the selected actor's info exp to 0 |
| `script_op_424660_17` | `script_op_money_add_reward` | function | game/game_3B1960 | read36 | adds D_00504190 to players[0].money, capped at 99999 |
| `script_op_424660_18` | `script_op_menu_actor_make_current` | function | game/game_3B1960 | read36 | makes the menu's chosen actor (D_004933B0) current when live, flag 0x4A9 set, else clears 0x4A9 |
| `script_op_424660_26` | `script_op_actor_clear_effects` | function | game/game_3B1960 | read36 | clears the actor's effect fields and state, regs 0-3 = 1, id (+0x200 second side), owner \| 0x80, index |
| `script_op_424660_27` | `script_op_card_store_level` | function | game/game_3B1960 | read36 | battle_card_set_level with the actor's info level and exp |
| `script_op_424660_43` | `script_op_menu_actor_jump_if_live` | function | game/game_3B1960 | read36 | makes the menu's chosen actor current and jumps by op[0..1] when it is live |
| `script_op_424660_46` | `script_op_jump_if_leader_live` | function | game/game_3B1960 | read36 | jumps by op[0..1] when this side's leader (actor 0 or 16) has flags bit 0 |
| `func_003B7810` | `script_op_actor_info` | function | game/game_3B1960 | read36 | dispatcher of jtbl_00424B70 by g_script_subop; most handlers set an actor's info level, exp, bits, byte 7 or hp |
| `script_op_424B70_1` | `script_op_card_set_level` | function | game/game_3B1960 | read36 | sets the card record's level to op[1], adds op[2] to its exp, copies both to the actor's info |
| `script_op_424B70_8` | `script_op_actor_heal` | function | game/game_3B1960 | read36 | sets the actor's info hp to its maxHp and its state to 0 |
| `script_op_424660_7` | `script_op_points_reset` | function | game/game_3B1960 | read36 | clears D_00504170's three row points and gives it 3 points to spend (pointsLeft 0x10) |
| `script_op_424660_8` | `script_op_points_edit` | function | game/game_3B1960 | read36 | pad up/down moves the row cursor, right/left spends or returns a point (row + player nibble < 10); was called a shop ... |
| `script_op_424660_9` | `script_op_points_apply` | function | game/game_3B1960 | read36 | adds the three row points to the player's nibbles at 0x24/0x25, then levels the actor up as script_op_424660_5 |
| `D_00504170` | `g_point_alloc` | data | data_46E620 | read36 | the row points spent by script_op_424660_8 and added to the player's nibbles by script_op_424660_9 |
| `UnkShopState` | `PointAlloc` | type | - | read36 | type of D_00504170 (three row counts, two row bases, points left at 0x10) |
| `script_op_424660_16` | `script_op_money_reward_compute` | function | game/game_3B1960 | read36 | D_00504190 = table D_00424308[D_0048FF28] + live actors 16-31 * 5% of it + D_004906B0 (bonus at most 999) |
| `D_00504190` | `g_money_reward` | data | data_46E620 | read36 | written by script_op_424660_16, added to players[0].money by script_op_424660_17 |
| `D_0050418C` | `g_money_reward_base` | data | data_46E620 | read36 | the reward's base, D_00424308[D_0048FF28] (script_op_424660_16) |
| `D_0050418E` | `g_money_reward_bonus` | data | data_46E620 | read36 | the reward's bonus: live second-side actors * base * 5 / 100 + D_004906B0, at most 999 |
| `D_00424308` | `g_money_reward_bases` | data | data_416C18 | read36 | u16 table indexed by D_0048FF28 in script_op_424660_16 |
| `func_003A4640` | `hit_area_build` | function | game/game_39B9F0 | read37 | clears a 0x18-byte area, stores id, hp = maxHp = arg3 and its cell rectangle, sets flag 0x100 on those board cells ... |
| `func_003A4780` | `hit_area_delete` | function | game/game_39B9F0 | read37 | deleting destructor of a g_hit_areas item: restores its cells (flags 0x120 cleared, id and height from 0x14/0x16) ... |
| `func_003A4BC0` | `hit_area_list_add` | function | game/game_39B9F0 | read37 | new 0x18 bytes, hit_area_build, stored in the first empty of the 64 slots, count + 1 |
| `func_003A4B30` | `hit_area_list_delete` | function | game/game_39B9F0 | read37 | deletes the 64 areas with hit_area_delete, then the list when flags > 0 (script_op_hit_areas_init, op[0] clear) |
| `hit_area_clear` | `hit_area_list_clear` | function | game/game_39B9F0 | read37 | memset of 0x108 bytes, the size of g_hit_areas (64 pointers, count, current); script_op_hit_areas_init calls it on the ... |
| `func_003A4E30` | `hit_area_list_find_next` | function | game/game_39B9F0 | read37 | next slot after *out whose area has this id: index to *out, returns 1, else 0 |
| `func_003A4CC0` | `hit_area_list_assign` | function | game/game_39B9F0 | read37 | gives the only free area with this id (unk0C 0), or a random one (rand_n) of several, the values arg2 (0x02) and arg3 ... |
| `func_003A4A80` | `hit_area_load_actor` | function | game/game_39B9F0 | read37 | actor_reset on g_board_actors[30] (D_00502DB0), then its hp from the area's 0x04 and its 0x13E from 0x06 ... |
| `func_003A4AE0` | `hit_area_store_actor` | function | game/game_39B9F0 | read37 | area's 0x04 = hp of g_board_actors[30]'s info (D_00502EE0) (script_op_424610_2, op[0] clear) |
| `UnkPanelItem39` | `HitArea` | type | - | read37 | items of g_hit_areas (0x18 bytes): id, hp/maxHp, cell rectangle at 0x10 |
| `UnkPanelList39` | `HitAreaList` | type | - | read37 | g_hit_areas: 64 HitArea pointers, count at 0x100, current at 0x104 |
| `script_op_424320_5` | `script_op_item_pick_reset` | function | game/game_39B9F0 | read37 | D_00504054 = 0, the id script_op_item_pick steps |
| `script_op_424320_20` | `script_op_pad_edit_player` | function | game/game_39B9F0 | read37 | pad edits player 0's bytes 0xE, words 0x2/0xC (handbook, gamefresh9), copies to player 1; 0x4000 ends |
| `script_op_424320_22` | `script_op_set_attacker_card` | function | game/game_39B9F0 | read37 | g_attack.attacker = g_board_actors[11] (D_005002F0) given card D_0050409A at level 1, owner 0 |
| `script_op_424320_23` | `script_op_set_target_card` | function | game/game_39B9F0 | read37 | g_attack.target = g_board_actors[12] (D_00500530) given card D_0050409E at level 1, owner 0 |
| `script_op_4243C0_2` | `script_op_markers_to_actor` | function | game/game_39B9F0 | read37 | func_002B03F0(time 0) of g_board_markers and D_004FE914 onto the actor of code op[0] |
| `D_00504054` | `g_item_pick_id` | data | data_46E620 | read37 | item id script_op_item_pick steps through 0..0x114 and stores; script_op_424320_5 resets it |
| `script_op_4174A0_17` | `script_op_cursor_cell_side_toggle` | function | game/game_37E970 | read38 | flips g_battle_state.vars bit 1 when the cursor cell (D_004FE920, D_004FE922) has flag 0x200 for side 1 or 0x400 for ... |
| `script_op_4174A0_18` | `script_op_jump_if_player0_first` | function | game/game_37E970 | read38 | jumps by op[0..1] when vars bit 0 (the first player) is 0, else steps over it |
| `script_op_4174A0_19` | `script_op_jump4_menu_side` | function | game/game_37E970 | read38 | four-way jump: flag_get_number(0x445, 2) == 2 picks op 4..7 over 0..3, the menu side D_005051CC the second offset of ... |
| `script_op_4174A0_20` | `script_op_jump_menu_column` | function | game/game_37E970 | read38 | two-way jump on the menu column D_005051CD (zero: op[0..1], else op[2..3] + 2) |
| `script_op_4174A0_21` | `script_op_player_vars_set` | function | game/game_37E970 | read38 | sets vars unk18B[i], unk18D[i] and the halfword unk190[i] of player op[0] from op[1..4] |
| `script_op_4174A0_22` | `script_op_jump_cursor_cell_side` | function | game/game_37E970 | read38 | jumps by op[0..1] when the cursor cell has flag 0x400 for side 1 or 0x200 for side 0 (the reverse of the toggle ... |
| `script_op_4174A0_24` | `script_op_menu_values_reset` | function | game/game_37E970 | read38 | zeroes g_actor_set.menu.values[0..4] and sets values[5] from the operand byte |
| `script_op_4174A0_25` | `script_op_cam_anim_play_table` | function | game/game_37E970 | read38 | cam_anim_play of the D_00417560 entry at [D_00504128][D_00504130], +1000 or -1000 by comparing the D_00417590 and ... |
| `script_op_4174A0_27` | `script_op_stage_flags_clear` | function | game/game_37E970 | read38 | flag_clear of the stage's five flags 0x320 + (stage - 1) * 5 .. |
| `script_op_4174A0_31` | `script_op_stage_flag_count` | function | game/game_37E970 | read38 | sets flag 0x47D when fewer than two of the stage's five flags (0x341.. or 0x321.. by game mode 0x445) are set; also ... |
| `script_op_4174A0_32` | `script_op_stage_values_load` | function | game/game_37E970 | read38 | loads player 0's 0x0C, 0x02, 0x0E from the D_00424166 rows of vars.unk149 and raises 0x0C to the larger of the two ... |
| `script_op_4174A0_34` | `script_op_state_copies_alloc` | function | game/game_37E970 | read38 | operator_new two 0x2868-byte copies of g_battle_state per side in D_00493350, the first filled; picks set to 0xFFFF |
| `script_op_4174A0_35` | `script_op_state_copies_free` | function | game/game_37E970 | read38 | frees both copies per side of D_00493350 (only the first pointer cleared) |
| `script_op_4174A0_37` | `script_op_part_lists_free` | function | game/game_37E970 | read38 | frees and clears g_shop_card_list, g_part_counts, g_part_list, g_part_marks |
| `script_op_4174A0_38` | `script_op_side_pick_part` | function | game/game_37E970 | read38 | stores g_part_list[menu.index] as the side's pick in D_00493350.ids unless all five part records of it are taken in the ... |
| `script_op_4174A0_39` | `script_op_state_restore` | function | game/game_37E970 | read38 | copies parts of the side's saved copy back into g_battle_state by operand (cards 0x198, items 0x2D8, parts 0xF08, 0x8A0 ... |
| `script_op_4174A0_40` | `script_op_state_save` | function | game/game_37E970 | read38 | copies parts of g_battle_state into the side's copy by operand; op 3 the whole state into the second copy |
| `script_op_4174A0_41` | `script_op_jump_if_stage_entry` | function | game/game_37E970 | read38 | jumps by op[1..2] when vars.unk149 + 1 equals op[0] |
| `script_op_4174A0_42` | `script_op_flags_merge_saved` | function | game/game_37E970 | read38 | flag_set of each flag 0x321..0x339 set in either side's copy (bitset at +4); flag 0x500 in either sets all |
| `script_op_4174A0_43` | `script_op_side_pick_clear` | function | game/game_37E970 | read38 | D_00493350.ids[side] = 0xFFFF |
| `script_op_4594B0_0` | `script_op_battle_cards_backup` | function | game/game_37E970 | read38 | copies the card records, items and part records to D_00492650, D_00492790, D_00492858; sets both players' 0x0E from the ... |
| `script_op_4594B0_5` | `script_op_player_values_set` | function | game/game_37E970 | read38 | sets three halfwords of both player records (D_004906B0..B4, D_00490704..08) from the operands; game mode 0x445 == 2 ... |
| `script_op_4594B0_6` | `script_op_points_add_actor_gain` | function | game/game_37E970 | read38 | adds the current actor's 0x15A to its owner's points up to their bound, counted up on screen (icon, sound 5), skipped ... |
| `script_op_4594B0_9` | `script_op_jump_on_slot_count` | function | game/game_37E970 | read38 | counts D_00502FF0's used ids3 slots; fewer than five: op[0..1] + 2, else op[2..3] + 4 |
| `script_op_4594B0_10` | `script_op_points_add_gain` | function | game/game_37E970 | read38 | adds player (op & 1)'s gain to its points up to their bound, counted up on screen unless op >= 2 (existing comment) |
| `script_op_4594B0_11` | `script_op_jump_on_cost` | function | game/game_37E970 | read38 | branches (op[0] picks the sense) on: current actor live, the current player's, info bit 0 clear, and the player's ... |
| `script_op_4594B0_12` | `script_op_points_pay_cost` | function | game/game_37E970 | read38 | takes a cost from the current actor's owner's points, counted down on screen (existing comment) |
| `script_op_4594B0_13` | `script_op_jump_if_none_affordable` | function | game/game_37E970 | read38 | steps over op[0..1] when the side to play has a field actor whose cost is within the player's points, else jumps |
| `script_op_4594B0_14` | `script_op_script_file_load` | function | game/game_37E970 | read38 | g_script_file_request = func_002B17D0(0, 0x16, D_00504092), plus 300 under flag 0x481; script_op_4594B0_15 and _23 wait ... |
| `script_op_4594B0_16` | `script_op_scale_matrix_set` | function | game/game_37E970 | read38 | scale op[1..2] / 100 on D_004FE880 (actor code 0x1F) or D_004FE8C0 (0x1E), applied to that actor's entry objects |
| `script_op_4594B0_17` | `script_op_actor_move_card_pos` | function | game/game_37E970 | read38 | func_002B03F0 (move to a position) with the D_00419A40 row of the actor's card, in tenths |
| `script_op_4594B0_19` | `script_op_first_player_turn` | function | game/game_37E970 | read38 | g_battle_player = vars bit 0 (the first player), then jumps through the two-offset table by player |
| `script_op_4594B0_20` | `script_op_set_player` | function | game/game_37E970 | read38 | g_battle_player = operand & 1 |
| `script_op_4594B0_21` | `script_op_jump_on_bit1` | function | game/game_37E970 | read38 | two-way jump on vars bit 1 (op[0] set inverts it), the bit the cursor-cell toggle flips |
| `script_op_4594B0_22` | `script_op_jump_if_first_player_turn` | function | game/game_37E970 | read38 | jumps when g_battle_player is the first player (vars bit 0); op[0] set inverts |
| `script_op_4594B0_25` | `script_op_card_value_to_reg` | function | game/game_37E970 | read38 | script register 0 = g_card_data[card].unk1B + 0xAF (0xB0 when zero) for actor code 0xFC or 0xFB |
| `script_op_4594B0_29` | `script_op_actors_clear_stats` | function | game/game_37E970 | read38 | clears maxHp, hp, 0x13C/0x13E, info 0x0C/0x0E, bit flags and effectFlags of all 32 board actors |
| `script_op_4594B0_30` | `script_op_attack_save` | function | game/game_37E970 | read38 | D_00503230.savedAttacker/savedTarget = g_attack's pair (handbook 913) |
| `script_op_4594B0_31` | `script_op_attack_restore` | function | game/game_37E970 | read38 | g_attack's pair = D_00503230.savedAttacker/savedTarget |
| `D_00493350` | `g_battle_state_copies` | data | data_46E620 | read38 | two 0x2868-byte copies of g_battle_state per side, the sides' picks and a lowest value (script_op_4174A0_34/_35/_39/_40) |
| `D_004FE920` | `g_cursor_cell_x` | data | data_46E620 | read38 | cursor cell column: board cell index x + y * width (here, msg_field_cursor_cell, board_marker_step) |
| `D_004FE922` | `g_cursor_cell_y` | data | data_46E620 | read38 | cursor cell row, paired with D_004FE920 |
| `D_00492650` | `g_card_records_backup` | data | data_46E620 | read38 | 0x140-byte copy of the card records (script_op_4594B0_0) |
| `D_00492790` | `g_item_records_backup` | data | data_46E620 | read38 | 0xC8-byte copy of the item records at 0x2D8 (script_op_4594B0_0) |
| `D_00492858` | `g_part_records_backup` | data | data_46E620 | read38 | 0xAF0-byte copy of the part records at 0xF08 (script_op_4594B0_0) |
| `UnkStageLimits` | `StageValues` | type | - | read38 | 6-byte rows of D_00424166 read by vars.unk149 into player 0's record |
| `script_op_4174A0_26` | `script_op_card_marks_clear` | function | game/game_37E970 | read38 | asm: for each present one of the 16 card records (0x198) clears bit 4 of +6 and bit 14 of the item record its byte +4 ... |
| `script_op_4174A0_28` | `script_op_item_marks_rebuild` | function | game/game_37E970 | read38 | asm: clears bit 14 of all 50 item records (0x2D8), then sets it on the item of each present card record with bit 4 set |
| `script_op_4174A0_30` | `script_op_menu_parts_take` | function | game/game_37E970 | read38 | asm: for the three card ids in g_actor_set.menu.values (byte pairs) takes the first free part record (present, kind 1) ... |
| `script_op_4174A0_36` | `script_op_part_list_build` | function | game/game_37E970 | read38 | asm: allocates g_part_counts, g_part_list, g_part_marks, lists the side's copy's present part records without bit 12 ... |
| `script_op_4594B0_23` | `script_op_file_actor_model_load` | function | game/game_37E970 | read38 | asm, multi-step: waits for g_script_file_request, copies its script to g_script_file_copy, makes a stage entry from the ... |
| `script_op_4155F0_13` | `script_op_actor_set_color` | function | game/game_2CF6A0 | read39 | func_00377CB0 -> func_00339E10 (the colour change of board_set_color) with bytes op[1..4], time op[5..6], mode op[7..8] ... |
| `script_op_4155F0_16` | `script_op_actor_move_to` | function | game/game_2CF6A0 | read39 | func_002B03F0 (move to a position) of actor op[1] to the s16 op[2..7] (tenths when op[0] is set), time op[8..9], mode ... |
| `script_op_4155F0_17` | `script_op_actor_wait_idle` | function | game/game_2CF6A0 | read39 | returns 0x80 until actor_is_idle of actor op[0] |
| `script_op_4155F0_18` | `script_op_actor_copy_pose` | function | game/game_2CF6A0 | read39 | UnkActor_copyPose(actor op[0], actor op[1]) |
| `script_op_4155F0_20` | `script_op_actors_move_by` | function | game/game_2CF6A0 | read39 | func_002B0600 (move by an offset) of each actor of code op[1] by the s16 op[2..7] (tenths when op[0] is set), time ... |
| `script_op_4155F0_22` | `script_op_actor_clip_load` | function | game/game_2CF6A0 | read39 | steps: requests file kind op[2], id op[1] + 5 * D_0048FF80[actor].id (func_002B17D0); skipped when func_002B16C0 gives ... |
| `script_op_4155F0_23` | `script_op_actor_clip_release` | function | game/game_2CF6A0 | read39 | func_0032B020(actor op[0], slot op[1]): removes the slot's effects, clears clip slot op[1] (actor_clip_slot_clear) and ... |
| `script_op_4155F0_24` | `script_op_actor_set_current` | function | game/game_2CF6A0 | read39 | only calls actor_set_current (g_current_actor = g_selected_actor) |
| `script_op_4155F0_25` | `script_op_jump_by_current_actor` | function | game/game_2CF6A0 | read39 | table of (actor, s16 offset) entries ended by 0xFF 0xFF; script_jump_table to the entry whose actor is g_current_actor |
| `script_op_4155F0_27` | `script_op_actors_set_clip` | function | game/game_2CF6A0 | read39 | actor_set_clip(entry, op[1]) when op[1] < 11 on the stage entry of each actor of code op[0] |
| `script_op_4155F0_28` | `script_op_actor_build_render_lists` | function | game/game_2CF6A0 | read39 | steps: scene_geometry_collect under actor op[0]'s entry root 0xC0 and scene_build_render_lists, then ... |
| `script_op_4155F0_30` | `script_op_actors_scale` | function | game/game_2CF6A0 | read39 | func_002B12F0 (scale from -> to over time, as script_op_4243C0_6) with op[1..6] and op[7..12] / 100, time op[13..14] ... |
| `script_op_4155F0_31` | `script_op_actor_copy_state` | function | game/game_2CF6A0 | read39 | memcpy of actor op[1]'s 0x134-0x16F and its 0x24-byte info record into actor op[0] |
| `script_op_4155F0_32` | `script_op_actor_set_card` | function | game/game_2CF6A0 | read39 | actor_set_card(actor op[0], card op[1], mode 1) after setting info bytes 5 and 6 from op[4] or the battle card record ... |
| `script_op_4155F0_34` | `script_op_actor_add_depth_write` | function | game/game_2CF6A0 | read39 | attrlist_add_depth_write_state on the igAttrSet at 0xB4 (else 0xC0) of the stage entry of actor code[2]; drops the ... |
| `script_op_4155F0_38` | `script_op_actor_entry_set_angles` | function | game/game_2CF6A0 | read39 | func_002B0870 (set angles, as script_op_entry_rotate) at once on actor op[2]'s stage entry: the s16 op[2..7] when op[1] ... |
| `script_op_4155F0_40` | `script_op_actor_move_forward` | function | game/game_2CF6A0 | read39 | func_002B0600 (move by) of actor op[0] by its func_00377B90 vector (D_00437420 turned by its matrix) times op[1..2] ... |
| `script_op_4155F0_42` | `script_op_actor_place_at_actor` | function | game/game_2CF6A0 | read39 | func_0032D640 places actor op[1] at actor op[2]'s position facing actor_facing_snap(op[2]); operands read from code + ... |
| `script_op_4155F0_43` | `script_op_actor_facing_changed` | function | game/game_2CF6A0 | read39 | op[1] set: saves actor_facing_quarter of actor op[0] in D_00493670; else jumps to op[2..3] + 4 when it differs ... |
| `script_op_4155F0_45` | `script_op_actor_set_heading` | function | game/game_2CF6A0 | read39 | func_002B0870 (angles over time) of actor op[0] with the y angle op[1..2] degrees, the other two kept from func_002B0730 |
| `script_op_4155F0_52` | `script_op_actor_jump_on_owner` | function | game/game_2CF6A0 | read39 | jumps to op[3..4] + 3 when actor op[1]'s info owner is op[2] (op[0] set) or is not (op[0] clear) |
| `script_op_4155F0_54` | `script_op_actor_set_alpha_percent` | function | game/game_2CF6A0 | read39 | actor_set_alpha(actor op[0] or g_current_actor for 0xFF, op[1..2] * 255 / 100) |
| `func_002D1800` | `script_op_actor_set_speed` | function | game/game_2CF6A0 | read39 | entry_chain_set_speed of actor op[0]'s stage entry to op[1..2] / 100 |
| `script_op_4155F0_63` | `script_op_actor_jump_on_idle` | function | game/game_2CF6A0 | read39 | jumps to op[2..3] + 4 when actor_is_idle of actor op[0] (op[0] != 0) or when not (op[0] == 0) |
| `script_op_4155F0_65` | `script_op_actor_jump_on_frame` | function | game/game_2CF6A0 | read39 | jumps to op[3..4] + 5 when track_passing_frame of actor op[0]'s entry track and frame op[1..2] |
| `script_op_4155F0_66` | `script_op_actor_jump_on_card` | function | game/game_2CF6A0 | read39 | jumps to op[2..3] + 4 when actor op[0]'s info id is op[1] |
| `script_op_4155F0_73` | `script_op_actors_show_part` | function | game/game_2CF6A0 | read39 | actor_show_part or actor_hide_part (op[2]) of part op[1] on the entry of each actor of code op[0] |
| `script_op_4155F0_75` | `script_op_actor_face_actor` | function | game/game_2CF6A0 | read39 | func_002B0870 turns actor op[0]'s y angle to the axis direction (0, 90, -90, 180 degrees) of actor op[1], the shorter ... |
| `script_op_4155F0_76` | `script_op_actors_set_owner` | function | game/game_2CF6A0 | read39 | op[0] 0: owner 0xFFFF, 1: owner op[2] on each actor of code op[1]; 2: actor_change_owner op[1] -> op[2] on all 32, 3 ... |
| `D_00493670` | `g_script_saved_quarter` | data | data_46E620 | read39 | the actor_facing_quarter script_op_4155F0_43 saves and compares |
| `UnkMotionArgs` | `ScriptColorArgs` | type | - | read39 | the four colour bytes script_op_4155F0_13 and _15 pass to func_00377CB0 (func_00339E10, as board_set_color) and ... |
| `func_002AFC10` | `color_fade_to` | function | game/game_2AFC10 | read41 | sets four colour bytes at once (time 0) or animates them (type 2) in (flags & 0xFF) + 1 steps ... |
| `func_002AFD20` | `xform_reset` | function | game/game_2AFC10 | read41 | UnkTransform to the default position D_004373E0, identity quaternion, scale D_004373F0, flags 0 |
| `func_002B07B0` | `math_angles_to_quat` | function | game/game_2AFC10 | read41 | returns the quaternion of x, y, z angles (z, x, y rotations multiplied); twin of func_002B0A10 by value |
| `func_002AFDA0` | `xform_build_matrix` | function | game/game_2AFC10 | read41 | scale, then rotation (func_001DBE00 from the quaternion), then translation into a matrix copied to arg 1 |
| `func_002AFEB0` | `xform_get_rotation_matrix` | function | game/game_2AFC10 | read41 | the rotation alone as a matrix (func_001DBE00), from the angles when flags bit 2 is set |
| `func_002B0150` | `xform_mark_dirty` | function | game/game_2AFC10 | read41 | animation callback: flags \|= 3 on the transform it was registered with |
| `func_002AFF50` | `xform_scale_to` | function | game/game_2AFC10 | read41 | sets or animates the scale to target's sizes keeping each axis' current sign (mirroring) |
| `func_002B0160` | `xform_scale_x_to` | function | game/game_2AFC10 | read41 | animates scale x to \|x\| with the current sign (type 7) |
| `func_002B0210` | `xform_scale_y_to` | function | game/game_2AFC10 | read41 | animates scale y to \|y\| with the current sign (type 7) |
| `func_002B02D0` | `xform_mirror_x` | function | game/game_2AFC10 | read41 | scale x keeps its size, negative when flip is set; flags \|= 3 |
| `func_002B0360` | `xform_mirror_y` | function | game/game_2AFC10 | read41 | scale y keeps its size, negative when flip is set; flags \|= 3 |
| `func_002B03F0` | `xform_move_to` | function | game/game_2AFC10 | read41 | position set at once or moved to target over time (type 10); returns the animation |
| `func_002B04E0` | `xform_move_x_to` | function | game/game_2AFC10 | read41 | animates position x to a float (type 7) and marks the transform dirty |
| `func_002B0540` | `xform_move_y_to` | function | game/game_2AFC10 | read41 | animates position y to a float (type 7) and marks the transform dirty |
| `func_002B05A0` | `xform_move_z_to` | function | game/game_2AFC10 | read41 | animates position z to a float (type 7) and marks the transform dirty |
| `func_002B0600` | `xform_move_by` | function | game/game_2AFC10 | read41 | position moved by a vector at once or over time (type 10, target pos + by) |
| `func_002B0730` | `xform_get_angles` | function | game/game_2AFC10 | read41 | returns rot as Euler angles, converting the quaternion (func_001DBF80) and setting flags bit 2 when needed |
| `func_002B0870` | `xform_turn_to_angles` | function | game/game_2AFC10 | read41 | rotation set to Euler angles at once or turned there over time (type 13), angles form first |
| `func_002B0A10` | `xform_angles_to_quat` | function | game/game_2AFC10 | read41 | rebuilds rot as the quaternion of the given angles and clears flags bit 2 (handbook 3.4) |
| `func_002B09D0` | `xform_get_quat` | function | game/game_2AFC10 | read41 | returns rot as a quaternion, rebuilding it from the angles when flags bit 2 is set |
| `func_002B0AE0` | `xform_turn_to_quat` | function | game/game_2AFC10 | read41 | rotation set to a quaternion at once or turned there over time (type 12) |
| `func_002B0BF0` | `xform_face_direction` | function | game/game_2AFC10 | read41 | math_direction_to_angles of a non-zero vector, then set or turned to those angles (type 13) |
| `func_002B1080` | `xform_wrap_angles_step` | function | game/game_2AFC10 | read41 | animation callback of func_002B0DA0: wraps the three angles into -pi..pi, flags \|= 3 |
| `func_002B0DA0` | `xform_turn_to_angles_wrapped` | function | game/game_2AFC10 | read41 | as func_002B0870 with a plain vector move (type 10) whose steps and end wrap the angles into -pi..pi |
| `func_002B1220` | `xform_move_from_to` | function | game/game_2AFC10 | read41 | func_002B03F0 to from at once, then to to over time (w 1) |
| `func_002B12F0` | `xform_scale_from_to` | function | game/game_2AFC10 | read41 | func_002AFF50 to from at once, then to to over time (w 1) |
| `func_002B13A0` | `anim_set_elapsed_at` | function | game/game_2AFC10 | read41 | anim_set_elapsed_in_range on the one byte at arg 0 |
| `func_002B13B0` | `xform_is_animating` | function | game/game_2AFC10 | read41 | anim_find_in_range over the whole 0x34-byte transform |
| `func_002B13C0` | `xform_rot_is_animating` | function | game/game_2AFC10 | read41 | anim_find_in_range over rot (0x10-0x20) |
| `func_002B13D0` | `file_init` | function | game/game_2AFC10 | read41 | main: IOP reset with IOPRP271.IMG, CD init, finds each name of D_00414FB0 as \NAME;1, clears the 64 load slots |
| `func_002B16C0` | `file_entry_size` | function | game/game_2AFC10 | read41 | next offset minus this one in archive table D_00415030[table], rounded up to 2 KB sectors |
| `func_002B17D0` | `file_load_start` | function | game/game_2AFC10 | read41 | takes a free one of the 64 load slots for file index of archive table; returns the handle or -1 (handbook 13.1) |
| `func_002B1B10` | `file_loads_update` | function | game/game_2AFC10 | read41 | game_frame: steps the load slots (sceCdRead, "error sceCdRead"), unpacking through func_002B2500 |
| `func_002B1EA0` | `file_load_take` | function | game/game_2AFC10 | read41 | returns a load's data, freeing the slot once done (state 7 to 0) |
| `func_002B1EF0` | `file_load_size` | function | game/game_2AFC10 | read41 | a load's size (slot 0x10), 0 for a negative handle |
| `func_002B1F30` | `file_load_done` | function | game/game_2AFC10 | read41 | true when the slot's state is 7 (loaded) or 0 (free) |
| `func_002B1FE0` | `file_record_exists` | function | game/game_2AFC10 | read41 | id's high byte below the record table's group count and low byte below that group's record count |
| `func_002B2130` | `file_record_load` | function | game/game_2AFC10 | read41 | file_load_start for a record id, through the record tables at 0x40C810 and 0x40C850 |
| `func_002B2500` | `file_decompress` | function | game/game_2AFC10 | read41 | unpacker driven by flag bytes (an 0xFF flag byte copies 8 literal bytes); file_req_unpack and func_002B1B10 |
| `func_002B27F0` | `alchemy_set_ini_path` | function | game/game_2AFC10 | read41 | stores "cdrom0:\ALCHEMY.INI;1" and 2 for func_00188EC0 |
| `func_002B2850` | `cam_move_target_vec4` | function | game/game_2AFC10 | read41 | cam_move_target's vec4 form: anim_value_start on the look-at point at 0x74 (type 10) |
| `func_002B28F0` | `camera_node_init` | function | game/game_2AFC10 | read41 | camera_nodes_create's 0x2D0-byte node set up: matrices to identity, xform_reset, cam_anims_reset |
| `func_002B2A60` | `camera_node_delete` | function | game/game_2AFC10 | read41 | read2's <type>_delete: frees the points and the two references, the block when flags > 0 |
| `func_002B2B40` | `camera_node_enable` | function | game/game_2AFC10 | read41 | sets or clears flags bit 0 at 0x14C; script_op_camera_enable |
| `func_002B2B70` | `camera_node_set_flags` | function | game/game_2AFC10 | read41 | replaces, adds or clears the high half of the flags at 0x14C; returns the old flags |
| `D_00486FD0` | `g_file_loader` | data | data_46E620 | read41 | archive positions found by func_002B13D0 and 64 load slots of 0x1C bytes from 0x108 |
| `D_00414FB0` | `g_archive_names` | data | data_3FE1E4 | read41 | the 32 archive file names func_002B13D0 looks up on the disc |
| `D_00415030` | `g_archive_tables` | data | data_3FE1E4 | read41 | per-archive offset tables (31-bit offsets) func_002B16C0 and func_002B17D0 read |
| `UnkObj2AFD20` | `XformVecs` | type | - | read41 | the transform as three vectors (position, rotation, scale) and flags; func_002AFD20 |
| `UnkAnimObj` | `XformFloats` | type | - | read41 | the transform's position and scale as single floats (func_002B04E0, func_002B0160) |
| `UnkObj2B09D0` | `XformQuat` | type | - | read41 | the transform with rot read as a quaternion (func_002B09D0) |
| `UnkObj2B0730` | `XformAngles` | type | - | read41 | the transform with rot read as Euler angles (func_002B0730) |
| `UnkObj2B13C0` | `XformRotView` | type | - | read41 | the transform's rot alone (func_002B13C0) |
| `UnkFlagObj2B1` | `XformFlagsView` | type | - | read41 | the transform's flags alone (func_002B1080) |
| `UnkSlot` | `FileLoad` | type | - | read41 | one of g_file_loader's 64 load slots (state 7 loaded, data 0x04, size 0x10) |
| `UnkSlotSys` | `FileLoader` | type | - | read41 | g_file_loader's view: the load slots from 0x108 |
| `UnkOffsetEntry` | `FileTableEntry` | type | - | read41 | an archive table entry: 31-bit offset and a flag bit |
| `func_002B1720` | `file_unpacked_size` | function | game/game_2AFC10 | read41 | entry of D_004150B0[table]; func_002B17D0 allocates it plus 0x180 for a packed load; file_req_unpack |
| `D_004150B0` | `g_archive_unpacked_sizes` | data | data_3FE1E4 | read41 | per-archive tables of unpacked file sizes (-1: none); func_002B1720, func_002B17D0 |
| `script_op_4243C0_5` | `script_op_entry_to_actor` | function | game/game_3A63C0 | read40 | func_002B03F0 puts stage entry op[0] (0xFF: g_board_markers) on actor op[1], then func_002B0540 to the actor's height - ... |
| `script_op_4243C0_6` | `script_op_entry_scale_xz` | function | game/game_3A63C0 | read40 | func_002B12F0 scales stage entry op[0] in x and z from op[1..2]/100 to op[3..4]/100 over op[5..6] frames |
| `script_op_4243C0_8` | `script_op_board_rect_from_grid` | function | game/game_3A63C0 | read40 | copies height (+ op[4]) and id of the active grid's cells in the rectangle op[0..3] into g_board->cells |
| `script_op_4243C0_9` | `script_op_board_rect_raise` | function | game/game_3A63C0 | read40 | cells of the rectangle op[0..3] lower than op[4] get that height and id op[5..6]; flag 0x20 recomputed |
| `script_op_4243C0_15` | `script_op_board_flag15_set` | function | game/game_3A63C0 | read40 | sets (operand non-zero) or clears bit 0x8000 of g_board->flags |
| `script_op_4243C0_17` | `script_op_board_flag19_set` | function | game/game_3A63C0 | read40 | sets (operand non-zero) or clears bit 0x80000 of g_board->flags |
| `script_op_4243C0_21` | `script_op_marker_to_player_cell` | function | game/game_3A63C0 | read40 | func_00326D20 moves g_board_markers to the cell unk18B/unk18D of the player picked by op[0] and bits18A bit 1 (handbook ... |
| `script_op_4243C0_23` | `script_op_board_highlight_reset` | function | game/game_3A63C0 | read40 | whole body board_highlight_clear(g_board) and board_set_flags(g_board, 0x18C, 0) |
| `script_op_4243C0_24` | `script_op_jump_if_list_at_cursor` | function | game/game_3A63C0 | read40 | func_00398D90 fills D_004933B0 for the current actor and the cursor cell; jumps by op[0..1] when not empty, else by ... |
| `script_op_4243C0_27` | `script_op_list_next_target` | function | game/game_3A63C0 | read40 | while D_004933B0 has entries: current actor is g_attack.attacker, the next entry g_selected_actor and the target; at ... |
| `script_op_4243C0_28` | `script_op_switch_card_kind` | function | game/game_3A63C0 | read40 | jumps by the 16-bit table entry indexed by the kind field of actor 0xFE's card record (handbook 714) |
| `script_op_4243C0_30` | `script_op_list_fill_roll` | function | game/game_3A63C0 | read40 | sets or clears flags 0x456 (and 0x45C for type 1 value 5 cards) by rand_n(2), then func_00398200 fills D_004933B0 |
| `script_op_4243C0_31` | `script_op_list_next` | function | game/game_3A63C0 | read40 | whole body g_actor_set.menu.index++ (the list cursor D_004934D2) |
| `script_op_4243C0_32` | `script_op_call_switch_card_type` | function | game/game_3A63C0 | read40 | pushes the address after a 0xFFFF-ended table and jumps by the entry the card record's type or value picks (handbook ... |
| `script_op_4243C0_33` | `script_op_jump_if_can_evolve` | function | game/game_3A63C0 | read40 | jumps by op[1..2] when actor_can_evolve holds for actor op[0], else skips 3 bytes |
| `script_op_4243C0_34` | `script_op_player_card_flags` | function | game/game_3A63C0 | read40 | sets flags 0x49E, 0x49F, 0x4A2, 0x4A3, 0x4CA and the target from actor 0xFE's card (message 2 of group 11, card record ... |
| `script_op_4243C0_37` | `script_op_list_effects_tick` | function | game/game_3A63C0 | read40 | walks the actors from the list cursor, actor_effect_tick on each live one until one with effectFlags 0x10 or ... |
| `script_op_4243C0_38` | `script_op_list_effect_tick_next` | function | game/game_3A63C0 | read40 | actor_effect_tick on the actor at the list cursor, then the cursor advances |
| `script_op_4243C0_39` | `script_op_branch_if_effect_flags` | function | game/game_3A63C0 | read40 | jumps (and calls when op[4] is set) when the cursor actor's info effectFlags equals op[2..3] |
| `script_op_4243C0_40` | `script_op_call_if_effect_counter` | function | game/game_3A63C0 | read40 | calls by op[0..1] when the cursor actor's info effectCounter equals op[2] (handbook 631) |
| `script_op_4243C0_41` | `script_op_effect_damage` | function | game/game_3A63C0 | read40 | sets bit 0 of D_004FE120 and D_004FE112 to the cursor actor's effectAmount capped at its hp |
| `script_op_4243C0_43` | `script_op_jump_if_cursor_cell_free` | function | game/game_3A63C0 | read40 | jumps by op[0..1] when the cursor cell has flag 0x40 and no live actor stands on it, else by op[2..3] |
| `script_op_4243C0_44` | `script_op_call_if_defeats_any` | function | game/game_3A63C0 | read40 | calls by op[0..1] when battle_effect_defeats_any holds for actor 0xFE and D_004933B0 (handbook 661) |
| `script_op_4243C0_45` | `script_op_jump_if_card_type` | function | game/game_3A63C0 | read40 | jumps when the type (op[0] 0) or value of actor op[1]'s card record equals op[2] |
| `script_op_4243C0_46` | `script_op_jump_if_target_enemy_cell` | function | game/game_3A63C0 | read40 | jumps by op[0..1] when func_00328830 holds and g_selected_actor is another owner's, not card 0x115, on a flag-0x40 cell ... |
| `script_op_4243C0_47` | `script_op_jump_unless_list_player` | function | game/game_3A63C0 | read40 | func_0039A3E0 fills D_004933B0 for actor 0xFE while menu.unk12 is below 2; jumps when that is not done or the list is ... |
| `script_op_4243C0_48` | `script_op_save_attacker_side` | function | game/game_3A63C0 | read40 | D_00503230.savedAttacker = actor op[0], savedTarget = the first actor of the side its owner and card value pick |
| `script_op_4243C0_49` | `script_op_set_attacker_card_value` | function | game/game_3A63C0 | read40 | g_attack.attacker = actor op[0]; card value 6 also sets the target and the damage D_004FE112 (handbook 712) |
| `script_op_4243C0_50` | `script_op_jump_unless_cursor_solid` | function | game/game_3A63C0 | read40 | skips op[0..1] when board_cell_solid_at holds for the cursor cell, else jumps by it |
| `script_op_4243C0_51` | `script_op_hit_area_set` | function | game/game_3A63C0 | read40 | operand non-zero: replaces D_005055C0 with a new hit_area_init(1, 2, 8, 9) object; zero: deletes it (func_003A5010) |
| `script_op_4243C0_52` | `script_op_hit_area_test_current` | function | game/game_3A63C0 | read40 | func_003A5060 tests the current actor's cell against D_005055C0 after sound 0x9030085, a sound when it hits |
| `func_003AA800` | `script_op_hit_area_set_value` | function | game/game_3A63C0 | read40 | entry 53 of jtbl_004243C0; stores op[1..2] in the u16 op[0] at 0x08 of D_005055C0 |
| `script_op_4243C0_55` | `script_op_board_grid1_build` | function | game/game_3A63C0 | read40 | creates g_board->grids[1] (func_00360E80, board_grid_resize) the size of grid 0 with its 0x604 cells as 0xA14 |
| `script_op_4243C0_57` | `script_op_actors_mask_bad_cell` | function | game/game_3A63C0 | read40 | sets bit i of g_actor_set.mask for each live actor whose cell func_00366360 rejects |
| `script_op_4243C0_58` | `script_op_side_tile_effects` | function | game/game_3A63C0 | read40 | func_0039AEE0(actor, -1) for a side's live actors on tiles 0x820/0x826/0x82D, then sound 0xA601 (handbook 637) |
| `script_op_4243C0_62` | `script_op_board_cells_from_grid1` | function | game/game_3A63C0 | read40 | cells of grid 1 with the D_00424580 id picked by op[0]'s low nibble set the board cell's id (0x303 with the high nibble) |
| `script_op_4243C0_63` | `script_op_board_tiles_32B_set` | function | game/game_3A63C0 | read40 | grid 0's 0x32B (op[0] set) or 0x32C cells set the board cell's id to that id or to op[1..2] |
| `script_op_4243C0_64` | `script_op_list_actor_load_card` | function | game/game_3A63C0 | read40 | the list actor gets owner, level and card from g_battle_state.cards[slot]; adds the board objects refC0/refB8 to g_scene |
| `script_op_4243C0_65` | `script_op_board_overlays_remove` | function | game/game_3A63C0 | read40 | board_set_flags 0x100000 off, removes refC0/refB8 from g_scene (scene_attrset_remove_node kind 9) and clears them |
| `script_op_4243C0_66` | `script_op_board_rect_block` | function | game/game_3A63C0 | read40 | sets or clears bits.blocked of every board cell in the rectangle op[0..3] by op[4] |
| `D_00424580` | `g_cell_id_choices` | data | data_416C18 | read40 | the 8 cell ids script_op_4243C0_62 picks by an operand nibble |
| `UnkCellIds` | `CellIdChoices` | type | - | read40 | type of D_00424580, eight u16 cell ids |
| `UnkScale3A6` | `EntryScale` | type | - | read40 | the x/y/z/w scale script_op_4243C0_6 passes to func_002B12F0 |
| `script_op_4243C0_7` | `script_op_slot_entry_alpha` | function | game/game_3A63C0 | read40 | two func_0033A190 calls (the alpha setter of board_set_alpha) on stage entry op[0] (0xFF: g_board_markers), values from ... |
| `script_op_4243C0_12` | `script_op_board_highlight_fade_out` | function | game/game_3A63C0 | read40 | step 0 lowers g_board 0xF4 by 32 * g_frame_time to 0; step 1 board_set_flags(0x4C, 0) and board_highlight_clear |
| `script_op_4243C0_11` | `script_op_board_highlight_fade_in` | function | game/game_3A63C0 | read40 | step 0 board_set_flags 0x40, board_cells_keep_flags 0xF9FF, rebuilds and shows the highlight; step 1 raises g_board ... |
| `script_op_4243C0_26` | `script_op_slot_entry_depth_reset` | function | game/game_3A63C0 | read40 | func_002AE8B0(entry, 0) on stage entry slot op[0]: scene_node_set_depth_off with 0 removes every igDepthStateAttr |
| `func_003239B0` | `effect_build_geometry` | function | game/game_3239B0 | read42 | igGeometry and igAttrSet with a blend function, vertices written through vtxwriter_lock; kept at UnkEffect 0x14 |
| `func_00323F90` | `effect_delete` | function | game/game_3239B0 | read42 | unhangs 0x14 from g_scene's group, releases 0x0C/0x10/0x14, frees on flags > 0; read2 ruling |
| `func_003240D0` | `effect_update` | function | game/game_3239B0 | read42 | run by func_00324920 on each effect with flags bit 0; reads g_frame_time (body not read in detail) |
| `func_003247E0` | `effect_list_clear` | function | game/game_3239B0 | read42 | memset 0x44 bytes: the value at 0 and the 16 slots; game_systems_create |
| `func_003247F0` | `effect_list_remove_slot` | function | game/game_3239B0 | read42 | deletes slot index, or all 16 when index < 0 (effect_delete) |
| `func_00324890` | `effect_list_remove_id` | function | game/game_3239B0 | read42 | deletes every effect whose id (0x4030) is id; stage_entry_remove |
| `func_00324920` | `effect_list_update` | function | game/game_3239B0 | read42 | effect_update on each effect with flags bit 0 |
| `func_00324DA0` | `effect_list_set_entry` | function | game/game_3239B0 | read42 | visits the entry's scene list with func_00324990, sets 0x402C of its effects (existing comment) |
| `func_00324E50` | `effect_list_show` | function | game/game_3239B0 | read42 | shows or hides the effects with this id (existing comment) |
| `func_00324F70` | `effect_list_set_value` | function | game/game_3239B0 | read42 | sets 0x401C/0x4020 of the effects with this id and their flags bit 1 (existing comment) |
| `func_00324FF0` | `int_list_pair_init` | function | game/game_3239B0 | read42 | two __ct__7IntListFv at +0 and +8; actor_make_lists (UnkLists337) |
| `func_00325020` | `int_list_pair_delete` | function | game/game_3239B0 | read42 | the two __dt__7IntListFv, frees on flags > 0; read2 ruling |
| `func_003250C0` | `stage_light_make_attrs` | function | game/game_3239B0 | read42 | new igLightAttr (black ambient/specular, direction -D_00437308) and an enabled igLightStateAttr on it |
| `func_00325230` | `stage_light_init` | function | game/game_3239B0 | read42 | stage_light_make_attrs, then diffuse (r, g, b, 1) at once; returns the light; read2 ruling |
| `func_003252B0` | `stage_light_init_shared` | function | game/game_3239B0 | read42 | takes a given igLightAttr/igLightStateAttr with flag 4 (not owned), type from the attr, diffuse copied from it |
| `func_00325340` | `stage_light_delete` | function | game/game_3239B0 | read42 | releases the references (the attributes only when owned, flag 4 clear), frees on flags > 0; read2 ruling |
| `func_003254E0` | `stage_light_set_type` | function | game/game_3239B0 | read42 | type 0 or 1 into igLightAttr _lightType and Light 0x24 |
| `func_00325530` | `stage_light_off_state` | function | game/game_3239B0 | read42 | makes once a second, disabled igLightStateAttr on the light's attr (0x40) and returns it; scene_lighting_off |
| `func_003255E0` | `stage_light_set_color_rgb` | function | game/game_3239B0 | read42 | three colour bytes / 255 to stage_light_set_color; script_op_light_set_color |
| `func_003256E0` | `stage_light_set_color` | function | game/game_3239B0 | read42 | diffuse to the colour, at once (time 0) or as an anim_start value of type 0xB over time |
| `func_003257C0` | `stage_light_set_direction` | function | game/game_3239B0 | read42 | igLightAttr setDirection, flags bit 31; script_op_light_direction |
| `func_00325810` | `stage_light_update` | function | game/game_3239B0 | read42 | pushes diffuse and ambient to the igLightAttr while flagged, clears the flags when its animation ends |
| `func_00325940` | `stage_light_aim` | function | game/game_3239B0 | read42 | setDirection, (-1, -1, -1) when x + y + z is 0; no flag change (only on a new light) |
| `func_00325CF0` | `stage_lights_find_free` | function | game/game_3239B0 | read42 | first empty slot of the 64, or -1 |
| `func_00325D30` | `stage_lights_set` | function | game/game_3239B0 | read42 | creates light index (stage_light_init) or sets its direction and colour; proposed setLightSlot agrees, project style |
| `func_003260A0` | `stage_lights_set_shared` | function | game/game_3239B0 | read42 | puts a stage_light_init_shared light on given attributes in slot index; actor_scene_add_light_enables |
| `func_00326140` | `stage_lights_remove` | function | game/game_3239B0 | read42 | deletes light index (never slot 0), returns 1; script_op_light_remove, board_clear |
| `func_003261A0` | `stage_lights_update` | function | game/game_3239B0 | read42 | stage_light_update on each light; game_frame |
| `func_00326690` | `stage_light_get_transform` | function | game/game_3239B0 | read42 | returns a counted copy of the light's igRef at 0x2C |
| `func_003266C0` | `stage_lights_release_root` | function | game/game_3239B0 | read42 | sets the set's references at 0x204 and 0x20C to NULL |
| `func_00326750` | `stage_lights_enable_layer` | function | game/game_3239B0 | read42 | enables the state attribute of each active light whose mask has bit layer |
| `func_00326800` | `stage_lights_attach_node` | function | game/game_3239B0 | read42 | appends node under the light state set and returns the root above it (as fogset_attach_node) |
| `func_00326840` | `stage_lights_detach_node` | function | game/game_3239B0 | read42 | removes node from the light state set again (as fogset_detach_node) |
| `func_00326970` | `battle_attack_states_reset` | function | game/game_3239B0 | read42 | clears g_attack's attacker and target states (0x1C each, 0x1A -1) and three flags; script_op_attack_setup |
| `func_00326A50` | `battle_attack_face_actors` | function | game/game_3239B0 | read42 | turns attacker and target to face each other, and actor code 0x1D like the attacker; script_op_attack_face_actors |
| `func_00326BD0` | `cell_pos_from_world` | function | game/game_3239B0 | read42 | cell (x / 10, z / 10) through cell_pos_set |
| `func_00326C60` | `cell_pos_set` | function | game/game_3239B0 | read42 | stores cell x, z and the board cell's height; proposed setCell agrees, project style |
| `func_00326CB0` | `board_cell_index` | function | game/game_3239B0 | read42 | x + z * w on the current grid, -1 outside; proposed cellIndex agrees, project style |
| `func_00326D20` | `board_marker_move_to_cell` | function | game/game_3239B0 | read42 | marker cell and height, world position at the cell centre 0.4 above it |
| `func_00326DF0` | `board_marker_reset` | function | game/game_3239B0 | read42 | clears the 0x80-byte marker, both ids 0xFFFF; game_init |
| `func_00326E30` | `board_marker_set_mode` | function | game/game_3239B0 | read42 | mode 1 snaps the marker to its cell's height and sets flag bit 0; other modes clear flag bits |
| `func_00328E70` | `board_cell_under` | function | game/game_3239B0 | read42 | the board cell under pos (pos / 10, rows grids[gridIndex]->w wide) |
| `func_0032A620` | `actor_restore_pose` | function | game/game_3239B0 | read42 | copies the saved pose back to cur and puts the entry there (func_0032A6F0) |
| `func_0032A6F0` | `actor_place` | function | game/game_3239B0 | read42 | turns and moves the actor's stage entry, copies its pose to cur with the scale from info 0x12 / 100 |
| `func_0032A880` | `actor_id_table` | function | game/game_3239B0 | read42 | the actor's id table kind 0-4 (ids0..ids4), NULL otherwise; actor_effect_add's tables |
| `D_00486520` | `g_effect_list` | data | data_46E620 | read42 | the effects list (EffectList: the current stage entry, 16 UnkEffect slots); freed by scene_objects_delete |
| `UnkEffectList` | `EffectList` | type | - | read42 | D_00486520: the stage entry at 0 and 16 UnkEffect slots |
| `UnkMarker` | `BoardMarker` | type | - | read42 | g_board_markers (0x80 bytes): four stage entries, cell at 0x10, world position at 0x30 |
| `UnkCellPos` | `CellPos` | type | - | read42 | cell x, z and its height (cell_pos_set) |
| `func_00328830` | `board_cursor_hit_test` | function | game/game_3239B0 | read42 | actor footprint under g_cursor_cell_x/y (1-5) or a g_hit_areas item (6), else 0; handbook 7.4 |
| `func_00328EF0` | `board_marker_move_entries` | function | game/game_3239B0 | read42 | xform_move_to on marker entry index, or all four when index < 0 |
| `func_0032B020` | `actor_clip_release` | function | game/game_3239B0 | read42 | actor_effect_remove, actor_clip_slot_clear and stage_entry_stop_chain on the slot's ids; script_op_actor_clip_release |
| `func_00324990` | `effect_list_add_node` | function | game/game_3239B0 | read42 | node_visit_tree callback of func_00324DA0: makes an effect (0x403C bytes) for a scene node with a name prefix, id = ... |
| `func_00326210` | `stage_lights_build_scene` | function | game/game_3239B0 | read42 | m2c: fills the active list, new igLightSet, igLightStateSet (0x20C) and root (0x204) holding the lights and their ... |
| `func_0032A8F0` | `actor_clip_load_step` | function | game/game_3239B0 | read42 | called until below 0 with a clip file's data (script_op_actor_clip_load); actor_clip_slot_set, stage_entry_create_parts |
| `func_0032ACF0` | `script_file_load_step` | function | game/game_3239B0 | read42 | called until below 0 by script_op_script_file_run with the script file's data; stage_entry_create_parts ... |
| `func_002E91B0` | `script_op_nop_4158F0_249` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 249 of g_script_ops, called by ... |
| `func_002E91C0` | `script_op_nop_4158F0_250` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 250 of g_script_ops, called by ... |
| `func_0034D5E0` | `script_op_nop_417200_42` | function | game/game_34A070 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 42 of g_battle_screen_ops, called by ... |
| `func_0034D5F0` | `script_op_nop_417200_43` | function | game/game_34A070 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 43 of g_battle_screen_ops, called by ... |
| `func_0034DD30` | `script_op_nop_417200_50` | function | game/game_34A070 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 50 of g_battle_screen_ops, called by ... |
| `func_0034F100` | `script_op_nop_417200_55` | function | game/game_34A070 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 55 of g_battle_screen_ops, called by ... |
| `func_0034F7A0` | `script_op_nop_417200_59` | function | game/game_34A070 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 59 of g_battle_screen_ops, called by ... |
| `func_0034F840` | `script_op_nop_417200_63` | function | game/game_34A070 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 63 of g_battle_screen_ops, called by ... |
| `func_003569E0` | `script_op_nop_417200_108` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 108 of g_battle_screen_ops, called ... |
| `func_00357120` | `script_op_nop_417200_111` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 111 of g_battle_screen_ops, called ... |
| `func_00357A40` | `script_op_nop_417200_116` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 116 of g_battle_screen_ops, called ... |
| `func_00357FC0` | `script_op_nop_417200_122` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 122 of g_battle_screen_ops, called ... |
| `func_00357FD0` | `script_op_nop_417200_123` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 123 of g_battle_screen_ops, called ... |
| `func_00357FE0` | `script_op_nop_417200_124` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 124 of g_battle_screen_ops, called ... |
| `func_00357FF0` | `script_op_nop_417200_125` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 125 of g_battle_screen_ops, called ... |
| `func_003598C0` | `script_op_nop_417200_136` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 136 of g_battle_screen_ops, called ... |
| `func_003598D0` | `script_op_nop_417200_137` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 137 of g_battle_screen_ops, called ... |
| `func_003598E0` | `script_op_nop_417200_138` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 138 of g_battle_screen_ops, called ... |
| `func_003598F0` | `script_op_nop_417200_139` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 139 of g_battle_screen_ops, called ... |
| `func_00359900` | `script_op_nop_417200_140` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 140 of g_battle_screen_ops, called ... |
| `func_00359910` | `script_op_nop_417200_141` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 141 of g_battle_screen_ops, called ... |
| `func_00359920` | `script_op_nop_417200_142` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 142 of g_battle_screen_ops, called ... |
| `func_00359930` | `script_op_nop_417200_143` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 143 of g_battle_screen_ops, called ... |
| `func_0035A240` | `script_op_nop_417200_149` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 149 of g_battle_screen_ops, called ... |
| `func_0035A250` | `script_op_nop_417200_150` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 150 of g_battle_screen_ops, called ... |
| `func_0035A260` | `script_op_nop_417200_151` | function | game/game_353BD0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 151 of g_battle_screen_ops, called ... |
| `func_0035A580` | `script_op_nop_417200_154` | function | game/game_35A270 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 154 of g_battle_screen_ops, called ... |
| `func_0035A590` | `script_op_nop_417200_155` | function | game/game_35A270 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 155 of g_battle_screen_ops, called ... |
| `func_0035A5A0` | `script_op_nop_417200_156` | function | game/game_35A270 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 156 of g_battle_screen_ops, called ... |
| `func_0035A5B0` | `script_op_nop_417200_157` | function | game/game_35A270 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 157 of g_battle_screen_ops, called ... |
| `func_0035A5C0` | `script_op_nop_417200_158` | function | game/game_35A270 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 158 of g_battle_screen_ops, called ... |
| `func_0035A5D0` | `script_op_nop_417200_159` | function | game/game_35A270 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 159 of g_battle_screen_ops, called ... |
| `script_op_415180_18` | `script_op_nop_415180_18` | function | game/game_2B7750 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 2 operand bytes; entry 18 of jtbl_00415180, called by ... |
| `script_op_415180_19` | `script_op_nop_415180_19` | function | game/game_2B7750 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 19 of jtbl_00415180, called by ... |
| `script_op_415180_25` | `script_op_stall_415180_25` | function | game/game_2B7750 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 25 of jtbl_00415180, called by ... |
| `script_op_4151F0_15` | `script_op_nop_4151F0_15` | function | game/game_2B7750 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 15 of jtbl_004151F0, called by ... |
| `script_op_4151F0_5` | `script_op_nop_4151F0_5` | function | game/game_2B7750 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 5 of jtbl_004151F0, called by ... |
| `script_op_4151F0_6` | `script_op_nop_4151F0_6` | function | game/game_2B7750 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 6 of jtbl_004151F0, called by ... |
| `script_op_415250_18` | `script_op_nop_415250_18` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 4 operand bytes; entry 18 of D_00415250, called by ... |
| `script_op_415250_23` | `script_op_nop_415250_23` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 23 of D_00415250, called by ... |
| `script_op_415250_30` | `script_op_nop_415250_30` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 30 of D_00415250, called by ... |
| `script_op_415250_31` | `script_op_nop_415250_31` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 31 of D_00415250, called by ... |
| `script_op_415250_5` | `script_op_nop_415250_5` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 5 of D_00415250, called by ... |
| `script_op_415250_6` | `script_op_nop_415250_6` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 6 of D_00415250, called by ... |
| `script_op_415250_7` | `script_op_nop_415250_7` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 7 of D_00415250, called by ... |
| `script_op_4152F0_0` | `script_op_nop_4152F0_0` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 0 of jtbl_004152F0, called by ... |
| `script_op_4152F0_1` | `script_op_nop_4152F0_1` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 1 of jtbl_004152F0, called by ... |
| `script_op_4152F0_2` | `script_op_nop_4152F0_2` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 2 of jtbl_004152F0, called by ... |
| `script_op_4152F0_3` | `script_op_nop_4152F0_3` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 3 of jtbl_004152F0, called by ... |
| `script_op_415300_1` | `script_op_nop_415300_1` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 1 of jtbl_00415300, called by ... |
| `script_op_415300_14` | `script_op_nop_415300_14` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 14 of jtbl_00415300, called by ... |
| `script_op_415300_18` | `script_op_nop_415300_18` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 18 of jtbl_00415300, called by ... |
| `script_op_415300_24` | `script_op_nop_415300_24` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 24 of jtbl_00415300, called by ... |
| `script_op_415300_25` | `script_op_nop_415300_25` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 25 of jtbl_00415300, called by ... |
| `script_op_415300_26` | `script_op_nop_415300_26` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 26 of jtbl_00415300, called by ... |
| `script_op_415300_27` | `script_op_nop_415300_27` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 27 of jtbl_00415300, called by ... |
| `script_op_415300_3` | `script_op_nop_415300_3` | function | game/game_2BB7A0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 3 of jtbl_00415300, called by ... |
| `script_op_415300_32` | `script_op_nop_415300_32` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 32 of jtbl_00415300, called by ... |
| `script_op_415300_33` | `script_op_nop_415300_33` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 33 of jtbl_00415300, called by ... |
| `script_op_415410_0` | `script_op_stall_415410_0` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 0 of jtbl_00415410, called by ... |
| `script_op_415410_1` | `script_op_nop_415410_1` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 2 operand bytes; entry 1 of jtbl_00415410, called by ... |
| `script_op_415410_10` | `script_op_nop_415410_10` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 6 operand bytes; entry 10 of jtbl_00415410, called by ... |
| `script_op_415410_11` | `script_op_nop_415410_11` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 13 operand bytes; entry 11 of jtbl_00415410, called by ... |
| `script_op_415410_12` | `script_op_nop_415410_12` | function | game/game_2C3500 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 12 of jtbl_00415410, called by ... |
| `script_op_415410_13` | `script_op_nop_415410_13` | function | game/game_2C3500 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 19 operand bytes; entry 13 of jtbl_00415410, called by ... |
| `script_op_415410_15` | `script_op_nop_415410_15` | function | game/game_2C3500 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 23 operand bytes; entry 15 of jtbl_00415410, called by ... |
| `script_op_415410_16` | `script_op_nop_415410_16` | function | game/game_2C3500 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 16 of jtbl_00415410, called by ... |
| `script_op_415410_17` | `script_op_nop_415410_17` | function | game/game_2C3500 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 17 of jtbl_00415410, called by ... |
| `script_op_415410_18` | `script_op_nop_415410_18` | function | game/game_2C3500 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 18 of jtbl_00415410, called by ... |
| `script_op_415410_19` | `script_op_nop_415410_19` | function | game/game_2C3500 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 19 of jtbl_00415410, called by ... |
| `script_op_415410_2` | `script_op_nop_415410_2` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 2 of jtbl_00415410, called by ... |
| `script_op_415410_20` | `script_op_nop_415410_20` | function | game/game_2C3500 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 20 of jtbl_00415410, called by ... |
| `script_op_415410_3` | `script_op_nop_415410_3` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 2 operand bytes; entry 3 of jtbl_00415410, called by ... |
| `script_op_415410_4` | `script_op_nop_415410_4` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 4 operand bytes; entry 4 of jtbl_00415410, called by ... |
| `script_op_415410_5` | `script_op_nop_415410_5` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 12 operand bytes; entry 5 of jtbl_00415410, called by ... |
| `script_op_415410_9` | `script_op_nop_415410_9` | function | game/game_2BFB00 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 2 operand bytes; entry 9 of jtbl_00415410, called by ... |
| `script_op_415470_16` | `script_op_nop_415470_16` | function | game/game_2C3500 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 16 of D_00415470, called by ... |
| `script_op_415500_10` | `script_op_nop_415500_10` | function | game/game_2C3500 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 10 of jtbl_00415500, called by ... |
| `script_op_415500_5` | `script_op_nop_415500_5` | function | game/game_2C3500 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 5 of jtbl_00415500, called by ... |
| `script_op_415540_0` | `script_op_nop_415540_0` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 0 of jtbl_00415540, called by ... |
| `script_op_415540_13` | `script_op_nop_415540_13` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 13 of jtbl_00415540, called by ... |
| `script_op_415540_14` | `script_op_nop_415540_14` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 14 of jtbl_00415540, called by ... |
| `script_op_415540_15` | `script_op_nop_415540_15` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 15 of jtbl_00415540, called by ... |
| `script_op_415540_18` | `script_op_nop_415540_18` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 18 of jtbl_00415540, called by ... |
| `script_op_415540_21` | `script_op_nop_415540_21` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 21 of jtbl_00415540, called by ... |
| `script_op_415540_22` | `script_op_nop_415540_22` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 22 of jtbl_00415540, called by ... |
| `script_op_415540_24` | `script_op_nop_415540_24` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 24 of jtbl_00415540, called by ... |
| `script_op_415540_35` | `script_op_nop_415540_35` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 5 operand bytes; entry 35 of jtbl_00415540, called by ... |
| `script_op_415540_36` | `script_op_nop_415540_36` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 36 of jtbl_00415540, called by ... |
| `script_op_415540_38` | `script_op_nop_415540_38` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 8 operand bytes; entry 38 of jtbl_00415540, called by ... |
| `script_op_4155F0_10` | `script_op_nop_4155F0_10` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 10 of jtbl_004155F0, called by ... |
| `script_op_4155F0_11` | `script_op_nop_4155F0_11` | function | game/game_2CB350 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 11 of jtbl_004155F0, called by ... |
| `script_op_4155F0_14` | `script_op_stall_4155F0_14` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 14 of jtbl_004155F0, called by ... |
| `script_op_4155F0_19` | `script_op_nop_4155F0_19` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 19 of jtbl_004155F0, called by ... |
| `script_op_4155F0_26` | `script_op_stall_4155F0_26` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 26 of jtbl_004155F0, called by ... |
| `script_op_4155F0_29` | `script_op_nop_4155F0_29` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 29 of jtbl_004155F0, called by ... |
| `script_op_4155F0_33` | `script_op_nop_4155F0_33` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 33 of jtbl_004155F0, called by ... |
| `script_op_4155F0_36` | `script_op_nop_4155F0_36` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 4 operand bytes; entry 36 of jtbl_004155F0, called by ... |
| `script_op_4155F0_37` | `script_op_nop_4155F0_37` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 37 of jtbl_004155F0, called by ... |
| `script_op_4155F0_39` | `script_op_nop_4155F0_39` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 9 operand bytes; entry 39 of jtbl_004155F0, called by ... |
| `script_op_4155F0_41` | `script_op_nop_4155F0_41` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 3 operand bytes; entry 41 of jtbl_004155F0, called by ... |
| `script_op_4155F0_44` | `script_op_nop_4155F0_44` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 44 of jtbl_004155F0, called by ... |
| `script_op_4155F0_47` | `script_op_nop_4155F0_47` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 3 operand bytes; entry 47 of jtbl_004155F0, called by ... |
| `script_op_4155F0_48` | `script_op_nop_4155F0_48` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 2 operand bytes; entry 48 of jtbl_004155F0, called by ... |
| `script_op_4155F0_49` | `script_op_stall_4155F0_49` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 49 of jtbl_004155F0, called by ... |
| `script_op_4155F0_50` | `script_op_nop_4155F0_50` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 2 operand bytes; entry 50 of jtbl_004155F0, called by ... |
| `script_op_4155F0_51` | `script_op_nop_4155F0_51` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 51 of jtbl_004155F0, called by ... |
| `script_op_4155F0_53` | `script_op_nop_4155F0_53` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 53 of jtbl_004155F0, called by ... |
| `script_op_4155F0_56` | `script_op_nop_4155F0_56` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 56 of jtbl_004155F0, called by ... |
| `script_op_4155F0_58` | `script_op_stall_4155F0_58` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 58 of jtbl_004155F0, called by ... |
| `script_op_4155F0_60` | `script_op_nop_4155F0_60` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 60 of jtbl_004155F0, called by ... |
| `script_op_4155F0_61` | `script_op_nop_4155F0_61` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 61 of jtbl_004155F0, called by ... |
| `script_op_4155F0_64` | `script_op_nop_4155F0_64` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 64 of jtbl_004155F0, called by ... |
| `script_op_4155F0_67` | `script_op_nop_4155F0_67` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 67 of jtbl_004155F0, called by ... |
| `script_op_4155F0_68` | `script_op_nop_4155F0_68` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 68 of jtbl_004155F0, called by ... |
| `script_op_4155F0_69` | `script_op_nop_4155F0_69` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 69 of jtbl_004155F0, called by ... |
| `script_op_4155F0_70` | `script_op_nop_4155F0_70` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 70 of jtbl_004155F0, called by ... |
| `script_op_4155F0_71` | `script_op_nop_4155F0_71` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 21 operand bytes; entry 71 of jtbl_004155F0, called by ... |
| `script_op_4155F0_74` | `script_op_nop_4155F0_74` | function | game/game_2CF6A0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 74 of jtbl_004155F0, called by ... |
| `script_op_4155F0_78` | `script_op_nop_4155F0_78` | function | game/game_2D2310 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 78 of jtbl_004155F0, called by ... |
| `script_op_4155F0_80` | `script_op_nop_4155F0_80` | function | game/game_2D2310 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 80 of jtbl_004155F0, called by ... |
| `script_op_415750_10` | `script_op_nop_415750_10` | function | game/game_2D2310 | namefill5 | whole body (asm) returns 129, g_script_pos untouched (skips no operand bytes); entry 10 of jtbl_00415750, called by ... |
| `script_op_415750_11` | `script_op_nop_415750_11` | function | game/game_2D2310 | namefill5 | whole body (asm) returns 129, g_script_pos untouched (skips no operand bytes); entry 11 of jtbl_00415750, called by ... |
| `script_op_415750_12` | `script_op_nop_415750_12` | function | game/game_2D2310 | namefill5 | whole body (asm) returns 129, g_script_pos untouched (skips no operand bytes); entry 12 of jtbl_00415750, called by ... |
| `script_op_415750_13` | `script_op_nop_415750_13` | function | game/game_2D2310 | namefill5 | whole body (asm) returns 129, g_script_pos untouched (skips no operand bytes); entry 13 of jtbl_00415750, called by ... |
| `script_op_415750_9` | `script_op_nop_415750_9` | function | game/game_2D2310 | namefill5 | whole body (asm) returns 129, g_script_pos untouched (skips no operand bytes); entry 9 of jtbl_00415750, called by ... |
| `script_op_4157B0_6` | `script_op_nop_4157B0_6` | function | game/game_2D2310 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 6 operand bytes; entry 6 of jtbl_004157B0, called by ... |
| `script_op_415E10_1` | `script_op_nop_415E10_1` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 1 of jtbl_00415E10, called by ... |
| `script_op_415E10_13` | `script_op_stall_415E10_13` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 13 of jtbl_00415E10, called by ... |
| `script_op_415E10_15` | `script_op_stall_415E10_15` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 15 of jtbl_00415E10, called by ... |
| `script_op_415E10_16` | `script_op_stall_415E10_16` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 16 of jtbl_00415E10, called by ... |
| `script_op_415E10_17` | `script_op_stall_415E10_17` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 17 of jtbl_00415E10, called by ... |
| `script_op_415E10_18` | `script_op_stall_415E10_18` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 18 of jtbl_00415E10, called by ... |
| `script_op_415E10_2` | `script_op_nop_415E10_2` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 2 of jtbl_00415E10, called by ... |
| `script_op_415E10_20` | `script_op_stall_415E10_20` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 20 of jtbl_00415E10, called by ... |
| `script_op_415E10_24` | `script_op_nop_415E10_24` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 2 operand bytes; entry 24 of jtbl_00415E10, called by ... |
| `script_op_415E10_3` | `script_op_stall_415E10_3` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 3 of jtbl_00415E10, called by ... |
| `script_op_415E10_4` | `script_op_nop_415E10_4` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 4 of jtbl_00415E10, called by ... |
| `script_op_415E10_5` | `script_op_nop_415E10_5` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 2 operand bytes; entry 5 of jtbl_00415E10, called by ... |
| `script_op_415E80_19` | `script_op_nop_415E80_19` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 19 of jtbl_00415E80, called by ... |
| `script_op_415ED0_1` | `script_op_nop_415ED0_1` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 1 of D_00415ED0, called by ... |
| `script_op_415ED0_2` | `script_op_nop_415ED0_2` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 2 of D_00415ED0, called by ... |
| `script_op_415F10_1` | `script_op_stall_415F10_1` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 1 of jtbl_00415F10, called by ... |
| `script_op_415F10_17` | `script_op_nop_415F10_17` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 17 of jtbl_00415F10, called by ... |
| `script_op_415F10_19` | `script_op_nop_415F10_19` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 19 of jtbl_00415F10, called by ... |
| `script_op_415F10_2` | `script_op_stall_415F10_2` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 2 of jtbl_00415F10, called by ... |
| `script_op_415F10_3` | `script_op_nop_415F10_3` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 3 of jtbl_00415F10, called by ... |
| `script_op_415F10_4` | `script_op_nop_415F10_4` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 4 of jtbl_00415F10, called by ... |
| `script_op_415F70_1` | `script_op_nop_415F70_1` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 1 of D_00415F70, called by ... |
| `script_op_415F70_2` | `script_op_nop_415F70_2` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 2 of D_00415F70, called by ... |
| `script_op_415F80_9` | `script_op_stall_415F80_9` | function | game/game_2E7D50 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 9 of jtbl_00415F80, called by ... |
| `script_op_416070_28` | `script_op_nop_416070_28` | function | game/game_2F5850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 28 of jtbl_00416070, called by ... |
| `script_op_416070_29` | `script_op_nop_416070_29` | function | game/game_2F5850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 29 of jtbl_00416070, called by ... |
| `script_op_416100_15` | `script_op_nop_416100_15` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 15 of jtbl_00416100, called by ... |
| `script_op_416100_16` | `script_op_nop_416100_16` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 16 of jtbl_00416100, called by ... |
| `script_op_416100_17` | `script_op_nop_416100_17` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 17 of jtbl_00416100, called by ... |
| `script_op_416100_18` | `script_op_nop_416100_18` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 18 of jtbl_00416100, called by ... |
| `script_op_416100_19` | `script_op_nop_416100_19` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 19 of jtbl_00416100, called by ... |
| `script_op_416100_20` | `script_op_nop_416100_20` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 20 of jtbl_00416100, called by ... |
| `script_op_416100_21` | `script_op_nop_416100_21` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 21 of jtbl_00416100, called by ... |
| `script_op_416100_22` | `script_op_nop_416100_22` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 22 of jtbl_00416100, called by ... |
| `script_op_416100_23` | `script_op_nop_416100_23` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 23 of jtbl_00416100, called by ... |
| `script_op_416100_24` | `script_op_nop_416100_24` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 24 of jtbl_00416100, called by ... |
| `script_op_416100_25` | `script_op_nop_416100_25` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 25 of jtbl_00416100, called by ... |
| `script_op_416100_26` | `script_op_nop_416100_26` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 26 of jtbl_00416100, called by ... |
| `script_op_416100_27` | `script_op_nop_416100_27` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 27 of jtbl_00416100, called by ... |
| `script_op_416100_28` | `script_op_nop_416100_28` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 28 of jtbl_00416100, called by ... |
| `script_op_416100_29` | `script_op_nop_416100_29` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 29 of jtbl_00416100, called by ... |
| `script_op_416100_30` | `script_op_nop_416100_30` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 30 of jtbl_00416100, called by ... |
| `script_op_416100_31` | `script_op_nop_416100_31` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 31 of jtbl_00416100, called by ... |
| `script_op_416100_32` | `script_op_nop_416100_32` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 32 of jtbl_00416100, called by ... |
| `script_op_416100_33` | `script_op_nop_416100_33` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 33 of jtbl_00416100, called by ... |
| `script_op_416100_34` | `script_op_nop_416100_34` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 34 of jtbl_00416100, called by ... |
| `script_op_416100_35` | `script_op_nop_416100_35` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 35 of jtbl_00416100, called by ... |
| `script_op_416100_36` | `script_op_nop_416100_36` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 36 of jtbl_00416100, called by ... |
| `script_op_416100_37` | `script_op_nop_416100_37` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 37 of jtbl_00416100, called by ... |
| `script_op_416100_38` | `script_op_nop_416100_38` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 38 of jtbl_00416100, called by ... |
| `script_op_416100_39` | `script_op_nop_416100_39` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 39 of jtbl_00416100, called by ... |
| `script_op_416100_40` | `script_op_nop_416100_40` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 40 of jtbl_00416100, called by ... |
| `script_op_416100_41` | `script_op_nop_416100_41` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 41 of jtbl_00416100, called by ... |
| `script_op_416100_42` | `script_op_nop_416100_42` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 42 of jtbl_00416100, called by ... |
| `script_op_416100_43` | `script_op_nop_416100_43` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 43 of jtbl_00416100, called by ... |
| `script_op_416100_44` | `script_op_nop_416100_44` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 44 of jtbl_00416100, called by ... |
| `script_op_416100_45` | `script_op_nop_416100_45` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 45 of jtbl_00416100, called by ... |
| `script_op_416100_47` | `script_op_nop_416100_47` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 47 of jtbl_00416100, called by ... |
| `script_op_416100_48` | `script_op_nop_416100_48` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 48 of jtbl_00416100, called by ... |
| `script_op_416100_49` | `script_op_nop_416100_49` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 49 of jtbl_00416100, called by ... |
| `script_op_416100_50` | `script_op_nop_416100_50` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 50 of jtbl_00416100, called by ... |
| `script_op_416100_51` | `script_op_nop_416100_51` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 51 of jtbl_00416100, called by ... |
| `script_op_416100_52` | `script_op_nop_416100_52` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 52 of jtbl_00416100, called by ... |
| `script_op_416100_53` | `script_op_nop_416100_53` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 53 of jtbl_00416100, called by ... |
| `script_op_416100_54` | `script_op_nop_416100_54` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 54 of jtbl_00416100, called by ... |
| `script_op_416100_55` | `script_op_nop_416100_55` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 55 of jtbl_00416100, called by ... |
| `script_op_416100_56` | `script_op_nop_416100_56` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 56 of jtbl_00416100, called by ... |
| `script_op_416100_57` | `script_op_nop_416100_57` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 57 of jtbl_00416100, called by ... |
| `script_op_416100_58` | `script_op_nop_416100_58` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 58 of jtbl_00416100, called by ... |
| `script_op_416100_59` | `script_op_nop_416100_59` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 59 of jtbl_00416100, called by ... |
| `script_op_416100_60` | `script_op_nop_416100_60` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 60 of jtbl_00416100, called by ... |
| `script_op_416100_61` | `script_op_nop_416100_61` | function | game/game_2F8650 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 61 of jtbl_00416100, called by ... |
| `script_op_416100_63` | `script_op_nop_416100_63` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 63 of jtbl_00416100, called by ... |
| `script_op_416200_10` | `script_op_nop_416200_10` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 10 of jtbl_00416200, called by ... |
| `script_op_416200_11` | `script_op_nop_416200_11` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 11 of jtbl_00416200, called by ... |
| `script_op_416200_12` | `script_op_nop_416200_12` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 12 of jtbl_00416200, called by ... |
| `script_op_416200_13` | `script_op_nop_416200_13` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 13 of jtbl_00416200, called by ... |
| `script_op_416200_15` | `script_op_nop_416200_15` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 15 of jtbl_00416200, called by ... |
| `script_op_416200_9` | `script_op_nop_416200_9` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 9 of jtbl_00416200, called by ... |
| `script_op_416280_11` | `script_op_nop_416280_11` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 11 of jtbl_00416280, called by ... |
| `script_op_416280_12` | `script_op_nop_416280_12` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 12 of jtbl_00416280, called by ... |
| `script_op_416280_13` | `script_op_nop_416280_13` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 13 of jtbl_00416280, called by ... |
| `script_op_416280_14` | `script_op_nop_416280_14` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 14 of jtbl_00416280, called by ... |
| `script_op_416280_15` | `script_op_nop_416280_15` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 15 of jtbl_00416280, called by ... |
| `script_op_416280_4` | `script_op_nop_416280_4` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 4 of jtbl_00416280, called by ... |
| `script_op_416280_5` | `script_op_nop_416280_5` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 5 of jtbl_00416280, called by ... |
| `script_op_416280_6` | `script_op_nop_416280_6` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 6 of jtbl_00416280, called by ... |
| `script_op_416280_7` | `script_op_nop_416280_7` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 7 of jtbl_00416280, called by ... |
| `script_op_4162D0_13` | `script_op_nop_4162D0_13` | function | game/game_2FC0B0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 5 operand bytes; entry 13 of jtbl_004162D0, called by ... |
| `script_op_4162D0_18` | `script_op_nop_4162D0_18` | function | game/game_2FC0B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 18 of jtbl_004162D0, called by ... |
| `script_op_4162D0_21` | `script_op_nop_4162D0_21` | function | game/game_2FC0B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 21 of jtbl_004162D0, called by ... |
| `script_op_4162D0_3` | `script_op_nop_4162D0_3` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 3 of jtbl_004162D0, called by ... |
| `script_op_4162D0_4` | `script_op_nop_4162D0_4` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 9 operand bytes; entry 4 of jtbl_004162D0, called by ... |
| `script_op_4162D0_5` | `script_op_nop_4162D0_5` | function | game/game_2F9AF0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 7 operand bytes; entry 5 of jtbl_004162D0, called by ... |
| `script_op_4171B0_0` | `script_op_nop_4171B0_0` | function | game/game_378090 | namefill5 | whole body (asm) returns 129, g_script_pos untouched (skips no operand bytes); entry 0 of jtbl_004171B0, called by ... |
| `script_op_4171B0_17` | `script_op_nop_4171B0_17` | function | game/game_378090 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 17 of jtbl_004171B0, called by ... |
| `script_op_4171B0_18` | `script_op_nop_4171B0_18` | function | game/game_378090 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 18 of jtbl_004171B0, called by ... |
| `script_op_4174A0_44` | `script_op_nop_4174A0_44` | function | game/game_37E970 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 44 of jtbl_004174A0, called by ... |
| `script_op_4174A0_45` | `script_op_nop_4174A0_45` | function | game/game_37E970 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 45 of jtbl_004174A0, called by ... |
| `script_op_4174A0_46` | `script_op_nop_4174A0_46` | function | game/game_37E970 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 46 of jtbl_004174A0, called by ... |
| `script_op_4174A0_47` | `script_op_nop_4174A0_47` | function | game/game_37E970 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 47 of jtbl_004174A0, called by ... |
| `script_op_424320_0` | `script_op_nop_424320_0` | function | game/game_39B9F0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 0 of jtbl_00424320, called by ... |
| `script_op_424320_10` | `script_op_nop_424320_10` | function | game/game_39B9F0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 10 of jtbl_00424320, called by ... |
| `script_op_424320_11` | `script_op_nop_424320_11` | function | game/game_39B9F0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 11 of jtbl_00424320, called by ... |
| `script_op_424320_12` | `script_op_nop_424320_12` | function | game/game_39B9F0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 12 of jtbl_00424320, called by ... |
| `script_op_424320_13` | `script_op_nop_424320_13` | function | game/game_39B9F0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 13 of jtbl_00424320, called by ... |
| `script_op_424320_16` | `script_op_nop_424320_16` | function | game/game_39B9F0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 16 of jtbl_00424320, called by ... |
| `script_op_424320_18` | `script_op_nop_424320_18` | function | game/game_39B9F0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 18 of jtbl_00424320, called by ... |
| `script_op_424320_24` | `script_op_nop_424320_24` | function | game/game_39B9F0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 24 of jtbl_00424320, called by ... |
| `script_op_424320_3` | `script_op_nop_424320_3` | function | game/game_39B9F0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 3 of jtbl_00424320, called by ... |
| `script_op_424320_4` | `script_op_nop_424320_4` | function | game/game_39B9F0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 4 of jtbl_00424320, called by ... |
| `script_op_424320_7` | `script_op_nop_424320_7` | function | game/game_39B9F0 | namefill5 | whole body (asm) returns 129, g_script_pos untouched (skips no operand bytes); entry 7 of jtbl_00424320, called by ... |
| `script_op_4243C0_69` | `script_op_nop_4243C0_69` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 69 of jtbl_004243C0, called by ... |
| `script_op_4243C0_70` | `script_op_nop_4243C0_70` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 70 of jtbl_004243C0, called by ... |
| `script_op_4243C0_71` | `script_op_nop_4243C0_71` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 71 of jtbl_004243C0, called by ... |
| `script_op_4243C0_79` | `script_op_nop_4243C0_79` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 79 of jtbl_004243C0, called by ... |
| `script_op_424590_10` | `script_op_nop_424590_10` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 10 of jtbl_00424590, called by ... |
| `script_op_424590_11` | `script_op_nop_424590_11` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 11 of jtbl_00424590, called by ... |
| `script_op_424590_12` | `script_op_nop_424590_12` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 12 of jtbl_00424590, called by ... |
| `script_op_424590_13` | `script_op_nop_424590_13` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 13 of jtbl_00424590, called by ... |
| `script_op_424590_14` | `script_op_nop_424590_14` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 14 of jtbl_00424590, called by ... |
| `script_op_424590_15` | `script_op_nop_424590_15` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 15 of jtbl_00424590, called by ... |
| `script_op_424590_16` | `script_op_nop_424590_16` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 16 of jtbl_00424590, called by ... |
| `script_op_424590_17` | `script_op_nop_424590_17` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 17 of jtbl_00424590, called by ... |
| `script_op_424590_18` | `script_op_nop_424590_18` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 18 of jtbl_00424590, called by ... |
| `script_op_424590_19` | `script_op_nop_424590_19` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 19 of jtbl_00424590, called by ... |
| `script_op_424590_20` | `script_op_nop_424590_20` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 20 of jtbl_00424590, called by ... |
| `script_op_424590_8` | `script_op_nop_424590_8` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 8 of jtbl_00424590, called by ... |
| `script_op_424590_9` | `script_op_nop_424590_9` | function | game/game_3AC190 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 9 of jtbl_00424590, called by ... |
| `script_op_4410D0_100` | `script_op_nop_4410D0_100` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 100 of jtbl_004410D0, called by ... |
| `script_op_4410D0_101` | `script_op_nop_4410D0_101` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 101 of jtbl_004410D0, called by ... |
| `script_op_4410D0_107` | `script_op_nop_4410D0_107` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 107 of jtbl_004410D0, called by ... |
| `script_op_4410D0_108` | `script_op_nop_4410D0_108` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 2 operand bytes; entry 108 of jtbl_004410D0, called by ... |
| `script_op_4410D0_109` | `script_op_nop_4410D0_109` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 3 operand bytes; entry 109 of jtbl_004410D0, called by ... |
| `script_op_4410D0_111` | `script_op_nop_4410D0_111` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 111 of jtbl_004410D0, called by ... |
| `script_op_4410D0_112` | `script_op_nop_4410D0_112` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 112 of jtbl_004410D0, called by ... |
| `script_op_4410D0_113` | `script_op_nop_4410D0_113` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 4 operand bytes; entry 113 of jtbl_004410D0, called by ... |
| `script_op_4410D0_114` | `script_op_nop_4410D0_114` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 114 of jtbl_004410D0, called by ... |
| `script_op_4410D0_115` | `script_op_nop_4410D0_115` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 115 of jtbl_004410D0, called by ... |
| `script_op_4410D0_116` | `script_op_nop_4410D0_116` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 2 operand bytes; entry 116 of jtbl_004410D0, called by ... |
| `script_op_4410D0_12` | `script_op_nop_4410D0_12` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 12 of jtbl_004410D0, called by ... |
| `script_op_4410D0_120` | `script_op_nop_4410D0_120` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 120 of jtbl_004410D0, called by ... |
| `script_op_4410D0_121` | `script_op_nop_4410D0_121` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 121 of jtbl_004410D0, called by ... |
| `script_op_4410D0_122` | `script_op_nop_4410D0_122` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 122 of jtbl_004410D0, called by ... |
| `script_op_4410D0_123` | `script_op_nop_4410D0_123` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 123 of jtbl_004410D0, called by ... |
| `script_op_4410D0_124` | `script_op_nop_4410D0_124` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 124 of jtbl_004410D0, called by ... |
| `script_op_4410D0_125` | `script_op_nop_4410D0_125` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 125 of jtbl_004410D0, called by ... |
| `script_op_4410D0_126` | `script_op_nop_4410D0_126` | function | game/game_2E2C60 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 126 of jtbl_004410D0, called by ... |
| `script_op_4410D0_16` | `script_op_nop_4410D0_16` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 16 of jtbl_004410D0, called by ... |
| `script_op_4410D0_17` | `script_op_nop_4410D0_17` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 17 of jtbl_004410D0, called by ... |
| `script_op_4410D0_18` | `script_op_nop_4410D0_18` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 18 of jtbl_004410D0, called by ... |
| `script_op_4410D0_28` | `script_op_nop_4410D0_28` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 28 of jtbl_004410D0, called by ... |
| `script_op_4410D0_29` | `script_op_nop_4410D0_29` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 29 of jtbl_004410D0, called by ... |
| `script_op_4410D0_30` | `script_op_stall_4410D0_30` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 30 of jtbl_004410D0, called by ... |
| `script_op_4410D0_36` | `script_op_nop_4410D0_36` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 36 of jtbl_004410D0, called by ... |
| `script_op_4410D0_37` | `script_op_nop_4410D0_37` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 37 of jtbl_004410D0, called by ... |
| `script_op_4410D0_38` | `script_op_nop_4410D0_38` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 38 of jtbl_004410D0, called by ... |
| `script_op_4410D0_40` | `script_op_nop_4410D0_40` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 40 of jtbl_004410D0, called by ... |
| `script_op_4410D0_41` | `script_op_nop_4410D0_41` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 41 of jtbl_004410D0, called by ... |
| `script_op_4410D0_43` | `script_op_nop_4410D0_43` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 43 of jtbl_004410D0, called by ... |
| `script_op_4410D0_44` | `script_op_nop_4410D0_44` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 44 of jtbl_004410D0, called by ... |
| `script_op_4410D0_45` | `script_op_nop_4410D0_45` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 45 of jtbl_004410D0, called by ... |
| `script_op_4410D0_47` | `script_op_nop_4410D0_47` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 47 of jtbl_004410D0, called by ... |
| `script_op_4410D0_48` | `script_op_nop_4410D0_48` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 48 of jtbl_004410D0, called by ... |
| `script_op_4410D0_49` | `script_op_nop_4410D0_49` | function | game/game_2DF9B0 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 6 operand bytes; entry 49 of jtbl_004410D0, called by ... |
| `script_op_4410D0_50` | `script_op_nop_4410D0_50` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 50 of jtbl_004410D0, called by ... |
| `script_op_4410D0_52` | `script_op_nop_4410D0_52` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 52 of jtbl_004410D0, called by ... |
| `script_op_4410D0_53` | `script_op_stall_4410D0_53` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 128, g_script_pos untouched (skips no operand bytes); entry 53 of jtbl_004410D0, called by ... |
| `script_op_4410D0_54` | `script_op_nop_4410D0_54` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 54 of jtbl_004410D0, called by ... |
| `script_op_4410D0_56` | `script_op_nop_4410D0_56` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 56 of jtbl_004410D0, called by ... |
| `script_op_4410D0_60` | `script_op_nop_4410D0_60` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 60 of jtbl_004410D0, called by ... |
| `script_op_4410D0_61` | `script_op_nop_4410D0_61` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 61 of jtbl_004410D0, called by ... |
| `script_op_4410D0_62` | `script_op_nop_4410D0_62` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 62 of jtbl_004410D0, called by ... |
| `script_op_4410D0_63` | `script_op_nop_4410D0_63` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 63 of jtbl_004410D0, called by ... |
| `script_op_4410D0_65` | `script_op_nop_4410D0_65` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 65 of jtbl_004410D0, called by ... |
| `script_op_4410D0_66` | `script_op_nop_4410D0_66` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 66 of jtbl_004410D0, called by ... |
| `script_op_4410D0_67` | `script_op_nop_4410D0_67` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 67 of jtbl_004410D0, called by ... |
| `script_op_4410D0_68` | `script_op_nop_4410D0_68` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 68 of jtbl_004410D0, called by ... |
| `script_op_4410D0_69` | `script_op_nop_4410D0_69` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 69 of jtbl_004410D0, called by ... |
| `script_op_4410D0_70` | `script_op_nop_4410D0_70` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 70 of jtbl_004410D0, called by ... |
| `script_op_4410D0_71` | `script_op_nop_4410D0_71` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 71 of jtbl_004410D0, called by ... |
| `script_op_4410D0_72` | `script_op_nop_4410D0_72` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 72 of jtbl_004410D0, called by ... |
| `script_op_4410D0_73` | `script_op_nop_4410D0_73` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 73 of jtbl_004410D0, called by ... |
| `script_op_4410D0_75` | `script_op_nop_4410D0_75` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 75 of jtbl_004410D0, called by ... |
| `script_op_4410D0_77` | `script_op_nop_4410D0_77` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 77 of jtbl_004410D0, called by ... |
| `script_op_4410D0_79` | `script_op_nop_4410D0_79` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 79 of jtbl_004410D0, called by ... |
| `script_op_4410D0_80` | `script_op_nop_4410D0_80` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 80 of jtbl_004410D0, called by ... |
| `script_op_4410D0_82` | `script_op_nop_4410D0_82` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 82 of jtbl_004410D0, called by ... |
| `script_op_4410D0_83` | `script_op_nop_4410D0_83` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 83 of jtbl_004410D0, called by ... |
| `script_op_4410D0_84` | `script_op_nop_4410D0_84` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 84 of jtbl_004410D0, called by ... |
| `script_op_4410D0_87` | `script_op_nop_4410D0_87` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 87 of jtbl_004410D0, called by ... |
| `script_op_4410D0_88` | `script_op_nop_4410D0_88` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 88 of jtbl_004410D0, called by ... |
| `script_op_4410D0_89` | `script_op_nop_4410D0_89` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 89 of jtbl_004410D0, called by ... |
| `script_op_4410D0_90` | `script_op_nop_4410D0_90` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 90 of jtbl_004410D0, called by ... |
| `script_op_4410D0_91` | `script_op_nop_4410D0_91` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 91 of jtbl_004410D0, called by ... |
| `script_op_4410D0_92` | `script_op_nop_4410D0_92` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 92 of jtbl_004410D0, called by ... |
| `script_op_4410D0_93` | `script_op_nop_4410D0_93` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 93 of jtbl_004410D0, called by ... |
| `script_op_4410D0_96` | `script_op_nop_4410D0_96` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 96 of jtbl_004410D0, called by ... |
| `script_op_4410D0_98` | `script_op_nop_4410D0_98` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 98 of jtbl_004410D0, called by ... |
| `script_op_4410D0_99` | `script_op_nop_4410D0_99` | function | game/game_2E1850 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 99 of jtbl_004410D0, called by ... |
| `script_op_4594B0_4` | `script_op_nop_4594B0_4` | function | game/game_37E970 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 4 of jtbl_004594B0, called by ... |
| `script_op_4594B0_78` | `script_op_nop_4594B0_78` | function | game/game_385700 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 78 of jtbl_004594B0, called by ... |
| `script_op_4594B0_79` | `script_op_nop_4594B0_79` | function | game/game_385700 | namefill5 | whole body (asm) returns 1 after moving g_script_pos past 1 operand byte; entry 79 of jtbl_004594B0, called by ... |
| `script_op_459710_30` | `script_op_nop_459710_30` | function | game/game_38C400 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 30 of jtbl_00459710, called by ... |
| `script_op_459710_31` | `script_op_nop_459710_31` | function | game/game_38C400 | namefill5 | whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 31 of jtbl_00459710, called by ... |
| `func_00137620` | `ig_call_stack_table_set_capacity` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `table->_capacity = capacity;` on igCallStackTable::_capacity (src/alchemy/alchemy_1169E0.c) |
| `func_00137630` | `ig_call_stack_table_set_hash_capacity` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `table->_hashCapacity = hashCapacity;` on igCallStackTable::_hashCapacity (src/alchemy/alchemy_1169E0.c) |
| `func_0013C450` | `ig_directory_set_name` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `directory->_name = name;` on igDirectory::_name (src/alchemy/alchemy_1169E0.c) |
| `func_0013FDF0` | `ig_event_tracker_set_capacity` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `tracker->_capacity = capacity;` on igEventTracker::_capacity (src/alchemy/alchemy_1169E0.c) |
| `func_0013FE00` | `ig_event_tracker_get_count` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `return tracker->_count;` on igEventTracker::_count (src/alchemy/alchemy_1169E0.c) |
| `func_001454D0` | `ig_external_dir_entry_set_directory_name` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `entry->_directoryName = name;` on igExternalDirEntry::_directoryName (src/alchemy/alchemy_1169E0.c) |
| `func_00145E90` | `ig_file_set_file_name` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `file->_fileName = name;` on igFile::_fileName (src/alchemy/alchemy_1169E0.c) |
| `func_0014D260` | `ig_location_table_set_capacity` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `table->_capacity = capacity;` on igLocationTable::_capacity (src/alchemy/alchemy_1169E0.c) |
| `func_0014D270` | `ig_location_table_set_hash_capacity` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `table->_hashCapacity = hashCapacity;` on igLocationTable::_hashCapacity (src/alchemy/alchemy_1169E0.c) |
| `func_0015C570` | `ig_meta_field_set_field_name` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `field->_fieldName = name;` on igMetaField::_fieldName (src/alchemy/alchemy_1169E0.c) |
| `func_0015D9B0` | `ig_meta_object_set_name` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `meta->_name = name;` on igMetaObject::_name (src/alchemy/alchemy_1169E0.c) |
| `func_0015DED0` | `ig_meta_object_get_children` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `return meta->_children;` on igMetaObject::_children (src/alchemy/alchemy_1169E0.c) |
| `func_0015EC00` | `ig_named_object_set_name` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `object->_name = name;` on igNamedObject::_name (src/alchemy/alchemy_1169E0.c) |
| `func_0016C4C0` | `ig_string_table_set_capacity` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `table->_capacity = capacity;` on igStringTable::_capacity (src/alchemy/alchemy_1169E0.c) |
| `func_0016C4D0` | `ig_string_table_set_hash_capacity` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `table->_hashCapacity = capacity;` on igStringTable::_hashCapacity (src/alchemy/alchemy_1169E0.c) |
| `func_0016CE90` | `ig_symbol_table_set_capacity` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `table->_capacity = capacity;` on igSymbolTable::_capacity (src/alchemy/alchemy_1169E0.c) |
| `func_0016CEA0` | `ig_symbol_table_set_hash_capacity` | function | alchemy/alchemy_1169E0 | namefill5 | whole body `table->_hashCapacity = capacity;` on igSymbolTable::_hashCapacity (src/alchemy/alchemy_1169E0.c) |
| `func_001A0350` | `ig_image_set_clut` | function | alchemy/alchemy_1911B0 | namefill5 | whole body `image->_pClut = clut;` on igImage::_pClut (src/alchemy/alchemy_1911B0.c) |
| `func_001AEDA0` | `ig_visual_context_get_driver_data_memory_pool` | function | alchemy/alchemy_1911B0 | namefill5 | whole body `return context->_driverDataMemoryPool;` on igVisualContext::_driverDataMemoryPool ... |
| `func_001AEDB0` | `ig_visual_context_get_vertex_memory_pool` | function | alchemy/alchemy_1911B0 | namefill5 | whole body `return context->_vertexMemoryPool;` on igVisualContext::_vertexMemoryPool (src/alchemy/alchemy_1911B0.c) |
| `func_001AEDC0` | `ig_visual_context_get_internal_memory_pool` | function | alchemy/alchemy_1911B0 | namefill5 | whole body `return context->_internalMemoryPool;` on igVisualContext::_internalMemoryPool (src/alchemy/alchemy_1911B0.c) |
| `func_001AEDD0` | `ig_visual_context_get_image_memory_pool` | function | alchemy/alchemy_1911B0 | namefill5 | whole body `return context->_imageMemoryPool;` on igVisualContext::_imageMemoryPool (src/alchemy/alchemy_1911B0.c) |
| `func_001AEDE0` | `ig_visual_context_get_statistics_memory_pool` | function | alchemy/alchemy_1911B0 | namefill5 | whole body `return context->_statisticsMemoryPool;` on igVisualContext::_statisticsMemoryPool ... |
| `func_001AEDF0` | `ig_visual_context_get_list_memory_pool` | function | alchemy/alchemy_1911B0 | namefill5 | whole body `return context->_listMemoryPool;` on igVisualContext::_listMemoryPool (src/alchemy/alchemy_1911B0.c) |
| `func_001B01B0` | `ig_vertex_array2_get_internal_buffer` | function | alchemy/alchemy_1911B0 | namefill5 | whole body `return array->_internalBuffer;` on igVertexArray2::_internalBuffer (src/alchemy/alchemy_1911B0.c) |
| `func_001B5990` | `ig_psx2_visual_context_set_renderlist_mode` | function | alchemy/alchemy_1911B0 | namefill5 | whole body `context->_renderlistMode = mode;` on igPsx2VisualContext::_renderlistMode (src/alchemy/alchemy_1911B0.c) |
| `func_0021E160` | `ig_geometry_attr_get_index_array` | function | alchemy/alchemy_1DDC30 | namefill5 | whole body `return attr->_indexArray;` on igGeometryAttr::_indexArray (src/alchemy/alchemy_1DDC30.c) |
| `func_002AE540` | `clip_get_wait` | function | game/game_2AB7A0 | namefill5 | whole body `return clip->wait;` on Clip::wait (src/game/game_2AB7A0.c) |
| `func_002F57F0` | `script_op_var` | function | game/game_2E7D50 | namefill5 | dispatcher of D_00416000 (copied to the stack) by g_script_subop, entry 28 of g_script_ops: all 13 handlers read or ... |
| `vfunc58__30igDataPumpFloatLinearInterfaceFl` | `update__30igDataPumpFloatLinearInterfaceFl` | function | alchemy/alchemy_238790 | aread1 | igDataPumpInterface slot 0x58 (time): computes _tmp from the source's two keys around the time ... |
| `vfunc58__30igDataPumpVec3fLinearInterfaceFl` | `update__30igDataPumpVec3fLinearInterfaceFl` | function | alchemy/alchemy_238790 | aread1 | the same slot 0x58 for igVec3f: linear blend of the two keys into _tmp, called through the slot by ... |
| `vfunc58__30igDataPumpVec4fLinearInterfaceFl` | `update__30igDataPumpVec4fLinearInterfaceFl` | function | alchemy/alchemy_238790 | aread1 | the same slot 0x58 for igVec4f: linear blend of the two keys into _tmp, called through the slot by ... |
| `vfunc58__30igDataPumpVec4fBezierInterfaceFl` | `update__30igDataPumpVec4fBezierInterfaceFl` | function | alchemy/alchemy_238790 | aread1 | the same slot 0x58 for igVec4f: cubic Bezier over key i0's four control points into _tmp, called through the slot by ... |
| `vfunc54__30igDataPumpFloatLinearInterfaceFv` | `getValueMetaField__30igDataPumpFloatLinearInterfaceFv` | function | alchemy/alchemy_238790 | aread1 | igDataPumpInterface slot 0x54: whole body returns igDataPumpFloatLinearInterface_k_tmp, the meta-field of _tmp ... |
| `vfunc54__30igDataPumpVec3fLinearInterfaceFv` | `getValueMetaField__30igDataPumpVec3fLinearInterfaceFv` | function | alchemy/alchemy_238790 | aread1 | the same slot 0x54: returns igDataPumpVec3fLinearInterface_k_tmp (the _tmp field) |
| `vfunc54__30igDataPumpVec4fLinearInterfaceFv` | `getValueMetaField__30igDataPumpVec4fLinearInterfaceFv` | function | alchemy/alchemy_238790 | aread1 | the same slot 0x54: returns igDataPumpVec4fLinearInterface_k_tmp (the _tmp field) |
| `vfunc54__30igDataPumpVec4fBezierInterfaceFv` | `getValueMetaField__30igDataPumpVec4fBezierInterfaceFv` | function | alchemy/alchemy_238790 | aread1 | the same slot 0x54: returns igDataPumpVec4fBezierInterface_k_tmp (the _tmp field) |
| `__ct__8UnkSceneFv` | `__ct__5SceneFv` | function | game/game_31DE60 | fold6 | the constructor of Scene (scene.h), allocated with 0x185E4 bytes by game_systems_create |
| `__dt__8UnkSceneFv` | `__dt__5SceneFv` | function | game/game_31DE60 | fold6 | the destructor of Scene (scene.h) |
| `func_003BD880` | `ai_add_effect_moves` | function | game/game_3BC880 | read43 | writes flags-9 moves (0x49, 0xC9-0x3C9 by form) per target of the actor's card effect record; returns the count |
| `func_003BEF40` | `ai_test_area_condition` | function | game/game_3BC880 | read43 | jtbl test (cond & 0x3F, bit 7 negates) on actors inside rect (x0,z0)-(x1,z1); the script_op_ai_find_* handlers' only ... |
| `func_003C52D0` | `ai_rate_damage_effect` | function | game/game_3BC880 | read43 | battle_effect_damage_list over D_004933B0: damage % per target, other side for, own side against; mode picks sum, best ... |
| `func_003C5680` | `ai_rate_heal_effect` | function | game/game_3BC880 | read43 | battle_effect_heal_list over D_004933B0: healing % per target, own side for, other against; mode picks sum, best or ... |
| `func_003C7610` | `ai_decide_queued_order` | function | game/game_3BC880 | read43 | pops the next order at D_005097C0 (g_ai_order_count) and returns 0x8000-0xE000 + move or actor by its kind; returns ... |
| `func_003CC6A0` | `ai_decide_actor_action` | function | game/game_3BC880 | read43 | first stage of script_op_ai_turn: actor + 0x1000/0x2000/0x3000 by the highest of its four scores at 0xDC0, 0xFFFF for ... |
| `func_003CD7E0` | `ai_choose_attack_move` | function | game/game_3BC880 | read43 | script_op_ai_turn's kind 0x1000: returns a move index whose target and cell go to D_005098F0-D_005098F2 |
| `func_003CDF50` | `ai_choose_walk_move` | function | game/game_3BC880 | read43 | script_op_ai_turn's kind 0x2000: returns a move index whose cell goes to D_005098F1/D_005098F2 |
| `func_003D1660` | `ai_choose_effect_targets` | function | game/game_3BC880 | read43 | fills D_004933B0/D_004934D6 and the cell D_004934EF/F0 for the actor's effect, best by ai_rate_*_effect; returns 1 when ... |
| `func_003C7A90` | `ai_decide_target_attack` | function | game/game_3BC880 | read43 | actors with AISettings targetMode 21+: picks the target into byte 5 by mode, returns 0x8000 + the best attack move on ... |
| `func_003C6040` | `ai_decide_retreat_move` | function | game/game_3BC880 | read43 | stage 2: walk-only moves of a side's endangered actors (HP < 71%) near a healer, best by threat drop; returns 0x8000 + ... |
| `func_003CABC0` | `ai_pick_effect_move` | function | game/game_3BC880 | read43 | among func_003BD880's effect moves, the one whose damage-list target is best by mode (0x15A, HP, rank); sets ... |
| `func_003BFC60` | `ai_count_conds_met` | function | game/game_3BC880 | read43 | counts the held conditions of AISettings list 0 or 1 (test bits 0-4 via jtbl_00459C10, bit 7 negates, bit 5 required) ... |
| `func_0038C510` | `battle_exp_level_scale` | function | game/game_38C400 | read44 | value * D_004242F8[level difference clamped to +-8] / 10; script_op_exp_award's experience scale |
| `func_0038C590` | `actor_calc_base_stats` | function | game/game_38C400 | read44 | writes the stats 0x136-0x164 from g_card_data, D_0041AB90 and the level; run on a level+1 copy by ... |
| `func_0038D4C0` | `actor_recalc_stats_mode` | function | game/game_38C400 | read44 | calls func_0038C590(actor, info bit 3 of 0x10) first, then adds D_00421140 bonuses to 0x138-0x168; the mode argument's ... |
| `func_0038D4B0` | `actor_recalc_stats` | function | game/game_38C400 | read44 | whole body func_0038D4C0(actor, 0); actor_set_card's stat refresh |
| `func_0038DF30` | `actor_add_tile_bonus_mode` | function | game/game_38C400 | read44 | adds board_tile_side_bonus terms to the stats 0x13E-0x168 (ten calls); last argument's role open |
| `func_0038DF20` | `actor_add_tile_bonus` | function | game/game_38C400 | read44 | whole body func_0038DF30(actor, a, b, 0) |
| `func_0038FC80` | `actor_add_cell_bonus_at` | function | game/game_38C400 | read44 | adds board_cell_side_value terms for cell (x, z) to the stats 0x13E-0x168 |
| `func_0038FBE0` | `actor_add_cell_bonus` | function | game/game_38C400 | read44 | func_0038FC80 at the actor's own cell (position / 10) |
| `func_003916E0` | `actor_set_acted` | function | game/game_38C400 | read44 | sets info bit 0 of 0x11, which actor_can_act refuses and actors_end_turn / actors_clear_marks clear with 0 ... |
| `func_003937C0` | `actor_card_variant_id` | function | game/game_38C400 | read44 | card id + owner << 9 (+0x800 under 50% HP), leader 0x115 from its player's bytes 0x12/0x13; goes to script register 1 ... |
| `func_00393710` | `actor_card_variant_id_pct` | function | game/game_38C400 | read44 | func_003937C0 with the HP percent passed in |
| `func_00393950` | `actor_element_variant_id` | function | game/game_38C400 | read44 | 0xCC0 + element * 3, +1 under 50% and +2 under 20% HP; goes to script register 1 |
| `func_003938E0` | `actor_element_variant_id_pct` | function | game/game_38C400 | read44 | func_00393950's id with the HP percent passed in (+2 under 50%) |
| `func_00393A40` | `battle_side_items_value` | function | game/game_38C400 | read44 | sums unk158 (the base of actor_card_price) of the side's present, flagged items, each loaded into a stack actor |
| `func_00396470` | `actor_node_pulse_color` | function | game/game_38C400 | read44 | pulses the RGBA word of func_00396770's object with frame counter D_00493374, colour by info state and side |
| `func_00396770` | `node_cluts_mark_dirty` | function | game/game_38C400 | read44 | marks the clut of every texture bound in the node's first attribute list dirty, returns the last one |
| `func_0039A3E0` | `actor_list_foes_on_cells` | function | game/game_38C400 | read44 | lists placed actors of the other side, not card 0x115, on cells with flag 0x40, into list/count |
| `func_0039B000` | `actor_card_price` | function | game/game_38C400 | read44 | unk158 scaled by the card's nibble g_card_data 0x01, at most 999; script_op_shop_toggle_sell's price |
| `func_0039BA60` | `file_entry_check_small` | function | game/game_39B9F0 | read44 | sets flag 0x478 when file table 0x16 entry `index` is at most 0x2800 bytes (file_entry_size) |
| `script_op_424320_1` | `script_op_cells_mark_solid` | function | game/game_39B9F0 | read44 | every cell's byte 0x04 = 3 where board_tile_solid holds, else 0 |
| `script_op_424320_14` | `script_op_cells_mark_all` | function | game/game_39B9F0 | read44 | every cell's byte 0x04 = 3 and flag bit 0 set |
| `script_op_424320_8` | `script_op_items_clear_bit1` | function | game/game_39B9F0 | read44 | clears bit 1 of byte 0 of all 50 battle item records (g_battle_state 0x2D8); returns 0x81 |
| `script_op_424320_15` | `script_op_option_marks_text` | function | game/game_39B9F0 | read44 | rebuilds g_battle_mgr->texts[0] with codes 0x40/8 marking the chosen value of flags 0x404, 0x402 and the numbers at ... |
| `func_0039FAE0` | `battle_mgr_update_turn` | function | game/game_39B9F0 | read44 | per-frame battle_mgr_update step: flag 0x4B4 blink with sound, slides battle object 1, battle_player_timer_update |
| `func_0039FE10` | `battle_side_start_script` | function | game/game_39B9F0 | read44 | starts sub-script slot `sub` for a side through func_0039DE40, removes the side's battle object when none |
| `func_0039DE40` | `battle_pick_side_script` | function | game/game_39B9F0 | read44 | picks the sub-script func_0039FE10 starts (rand_n, func_00395040 strength share, flags); its rule set is not read |
| `func_003A5060` | `hit_grid_test_point` | function | game/game_39B9F0 | read44 | clears the grid's unk30, passes (x, y) to func_003A50D0 when strictly inside its rectangle ... |
| `func_003A5350` | `hit_grid_cell_highlight` | function | game/game_39B9F0 | read44 | highlights or dims the stage entry of grid cell (x, y) with its link and track |
| `script_op_4243C0_3` | `script_op_board_entry_to_actor` | function | game/game_39B9F0 | read44 | moves the stage entry g_board->unkC8 names onto actor op[1] at once |
| `script_op_4243C0_4` | `script_op_marker_clip_show` | function | game/game_39B9F0 | read44 | op[0] set: creates and shows a stage entry for g_board_markers' clip in slot D_004FE970[op[1]]; clear: hides and frees ... |
| `func_00396940` | `actor_refresh_dim` | function | game/game_38C400 | read44 | grey (info bit 2) for an active-side actor actor_can_act refuses, back to white for other live ones; script_op_4157B0_46 |
| `func_003A4EA0` | `hit_area_list_find_key` | function | game/game_39B9F0 | read44 | first index (from 0, no NULL test) of the area of the 64-pointer list whose byte 0x01 is the key, stored through the ... |
| `func_003A4EF0` | `hit_area_list_find_flagged` | function | game/game_39B9F0 | read44 | first area whose cell rectangle (0x10-0x13) holds a board cell with flag 0x10, else -1 |
| `script_op_424320_26` | `script_op_pad_pick_card` | function | game/game_39B9F0 | read44 | buttons 0x10/0x40 step D_00505218 through card ids 0..0x118 on actor D_004FEC70 with actor_set_card, skipping empty ... |
| `script_op_424320_9` | `script_op_pad_edit_element` | function | game/game_39B9F0 | read44 | buttons 0x20/0x80 step the current actor element 0x136 (0..7) into D_004906B9 and reload all cards; 0x10/0x40 the ... |
| `func_0038C420` | `player_char_data_get` | function | game/game_38C400 | read44 | record of D_00417640 for an id a player record keeps at 0x10 (battle_player_timer_update) and D_004242A0 gives ... |
| `D_00417640` | `g_player_char_data` | data | data_416C18 | read44 | 31 records of 14 bytes per player character: element at 0x06 (func_00344260), timer period 0x09 and limits 0x0A ... |
| `UnkCardRec31` | `PlayerCharData` | type | - | read44 | the record of D_00417640 (g_player_char_data), one per player character; same record as UnkLevelRec |
| `UnkLevelRec` | `PlayerCharData` | type | - | read44 | game_39B9F0 view of the same D_00417640 record (time 0x09, limits 0x0A) |
| `func_0038C4C0` | `card_model_fit_get` | function | game/game_38C400 | read44 | record of D_00419A40 (277 of 16 bytes) for a card id, else NULL; proposed Card_getRec277 |
| `D_00419A40` | `g_card_model_fit` | data | data_416C18 | read44 | per-card model placement: a position at 0x02 (script_op_actor_move_card_pos), scale in hundredths at 0x08 and an offset ... |
| `UnkCardRec277` | `CardModelFit` | type | - | read44 | the record of D_00419A40 (g_card_model_fit) |
| `Board.unk44` | `boardNumber` | field | - | read45 | the board number, kept in the battle state at 0x146 (D_0048FF26); script_op_board_load_number |
| `UnkActorBase.unk152` | `movePattern` | field | - | read46 | board_mark_move_range walks the move pattern indexed by this byte |
| `UnkActorBase.unk153` | `attackPattern` | field | - | read46 | board_mark_attack_range walks the attack pattern indexed by this byte |
| `func_002E7DF0` | `script_op_sound_test` | function | game/game_2E7D50 | read45 | g_script_ops 0xF5 (debug range): pad picks a kind 0-2 and a number, 0x4000 plays it through game_2FC0B0, 0x2000 stops |
| `func_002E8AE0` | `script_op_actor_create_menu` | function | game/game_2E7D50 | read45 | g_script_ops 0xF8: dispatcher of jtbl_00415F00 (reset, pad input, script_op_actor_create) |
| `script_op_415F00_0` | `script_op_actor_create_menu_reset` | function | game/game_2E7D50 | read45 | slot (register 4) to 0 at 32 or more, card id (5) to 0 at 0x115 or more, level 1, row 0 |
| `script_op_415F00_1` | `script_op_actor_create_menu_input` | function | game/game_2E7D50 | read45 | pad rows: free battle slot (skips live actors), card id 0..0x114, level 0..9; 0x4000/0x2000 branch |
| `script_op_415F10_5` | `script_op_edit_board_grid` | function | game/game_2E7D50 | read45 | pad steps over the board's existing grids (0..7) shown in window 0, 0x4000 board_set_grid |
| `script_op_415F10_12` | `script_op_board_load_number` | function | game/game_2E7D50 | read45 | loads board op[0] (0xFF g_board->unk44) from file 0x20+n of group 0xB and sets up grids, cells and stage entry |
| `func_002F1610` | `script_op_nop_415F70_0` | function | game/game_2E7D50 | read45 | empty entry 0 of D_00415F70 (func_002F15C0's table), like its neighbours _1 and _2 |
| `script_op_415F80_13` | `script_op_card_pick_used_record` | function | game/game_2E7D50 | read45 | as script_op_card_pick_record but an empty record (0xFF) plays sound 3 and takes its own branch |
| `script_op_415F80_28` | `script_op_card_find_record` | function | game/game_2E7D50 | read45 | game93's reading: the save-image record of the live battle id D_0048FF38, file into D_0050A25C |
| `script_op_415F80_29` | `script_op_card_list_cursor_to_record` | function | game/game_2E7D50 | read45 | side 0x160's base/unk0A = D_0050A260 % 3 (4 when the operand is 0), redraws objects 6, 5, 4 |
| `script_op_415F10_7` | `script_op_edit_grid_light` | function | game/game_2E7D50 | read45 | pad edits the current BoardGrid's lightColor bytes and lightDir floats (shown x100) in window 0 |
| `script_op_415F10_8` | `script_op_edit_grid_clear_color` | function | game/game_2E7D50 | read45 | pad edits the current BoardGrid's clearColor bytes, writes them back, scene_set_clear_color |
| `script_op_415F10_9` | `script_op_edit_grid_fog` | function | game/game_2E7D50 | read45 | pad edits the current BoardGrid's fogColor (shown x255), fogNear and fogFar |
| `script_op_415F10_22` | `script_op_edit_grid_color` | function | game/game_2E7D50 | read45 | pad edits the current BoardGrid's color bytes (0x50, board_set_grid_color's) in window 0 |
| `script_op_415F10_10` | `script_op_edit_cell_heights` | function | game/game_2E7D50 | read45 | cursor-marked cells raised through board_marked_cells_raise, board_edit_overlays_rebuild |
| `script_op_415F10_11` | `script_op_edit_cell_ids` | function | game/game_2E7D50 | read45 | cursor-marked cells given an id through board_marked_cells_set_id |
| `script_op_415F10_15` | `script_op_show_attack_bonus_stats` | function | game/game_2E7D50 | read45 | copies attacker and target, actor_add_tile_bonus/actor_add_cell_bonus on the copies, shows both sets of stats |
| `script_op_415F10_16` | `script_op_show_actor_bonus_stats` | function | game/game_2E7D50 | read45 | the same for g_current_actor: copy with tile and cell bonus, maxHp/0x142/0x144 shown beside the live values |
| `func_00362380` | `board_mark_move_range` | function | game/game_35A5E0 | read46 | walks the move pattern g_range_patterns[actor 0x152] from the actor cell and sets cell flag 1 on reached cells |
| `func_00362BF0` | `board_mark_attack_range` | function | game/game_35A5E0 | read46 | same walk over the attack pattern (actor 0x153), sets cell flag 0x10; func_003651C0 tests 0x10 cells for foes |
| `func_003631A0` | `board_mark_effect_range` | function | game/game_35A5E0 | read46 | sets cell flag 0x40 from the card record D_0041AB90 and range patterns; the 0x40 step that the effect callers ... |
| `func_00363B20` | `board_mark_effect_range_all` | function | game/game_35A5E0 | read46 | sets flag 0x40 on every solid cell; the step func_00364ED0 runs instead of func_003631A0 for card type 0x15 |
| `func_003646D0` | `board_move_range_update` | function | game/game_35A5E0 | read46 | clears flag 1 and the marks, runs board_mark_move_range on actor index |
| `func_00364420` | `board_move_range_show` | function | game/game_35A5E0 | read46 | board_move_range_update plus board flag 4 and the highlight at 0xC0 rebuilt for g_scene (kind 9) |
| `func_003651C0` | `board_attack_range_update` | function | game/game_35A5E0 | read46 | clears flag 0x10, runs board_mark_attack_range and sets actor 0x155 bit 0 when a foe stands on a 0x10 cell ... |
| `func_00364ED0` | `board_effect_range_update` | function | game/game_35A5E0 | read46 | clears flags 0x40/0x80 and the marks, runs the effect steps (func_003631A0 passes 0 and 1, or func_00363B20); called by ... |
| `func_00364820` | `board_effect_range_show` | function | game/game_35A5E0 | read46 | clears flags 0x40/0x80, runs the effect steps of D_00417158 and rebuilds the highlight through board_highlight_build ... |
| `func_00345390` | `script_op_round_number` | function | game/game_341B00 | read46 | battle-screen op: g_battle_state.vars.round in 2 digits (func_0030AC60) |
| `func_00344530` | `script_op_menu_box_width` | function | game/game_341B00 | read46 | battle-screen op: one u16 width from g_actor_set.menu count (count * 56 + 0x5C, 400 from 6 entries) |
| `func_00343F60` | `script_op_player0_name` | function | game/game_341B00 | read46 | battle-screen op: player 0 element glyphs and name centred at x 0x98 (D_00490680 in game mode 2, else its message of ... |
| `func_00344260` | `script_op_opponent_name` | function | game/game_341B00 | read46 | battle-screen op: element glyphs and name of the character D_004242A0 gives for the cursor column and stage (player 1 ... |
| `func_0035B070` | `board_update` | function | game/game_35A5E0 | read46 | the board step per frame: only caller game_frame; reruns the reach passes, highlights, shadows and cursor |
| `func_00360E80` | `board_grid_init` | function | game/game_35A5E0 | read46 | builds the 0x58-byte BoardGrid in mem from a board-file grid block and returns it (board_build_grids after ... |
| `func_003613E0` | `board_grid_init_text` | function | game/game_35A5E0 | read46 | builds a BoardGrid from text (text_read_field, text_next_line) and returns it; only caller board_grid_create (debug ... |
| `func_00344CB0` | `script_op_tile_side_bonuses` | function | game/game_341B00 | read46 | battle-screen op: board_tile_side_bonus of the cursor cell tile per side, the edited one marked; redrawn by the editor ... |
| `func_00345060` | `script_op_cell_side_values` | function | game/game_341B00 | read46 | battle-screen op: board_cell_side_value of the cursor cell per side, the edited one marked; redrawn by ... |
| `func_00349500` | `script_op_points_panel` | function | game/game_341B00 | read46 | battle-screen op: object 1 panel with both players names, glyphs and points (D_004906A8 records); redrawn by ... |
| `D_004242A0` | `g_stage_chars` | data | data_416C18 | read46 | five player-character ids per stage (index column + stage * 5 - 5), read by script_op_opponent_name through ... |
| `script_op_424660_10` | `script_op_side_level_sum` | function | game/game_3B1960 | cdraft7 | clears 0x156 of the 32 board actors, then D_00504188 = D_004242E0[stage] + (level + 1) of each live active-side actor ... |
| `D_00504188` | `g_side_level_sum` | data | data_46E620 | cdraft7 | u16 set by script_op_424660_10, written as a three-digit number in game_34A070 |
| `UnkActorInfo.unk07` | `scriptCounter` | field | - | read47 | a per-actor counter the scripts change and rank (script_op_actor_counter_change, script_op_select_highest_counter) |
| `D_00416350` | `g_snd_cmd_handlers` | data | data_3FE1E4 | read47 | 26 handlers called by snd_queue_dispatch by the command word's top byte (snd_cmd_* entries) |
| `func_00301D90` | `snd_cmd_nop_416350_10` | function | game/game_300F70 | read47 | whole body returns 1 and leaves the command at the read pointer; entry 10 of D_00416350 (ruling read18 form) |
| `func_00301DA0` | `snd_cmd_nop_416350_11` | function | game/game_300F70 | read47 | whole body returns 1 and leaves the command at the read pointer; entry 11 of D_00416350 (ruling read18 form) |
| `func_003023F0` | `snd_cmd_nop_416350_13` | function | game/game_300F70 | read47 | whole body returns 1 and leaves the command at the read pointer; entry 13 of D_00416350 (ruling read18 form) |
| `func_00302400` | `snd_cmd_nop_416350_14` | function | game/game_300F70 | read47 | whole body returns 1 and leaves the command at the read pointer; entry 14 of D_00416350 (ruling read18 form) |
| `func_00303B00` | `snd_emitter_add` | function | game/game_300F70 | read47 | script_op_416070_19's call: stores sound id, position, two bytes and two floats in the first free (id -1) of 128 ... |
| `func_00303C40` | `snd_emitter_remove` | function | game/game_300F70 | read47 | script_op_416070_20's call: for each of the 128 slots holding id (any when id is -1) snd_channel_stop, clears its bit ... |
| `func_00303D40` | `snd_positional_add` | function | game/game_300F70 | read47 | script_op_sound_play_at's call (sound, pos, 0, volume): puts the sound into the list D_0049BF88 (at most 5, count ... |
| `D_0049BF88` | `g_snd_positional` | data | data_46E620 | read47 | 0x20-byte entries {position, volume 0x10, flags 0x14, id 0x18, arg 0x1C} filled by snd_positional_add |
| `D_0049C028` | `g_snd_positional_count` | data | data_46E620 | read47 | entries used in D_0049BF88 (snd_positional_add appends while below 5) |
| `func_00309B00` | `xform_scale_to_xyz` | function | game/game_300F70 | read47 | builds the vector (x, y, z, 1.0) and calls xform_scale_to(item, &v, time, mode) |
| `script_op_424660_15` | `script_op_jump_if_menu_leader_flagged` | function | game/game_3B1960 | read47 | jumps by the s16 operand when the menu's actor is 0 with flag 0x15C or 0x10 (the leaders) with flag 0x15D |
| `script_op_424660_29` | `script_op_group_find_selected` | function | game/game_3B1960 | read47 | finds the first group of D_005041A0 whose 64-bit mask holds g_selected_actor; lists its actors, its index and count ... |
| `script_op_424660_30` | `script_op_group_cycle_selected` | function | game/game_3B1960 | read47 | steps the index D_005051AB back (op 0) or forward through the found group's actors, wrapping, and makes that actor ... |
| `script_op_424660_31` | `script_op_jump_by_group_size` | function | game/game_3B1960 | read47 | jumps by the operand pair picked by the found group's actor count D_005051AA (2, 3, 5; other counts skip all three) |
| `script_op_424660_33` | `script_op_nop_424660_33` | function | game/game_3B1960 | read47 | whole body returns 1, skips no operand bytes (ruling read18) |
| `script_op_424660_34` | `script_op_nop_424660_34` | function | game/game_3B1960 | read47 | whole body returns 1, skips no operand bytes (ruling read18) |
| `script_op_424660_38` | `script_op_nop_424660_38` | function | game/game_3B1960 | read47 | whole body returns 1, skips no operand bytes (ruling read18) |
| `script_op_424660_39` | `script_op_nop_424660_39` | function | game/game_3B1960 | read47 | whole body returns 1, skips no operand bytes (ruling read18) |
| `script_op_424660_40` | `script_op_points_init` | function | game/game_3B1960 | read47 | fills g_point_alloc with 200 points to spend, row bases 50 and 160, sets the first player's money to 400 (handbook ... |
| `script_op_424660_42` | `script_op_points_store_player` | function | game/game_3B1960 | read47 | stores g_point_alloc's two row sums in the first player's 0x1E and 0x20 and its money as 400 plus the count at 0x04, at ... |
| `script_op_424660_47` | `script_op_jump_if_actor_owned` | function | game/game_3B1960 | read47 | jumps by the s16 operand after the actor byte when the actor's info owner byte is non-zero; never while flag number ... |
| `script_op_424B70_0` | `script_op_nop_424B70_0` | function | game/game_3B1960 | read47 | whole body skips the 2-byte operand and returns 1 (ruling read18) |
| `script_op_424B70_2` | `script_op_actor_set_info_bit5` | function | game/game_3B1960 | read47 | sets bit 5 of the operand actor's info byte 0x10 to op[1] |
| `script_op_424B70_3` | `script_op_actor_counter_change` | function | game/game_3B1960 | read47 | clears, raises (to 0xFF) or lowers (to 0) info byte 7 on the actors op[1] selects |
| `script_op_424B70_4` | `script_op_select_highest_counter` | function | game/game_3B1960 | read47 | makes the live actor with the highest info byte 7 the selected one (none: 0xFF) and jumps when there is one |
| `script_op_424B70_6` | `script_op_actor_set_info_bit7` | function | game/game_3B1960 | read47 | sets or clears bit 7 of info byte 0x11 on the selected (0xFD), current (0xFE) or given actor |
| `script_op_424B70_7` | `script_op_jump_if_top_ranked_down` | function | game/game_3B1960 | read47 | after ai_rank_attackers, takes the side-0 actor of slots 1-15 with the lowest rank byte and jumps by the operand when ... |
| `script_op_424B70_9` | `script_op_nop_424B70_9` | function | game/game_3B1960 | read47 | whole body returns 1, skips no operand bytes (ruling read18) |
| `script_op_424B70_10` | `script_op_nop_424B70_10` | function | game/game_3B1960 | read47 | whole body returns 1, skips no operand bytes (ruling read18) |
| `script_op_424B70_11` | `script_op_nop_424B70_11` | function | game/game_3B1960 | read47 | whole body returns 1, skips no operand bytes (ruling read18) |
| `script_op_424B70_12` | `script_op_nop_424B70_12` | function | game/game_3B1960 | read47 | whole body returns 1, skips no operand bytes (ruling read18) |
| `script_op_424B70_13` | `script_op_nop_424B70_13` | function | game/game_3B1960 | read47 | whole body returns 1, skips no operand bytes (ruling read18) |
| `script_op_424B70_14` | `script_op_nop_424B70_14` | function | game/game_3B1960 | read47 | whole body returns 1, skips no operand bytes (ruling read18) |
| `script_op_424B70_15` | `script_op_flag_clear_470` | function | game/game_3B1960 | read47 | whole body flag_clear(0x470), returns 1 |
| `D_005041A0` | `g_actor_groups` | data | data_46E620 | read47 | 256 groups of 0x10 bytes (64-bit actor mask) and the group found from them (script_op_group_find_selected) |
| `UnkActorSet` | `ActorGroup` | type | - | read47 | one 0x10-byte group of D_005041A0: a 64-bit mask of actors and two halfwords |
| `UnkActorSets` | `ActorGroups` | type | - | read47 | D_005041A0: the groups, their count and the found group's actor list |
| `func_003041B0` | `snd_positional_update` | function | game/game_300F70 | read47 | snd_update's per-frame call: walks D_0049BF88 and the 128 emitter slots at g_snd+0xA9C (bits 0x1A9C) against g_camera ... |
| `script_op_424660_22` | `script_op_menu_actor_toggle_pick` | function | game/game_3B1960 | read47 | toggles bit 1 at 0x134 of the menu's actor, counting D_00504192 down or up (up only below D_00504193), sound 2 or 1 |
| `script_op_424660_23` | `script_op_jump_if_pick_count_below_max` | function | game/game_3B1960 | read47 | jumps by the s16 operand when D_00504192 (picks) is below D_00504193 (limit) |
| `D_00504192` | `g_menu_pick_count` | data | data_46E620 | read47 | actors picked in the menu: script_op_424660_21 clears it, script_op_menu_actor_toggle_pick counts it up and down |
| `D_00504193` | `g_menu_pick_max` | data | data_46E620 | read47 | pick limit: script_op_424660_21 loads it from D_004242C0[D_0048FF29]; the toggle stops counting up at it |
| `func_0034F7B0` | `script_op_money_reward_base` | function | game/game_34A070 | read48 | g_money_reward_base in three digits from glyph 0xF |
| `func_0034F7E0` | `script_op_money_reward_bonus` | function | game/game_34A070 | read48 | g_money_reward_bonus in three digits from glyph 0xF |
| `func_0034F810` | `script_op_money_reward_total` | function | game/game_34A070 | read48 | g_money_reward (base + bonus, added to the money) in four digits from glyph 0xF |
| `func_0034F850` | `script_op_list_sort_key` | function | game/game_34A070 | read48 | writes the list sort key D_004934ED (5 when switch 0x445 is 2) |
| `func_0034FF70` | `script_op_list_window_height` | function | game/game_34A070 | read48 | 0x1A0 less 0x38 per row under four, by the list count D_004934D6 |
| `func_00351C50` | `script_op_player_points_bar` | function | game/game_34A070 | read48 | players[0] points (D_004906A8) in digits and points * 0x1400 / bound (D_004906AA), three times |
| `func_00351D60` | `script_op_player_points_gain` | function | game/game_34A070 | read48 | players[0] gain (D_004906AC, added by script_op_points_add_gain) in three digits, three times |
| `func_003524A0` | `script_op_part_counts_money` | function | game/game_34A070 | read48 | guarded: g_part_counts totals and per-element counts, player 0's colour glyphs and money |
| `func_00353C80` | `script_op_side_part_counts` | function | game/game_353BD0 | read48 | guarded: g_part_counts totals and per-element counts, colour glyphs of player vars.side |
| `func_00358790` | `script_op_status_preview_side_part` | function | game/game_353BD0 | read48 | guarded: script_op_status_preview_part's line for part g_part_list[menu.index] of side vars.side's state copy |
| `func_00358000` | `script_op_nop_417200_126` | function | game/game_353BD0 | read48 | returns 1; entry 126 of g_battle_screen_ops (namefill5 form) |
| `func_00359940` | `script_op_current_actor_stat_diff` | function | game/game_353BD0 | read48 | guarded: current actor's stats 0x14A vs 0x162 and the signed difference, owner-side x |
| `func_00359B50` | `script_op_target_stat_diff` | function | game/game_353BD0 | read48 | guarded: the same for D_00505220 (script_op_attack_preview's target), stats 0x14C vs 0x164 |
| `func_003542F0` | `script_op_element_glyph_ring` | function | game/game_353BD0 | read48 | guarded: five g_element_glyph entries from menu value 0 - 2 to + 2 (mod 8), then 0x1E/0x1F by side |
| `func_0034D4D0` | `script_op_target_side_elements` | function | game/game_34A070 | read48 | side mark 0x9D/0x9E and two element glyphs (D_00416CB0, D_00416CC0) of actor D_00505220, the attack preview's target |
| `script_op_415250_3` | `script_op_anim2d_wait_end` | function | game/game_2BB7A0 | read49 | returns 0x80 while item flags bit 0 and data position 0xF4 are set; anim2d_start treats 0xF4 == 0 as stopped |
| `script_op_415250_8` | `script_op_anim2d_set_flags` | function | game/game_2BB7A0 | read49 | whole body is anim2d_set_flags(item op[0], op[1..2] << 16, mode op[3]) |
| `script_op_415250_12` | `script_op_anim2d_set_origin` | function | game/game_2BB7A0 | read49 | xform_move_x_to/xform_move_y_to on the inner transform 0x60 to minus the operand point, time 0 |
| `script_op_415250_13` | `script_op_anim2d_set_sort_key` | function | game/game_2BB7A0 | read49 | whole body is anim2d_set_sort_key(item op[0], op[1]) |
| `script_op_415250_14` | `script_op_anim2d_set_layer` | function | game/game_2BB7A0 | read49 | whole body is anim2d_set_layer(item op[0], op[1]) |
| `script_op_415250_27` | `script_op_wait_file_queue_alloc` | function | game/game_2BB7A0 | read49 | returns 1 when func_00377660 (file_queue_alloc_buffer(g_file_queue, 0x600000, 0)) is non-zero, else 0x80 |
| `script_op_415250_28` | `script_op_wait_file_queue_free` | function | game/game_2BB7A0 | read49 | returns 1 when func_00377690 (file_queue_free(g_file_queue)) is done, else 0x80 |
| `script_op_415300_0` | `script_op_cam_set_state` | function | game/game_2BB7A0 | read49 | camera_set_state(op[0], extra byte for state 6); op[1] also stores it in g_board->cameraMode |
| `script_op_415300_2` | `script_op_cam_board_view` | function | game/game_2BB7A0 | read49 | target D_004FE940, angles 40/50 degrees and -135, distance 90 (state 11) or 150 (state 12) by g_board->nextCameraMode |
| `script_op_415300_4` | `script_op_cam_wait_anim` | function | game/game_2BB7A0 | read49 | keeps the first step's camera node selected and returns 0x80 until cam_anim_is_done |
| `script_op_415300_6` | `script_op_cam_load_clips` | function | game/game_2BB7A0 | read49 | file_load_start/take/done then cam_anim_load_clips on the selected camera node (asm only) |
| `script_op_415300_7` | `script_op_cam_anim_start` | function | game/game_2BB7A0 | read49 | cam_set_focus_actors(op[1]) then cam_anim_start(op[0]) |
| `script_op_415300_9` | `script_op_cam_restore_state` | function | game/game_2BB7A0 | read49 | whole body is camera_set_state(g_board->cameraMode, 0) |
| `script_op_415300_10` | `script_op_cam_anim_clear_clips` | function | game/game_2BB7A0 | read49 | whole body is cam_anim_clear_clips((s8)op[0]) |
| `script_op_415300_11` | `script_op_cam_move_target` | function | game/game_2BB7A0 | read49 | cam_move_target(g_camera, operand point offset by half the grid size * 10, time, mode) |
| `script_op_415300_12` | `script_op_nop_415300_12` | function | game/game_2BB7A0 | read49 | only skips its operands (8 bytes when op[0] is set, else 1) and returns 1 (ruling read18 form) |
| `script_op_415300_15` | `script_op_cam_move_to_focus` | function | game/game_2BB7A0 | read49 | cam_set_focus_actors(op[0]) then cam_move_target_vec4 to the focus entry or the midpoint of two |
| `script_op_415300_17` | `script_op_cam_anim_play` | function | game/game_2BB7A0 | read49 | whole body is cam_anim_play(op[0], op[1..2], op[3]) |
| `script_op_4171B0_1` | `script_op_side_start_script` | function | game/game_378090 | read49 | battle_side_start_script(D_00505380, op[0], op[1]) unless flag 0x42D or switch 0x445 is 2 |
| `script_op_4171B0_2` | `script_op_side_wait_script` | function | game/game_378090 | read49 | returns 0x80 while D_00505386 (UnkSubScript.active of D_00505380) is set |
| `script_op_4171B0_9` | `script_op_turn_timer_reset` | function | game/game_378090 | read49 | clears players[].unk18 (battle_player_timer_update's timer) and bit 1 of 0x1C for player 0 or both |
| `D_00505380` | `g_side_sub_script` | data | data_46E620 | read49 | UnkSubScript slot passed to battle_side_start_script by script_op_4171B0_1; its active byte D_00505386 is polled by ... |
| `script_op_417480_3` | `script_op_side1_choice` | function | game/game_378090 | read49 | five-way choice on side record 1's cursor (0x10/0x41 move, 0x2000 picks 5, 0x4008 confirms), then jumps by the 16-bit ... |
| `camera_node_copy` | `cam_pose_copy` | function | game/game_2B2C00 | fold9 | takes and returns CamPose * (fold9): copies a 0x88-byte camera pose, as cam_state_copy does inline |
| `vfunc58__10igTimeAttrFP15igVisualContext` | `apply__10igTimeAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__11igClearAttrFP15igVisualContext` | `apply__11igClearAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__11igColorAttrFP15igVisualContext` | `apply__11igColorAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__11igLightAttrFP15igVisualContext` | `apply__11igLightAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__13igTextureAttrFP15igVisualContext` | `apply__13igTextureAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__14igCullFaceAttrFP15igVisualContext` | `apply__14igCullFaceAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__14igFogStateAttrFP15igVisualContext` | `apply__14igFogStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__14igMaterialAttrFP15igVisualContext` | `apply__14igMaterialAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__14igViewportAttrFP15igVisualContext` | `apply__14igViewportAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__15igColorMaskAttrFP15igVisualContext` | `apply__15igColorMaskAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__16igAlphaStateAttrFP15igVisualContext` | `apply__16igAlphaStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__16igBlendStateAttrFP15igVisualContext` | `apply__16igBlendStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__16igDepthStateAttrFP15igVisualContext` | `apply__16igDepthStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__16igLightStateAttrFP15igVisualContext` | `apply__16igLightStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__16igRenderListAttrFP15igVisualContext` | `apply__16igRenderListAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__16igShadeModelAttrFP15igVisualContext` | `apply__16igShadeModelAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__17igDisplayListAttrFP15igVisualContext` | `apply__17igDisplayListAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__17igGeometryAttr1_5FP15igVisualContext` | `apply__17igGeometryAttr1_5FP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__17igGeometrySetAttrFP15igVisualContext` | `apply__17igGeometrySetAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__17igTextureBindAttrFP15igVisualContext` | `apply__17igTextureBindAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__17igTextureCubeAttrFP15igVisualContext` | `apply__17igTextureCubeAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__18igGeometryMaskAttrFP15igVisualContext` | `apply__18igGeometryMaskAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__18igMaterialModeAttrFP15igVisualContext` | `apply__18igMaterialModeAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__18igStencilStateAttrFP15igVisualContext` | `apply__18igStencilStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__18igTexGenMatrixAttrFP15igVisualContext` | `apply__18igTexGenMatrixAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__18igTextureStateAttrFP15igVisualContext` | `apply__18igTextureStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__19igAlphaFunctionAttrFP15igVisualContext` | `apply__19igAlphaFunctionAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__19igBlendFunctionAttrFP15igVisualContext` | `apply__19igBlendFunctionAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__19igBlendMatricesAttrFP15igVisualContext` | `apply__19igBlendMatricesAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__19igClippingStateAttrFP15igVisualContext` | `apply__19igClippingStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__19igLightingStateAttrFP15igVisualContext` | `apply__19igLightingStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__19igTextureMatrixAttrFP15igVisualContext` | `apply__19igTextureMatrixAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__19igTextureUnloadAttrFP15igVisualContext` | `apply__19igTextureUnloadAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__20igMatrixOptStateAttrFP15igVisualContext` | `apply__20igMatrixOptStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__20igMultiPassStateAttrFP15igVisualContext` | `apply__20igMultiPassStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__21igDepthWriteStateAttrFP15igVisualContext` | `apply__21igDepthWriteStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__21igModelViewMatrixAttrFP15igVisualContext` | `apply__21igModelViewMatrixAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__21igStencilFunctionAttrFP15igVisualContext` | `apply__21igStencilFunctionAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__21igTextureFunctionAttrFP15igVisualContext` | `apply__21igTextureFunctionAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__22igProjectionMatrixAttrFP15igVisualContext` | `apply__22igProjectionMatrixAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__22igVertexBlendStateAttrFP15igVisualContext` | `apply__22igVertexBlendStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__23igPixelPipelineModeAttrFP15igVisualContext` | `apply__23igPixelPipelineModeAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__23igVertexBlendMatrixAttrFP15igVisualContext` | `apply__23igVertexBlendMatrixAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__24igBlendMatrixPaletteAttrFP15igVisualContext` | `apply__24igBlendMatrixPaletteAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__24igTextureCoordSourceAttrFP15igVisualContext` | `apply__24igTextureCoordSourceAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__24igTextureMatrixStateAttrFP15igVisualContext` | `apply__24igTextureMatrixStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__27igNormalizeNormalsStateAttrFP15igVisualContext` | `apply__27igNormalizeNormalsStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__27igVertexBlendMatrixListAttrFP15igVisualContext` | `apply__27igVertexBlendMatrixListAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__6igAttrFP15igVisualContext` | `apply__6igAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc58__9igFogAttrFP15igVisualContext` | `apply__9igFogAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x58: every override hands the attribute's fields to the visual context's setters (igPsx2VisualContext's ... |
| `vfunc60__10igTimeAttrFP15igVisualContext` | `readFromContext__10igTimeAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__11igClearAttrFP15igVisualContext` | `readFromContext__11igClearAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__11igColorAttrFP15igVisualContext` | `readFromContext__11igColorAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__11igLightAttrFP15igVisualContext` | `readFromContext__11igLightAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__13igTextureAttrFP15igVisualContext` | `readFromContext__13igTextureAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__14igCullFaceAttrFP15igVisualContext` | `readFromContext__14igCullFaceAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__14igFogStateAttrFP15igVisualContext` | `readFromContext__14igFogStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__14igGeometryAttrFP15igVisualContext` | `readFromContext__14igGeometryAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__14igMaterialAttrFP15igVisualContext` | `readFromContext__14igMaterialAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__14igViewportAttrFP15igVisualContext` | `readFromContext__14igViewportAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__15igColorMaskAttrFP15igVisualContext` | `readFromContext__15igColorMaskAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__16igAlphaStateAttrFP15igVisualContext` | `readFromContext__16igAlphaStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__16igBlendStateAttrFP15igVisualContext` | `readFromContext__16igBlendStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__16igDepthStateAttrFP15igVisualContext` | `readFromContext__16igDepthStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__16igLightStateAttrFP15igVisualContext` | `readFromContext__16igLightStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__16igRenderListAttrFP15igVisualContext` | `readFromContext__16igRenderListAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__16igShadeModelAttrFP15igVisualContext` | `readFromContext__16igShadeModelAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__17igGeometryAttr1_5FP15igVisualContext` | `readFromContext__17igGeometryAttr1_5FP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__17igGeometrySetAttrFP15igVisualContext` | `readFromContext__17igGeometrySetAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__17igTextureBindAttrFP15igVisualContext` | `readFromContext__17igTextureBindAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__18igGeometryMaskAttrFP15igVisualContext` | `readFromContext__18igGeometryMaskAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__18igMaterialModeAttrFP15igVisualContext` | `readFromContext__18igMaterialModeAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__18igStencilStateAttrFP15igVisualContext` | `readFromContext__18igStencilStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__18igTexGenMatrixAttrFP15igVisualContext` | `readFromContext__18igTexGenMatrixAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__18igTextureStateAttrFP15igVisualContext` | `readFromContext__18igTextureStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__19igAlphaFunctionAttrFP15igVisualContext` | `readFromContext__19igAlphaFunctionAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__19igBlendFunctionAttrFP15igVisualContext` | `readFromContext__19igBlendFunctionAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__19igBlendMatricesAttrFP15igVisualContext` | `readFromContext__19igBlendMatricesAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__19igClippingStateAttrFP15igVisualContext` | `readFromContext__19igClippingStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__19igLightingStateAttrFP15igVisualContext` | `readFromContext__19igLightingStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__19igTextureMatrixAttrFP15igVisualContext` | `readFromContext__19igTextureMatrixAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__19igTextureUnloadAttrFP15igVisualContext` | `readFromContext__19igTextureUnloadAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__20igMatrixOptStateAttrFP15igVisualContext` | `readFromContext__20igMatrixOptStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__20igMultiPassStateAttrFP15igVisualContext` | `readFromContext__20igMultiPassStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__21igDepthWriteStateAttrFP15igVisualContext` | `readFromContext__21igDepthWriteStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__21igModelViewMatrixAttrFP15igVisualContext` | `readFromContext__21igModelViewMatrixAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__21igStencilFunctionAttrFP15igVisualContext` | `readFromContext__21igStencilFunctionAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__21igTextureFunctionAttrFP15igVisualContext` | `readFromContext__21igTextureFunctionAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__22igProjectionMatrixAttrFP15igVisualContext` | `readFromContext__22igProjectionMatrixAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__22igVertexBlendStateAttrFP15igVisualContext` | `readFromContext__22igVertexBlendStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__23igPixelPipelineModeAttrFP15igVisualContext` | `readFromContext__23igPixelPipelineModeAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__23igVertexBlendMatrixAttrFP15igVisualContext` | `readFromContext__23igVertexBlendMatrixAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__24igBlendMatrixPaletteAttrFP15igVisualContext` | `readFromContext__24igBlendMatrixPaletteAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__24igTextureCoordSourceAttrFP15igVisualContext` | `readFromContext__24igTextureCoordSourceAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__24igTextureMatrixStateAttrFP15igVisualContext` | `readFromContext__24igTextureMatrixStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__27igNormalizeNormalsStateAttrFP15igVisualContext` | `readFromContext__27igNormalizeNormalsStateAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__27igVertexBlendMatrixListAttrFP15igVisualContext` | `readFromContext__27igVertexBlendMatrixListAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__6igAttrFP15igVisualContext` | `readFromContext__6igAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc60__9igFogAttrFP15igVisualContext` | `readFromContext__9igFogAttrFP15igVisualContext` | function | alchemy/alchemy_1027D0 | aread4 | igAttr slot 0x60: every override reads the visual context's current state back into the attribute (context getters ... |
| `vfunc7C__14igMaterialAttrFRC7igVec4f` | `setDiffuse__14igMaterialAttrFRC7igVec4f` | function | alchemy/alchemy_1027D0 | aread4 | igMaterialAttr slot 0x7C: stores the colour in `_diffuse`, each component clamped between the vectors D_004373E0 and ... |
| `vfunc80__14igMaterialAttrFRC7igVec4f` | `setEmission__14igMaterialAttrFRC7igVec4f` | function | alchemy/alchemy_1027D0 | aread4 | igMaterialAttr slot 0x80: stores the colour in `_emission`, each component clamped between the vectors D_004373E0 and ... |
| `vfunc84__14igMaterialAttrFRC7igVec4f` | `setAmbient__14igMaterialAttrFRC7igVec4f` | function | alchemy/alchemy_1027D0 | aread4 | igMaterialAttr slot 0x84: stores the colour in `_ambient`, each component clamped between the vectors D_004373E0 and ... |
| `vfunc88__14igMaterialAttrFRC7igVec4f` | `setSpecular__14igMaterialAttrFRC7igVec4f` | function | alchemy/alchemy_1027D0 | aread4 | igMaterialAttr slot 0x88: stores the colour in `_specular`, each component clamped between the vectors D_004373E0 and ... |
| `script_op_4157B0_52` | `script_op_cards_store_actor_levels` | function | game/game_2D9980 | cdraft9 | copies the first 16 board actors' level and exp into their card, item and part records of g_battle_state |
| `func_00118480` | `ig_unsigned_char_array_meta_field_instantiate_from_pool` | function | alchemy/alchemy_1169E0 | anames1 | whole body: registerClass__28igUnsignedCharArrayMetaFieldFv (register igUnsignedCharArrayMetaField), then ... |
| `func_0011DC00` | `ig_queue_instantiate_from_pool` | function | alchemy/alchemy_1169E0 | anames1 | whole body: registerClass__7igQueueFv (register igQueue), then 0x15D620(_Meta__7igQueue, pool) (make an instance in the ... |
| `func_00127010` | `ig_float_meta_field_instantiate_from_pool` | function | alchemy/alchemy_1169E0 | anames1 | whole body: registerClass__16igFloatMetaFieldFv (register igFloatMetaField), then 0x15D620(_Meta__16igFloatMetaField ... |
| `func_001272E0` | `ig_float_array_meta_field_instantiate_from_pool` | function | alchemy/alchemy_1169E0 | anames1 | whole body: registerClass__21igFloatArrayMetaFieldFv (register igFloatArrayMetaField), then ... |
| `func_00191E80` | `ig_visual_context_instantiate_from_pool` | function | alchemy/alchemy_1911B0 | anames1 | whole body: func_00191EC0 (register igVisualContext), then 0x15D620(_Meta__15igVisualContext, pool) (make an instance ... |
| `func_00191EC0` | `ig_visual_context_register_class` | function | alchemy/alchemy_1911B0 | anames1 | whole body: j 0x15E780 (register a class) with $a0 = arkRegister__15igVisualContextFv |
| `func_001E0130` | `ig_transform_instantiate_from_pool` | function | alchemy/alchemy_1DDC30 | anames1 | whole body: registerClass__11igTransformFv (register igTransform), then 0x15D620(_Meta__11igTransform, pool) (make an ... |
| `func_001E8A50` | `ig_node_list_instantiate_from_pool` | function | alchemy/alchemy_1DDC30 | anames1 | whole body: registerClass__10igNodeListFv (register igNodeList), then 0x15D620(_Meta__10igNodeList, pool) (make an ... |
| `func_001F2690` | `ig_common_traversal_instantiate_from_pool` | function | alchemy/alchemy_1DDC30 | anames1 | whole body: registerClass__17igCommonTraversalFv (register igCommonTraversal), then ... |
| `func_001F7270` | `ig_animation_modifier_instantiate_from_pool` | function | alchemy/alchemy_1DDC30 | anames1 | whole body: registerClass__19igAnimationModifierFv (register igAnimationModifier), then ... |
| `func_001F9710` | `ig_animation_instantiate_from_pool` | function | alchemy/alchemy_1DDC30 | anames1 | whole body: registerClass__11igAnimationFv (register igAnimation), then 0x15D620(_Meta__11igAnimation, pool) (make an ... |
| `func_0011F6F0` | `ig_object_list_ark_register` | function | alchemy/alchemy_1169E0 | anames1 | registerClass__12igObjectListFv hands it to 0x15E780; its body calls 0x15E830 (create the meta object) on ... |
| `func_00194E30` | `ig_particle_array_ark_register` | function | alchemy/alchemy_1911B0 | anames1 | registerClass__15igParticleArrayFv hands it to 0x15E780; its body calls 0x15E830 (create the meta object) on ... |
| `func_001EE610` | `ig_geometry_ark_register` | function | alchemy/alchemy_1DDC30 | anames1 | registerClass__10igGeometryFv hands it to 0x15E780; its body calls 0x15E830 (create the meta object) on ... |
| `script_op_415750_0` | `script_op_move_range_fade_in` | function | game/game_2D2310 | read50 | board_move_range_show on the current actor, then raises g_board 0xF4 from 0 to 255 by g_frame_time (kind 3: flag 0x493 ... |
| `script_op_415750_1` | `script_op_move_range_fade_out` | function | game/game_2D2310 | read50 | counterpart of 415750_0: lowers g_board 0xF4 to 0, removes the board nodes refC0/refB8, board_set_flags(12, 0) |
| `script_op_415750_8` | `script_op_actor_set_bobbing` | function | game/game_2D2310 | read50 | sets actor flag 0x1000 on the current actor, the bobbing bit actors_update_float tests |
| `script_op_4157B0_5` | `script_op_actor_code_resolve` | function | game/game_2D2310 | read50 | only actor_resolve_code(op[0], 0), result dropped; steps over two bytes |
| `func_002D7760` | `actor_delete` | function | game/game_2D2310 | read50 | deleting destructor of the 0x240-byte UnkActor (__destroy_arr in game_32B1C0, sizeof(UnkActor)): id list dtor at 0x210 ... |
| `script_op_4174A0_23` | `script_op_bit1_load` | function | game/game_37E970 | read50 | copies bit 7 of D_005051D1 into vars.bits18A bit 1, the bit script_op_jump_on_bit1 tests |
| `script_op_4594B0_1` | `script_op_bonus_tile_set` | function | game/game_37E970 | read50 | stores the operand in vars.unk14E, the tile actor_add_tile_bonus takes; zero also clears g_side_bonus[0..7] |
| `script_op_4594B0_15` | `script_op_script_file_call` | function | game/game_37E970 | read50 | op 0: takes g_script_file_request, keeps its script part in g_script_file_copy, loads the clip part for D_00502FF0; op ... |
| `script_op_4594B0_24` | `script_op_move_range_show` | function | game/game_37E970 | read50 | only board_move_range_show(D_00503230.current) |
| `script_op_4594B0_27` | `script_op_actors_remove_by_clip` | function | game/game_37E970 | read50 | lists the actors' distinct actor_clip_owner values, then per frame actor_remove and flag 0x8000 on every live actor ... |
| `script_op_4594B0_28` | `script_op_actors_respawn_removed` | function | game/game_37E970 | read50 | for each actor with flag 0x8000: two stage_entry_create from its id list at 0x210, then actor_spawn and actor_show (m2c ... |
| `func_003175F0` | `node_find_by_name` | function | game/game_312140 | read50 | strcmp of each node's name (object_get_name, D_004418E8 for none) below a group against the argument; returns the node ... |
| `func_00317890` | `node_descend_first_of_type` | function | game/game_312140 | read50 | follows the first child that ig_object_is_of_type(child, meta) down the groups and returns the last found (m2c draft) |
| `func_00313AC0` | `datapump_info_move_tree` | function | game/game_312140 | read50 | getDataPumpList of arg2, addDataPump to arg0 and removeDataPump from arg2 for pumps whose _destObj is the node ... |
| `script_op_4594B0_26` | `script_op_actors_move_to_solid_cells` | function | game/game_37E970 | read50 | moves each live actor on a cell board_cell_solid_at gives 0 to the nearest unoccupied cell where it gives more (m2c ... |
| `func_003132A0` | `node_tree_anim_duration` | function | game/game_312140 | read50 | maximum of igTransformSequence::getAnimationDuration (vtable 0xFC) over the igTransforms under a node ... |
| `battle_side_setup_list` | `window_menu_setup` | function | game/game_378090 | fold10 | sets up a WindowMenu (count, rows, columns, position) of BattleMgr.menus |
| `WindowMenu.base` | `chosen` | field | - | fold10 | the chosen item: the script jumps by it |
| `func_003401E0` | `image2d_bank_find_free` | function | game/game_33D360 | cdraft10 | from the bank's last slot down, the first whose object lacks flag 1 and whose bit in the bank's map (0x4) is clear; -1 ... |
| `func_00103700` | `ig_object_list_get_static_meta` | function | alchemy/alchemy_1027D0 | anames2 | whole body returns _Meta__12igObjectList (getStaticMeta's body); 67 arkRegisters pass it to 0x15E830 as the parent's ... |
| `func_00107F30` | `ig_object_get_static_meta` | function | alchemy/alchemy_1027D0 | anames2 | whole body returns _Meta__8igObject (getStaticMeta's body); 84 arkRegisters pass it to 0x15E830 as the parent's meta ... |
| `func_0019C990` | `ig_particle_array_get_static_meta` | function | alchemy/alchemy_1911B0 | anames2 | whole body returns _Meta__15igParticleArray (getStaticMeta's body); an arkRegister passes it to 0x15E830 as the ... |
| `func_001E9670` | `ig_geometry_get_static_meta` | function | alchemy/alchemy_1DDC30 | anames2 | whole body returns _Meta__10igGeometry (getStaticMeta's body); an arkRegister passes it to 0x15E830 as the parent's ... |
| `func_00134CD0` | `ig_ark_init` | function | alchemy/alchemy_1169E0 | anames2 | only caller main; on the first of nested calls makes the igArkCore (D_00470908) and registers the core classes ... |
| `func_00134DA0` | `ig_ark_shutdown` | function | alchemy/alchemy_1169E0 | anames2 | only caller main; runs the core's exit hooks, and on the last nested call tears the igArkCore down and deletes it (the ... |
| `func_0014CE70` | `ig_internal_object_list_remove` | function | alchemy/alchemy_1169E0 | anames2 | only caller ig_object_release; shifts the elements after index down one, decrements _count and returns index (-1 when ... |
| `func_001BD3B0` | `ig_psx2_visual_context_get_matrix_optimization_enable` | function | alchemy/alchemy_1911B0 | anames2 | whole body returns igPsx2VisualContext::_matrixOptimizationEnable (only caller igMatrixOptStateAttr::readFromContext) |
| `func_001C4FA0` | `ig_psx2_visual_context_get_current_texture_projective_state` | function | alchemy/alchemy_1911B0 | anames2 | whole body returns igPsx2VisualContext::_currentTextureProjectiveState[unitID] (only caller ... |
| `func_001DA050` | `ig_matrix44f_make_translation` | function | alchemy/alchemy_1C9820 | anames2 | writes the identity matrix with row 3 = the vector's x, y, z (a translation matrix) |
| `func_00213830` | `ig_frust_cull_traversal_set_outer_frust_cull_scale` | function | alchemy/alchemy_1DDC30 | anames2 | stores the scale in igFrustCullTraversal::_outerFrustCullScale (and its reciprocal in D_003F6878) when 1 <= scale < ... |
| `func_00213880` | `ig_frust_cull_traversal_set_outer_scissor_window_scale` | function | alchemy/alchemy_1DDC30 | anames2 | stores the scale in igFrustCullTraversal::_outerScissorWindowScale (and its reciprocal in D_003F6880) when scale > ... |
| `func_00148A90` | `ig_igb_file_open_for_read` | function | alchemy/alchemy_1169E0 | anames2 | only caller readFile__9igIGBFileFPCc; opens the named file with igFile::kReadBinary when the IGB file has none (marking ... |
| `func_00148BB0` | `ig_igb_file_read_header` | function | alchemy/alchemy_1169E0 | anames2 | only caller readFile__9igIGBFileFPCc; reads the IGB header: checks its _magicCookie (swapping when only the swapped ... |
| `func_0014B0F0` | `ig_igb_file_read_object_buffer` | function | alchemy/alchemy_1169E0 | anames2 | only caller readFile__9igIGBFileFPCc; points the chunk at _objBuf with _objectBufferSize, refills it, then runs each ... |
| `func_00164AE0` | `ig_queue_start_service_thread` | function | alchemy/alchemy_1169E0 | anames2 | makes an igThread in the queue's pool that runs func_00164A40 (the handler on each queue item) with the given stack ... |
| `func_002621D0` | `ig_ps2_watchdog_thread` | function | alchemy/alchemy_261EF0 | aread5 | thread entry at D_003FCC50+4 (CreateThread in 0x261F30); prints "watchdog started", loops on 0x260EF0(4) and aborts on ... |
| `func_00261F30` | `ig_ps2_watchdog_start` | function | alchemy/alchemy_261EF0 | aread5 | CreateThread/StartThread on the parameter block whose entry is 0x2621D0; id kept in D_003FCC38 |
| `func_00261FD0` | `ig_ps2_watchdog_dump` | function | alchemy/alchemy_261EF0 | aread5 | only caller 0x2621D0 before abort(); prints the function tables and the "Timeouts:" bits of D_0047EC48 |
| `func_0023DC20` | `ig_ps2_state_enable` | function | alchemy/alchemy_23DC20 | aread5 | sets bit `state` of the context's state word D_004742F0[D_0047A9D0], calls the applier 0x23E060(state, 1) only on a ... |
| `func_0023DC70` | `ig_ps2_state_disable` | function | alchemy/alchemy_23DC20 | aread5 | clears bit `state` of the same word, calls 0x23E060(state, 0) only on a change |
| `func_0023DCD0` | `ig_ps2_state_is_enabled` | function | alchemy/alchemy_23DC20 | aread5 | returns (1 << state) & D_004742F0[D_0047A9D0] != 0 |
| `func_0023E060` | `ig_ps2_state_apply` | function | alchemy/alchemy_23DC20 | aread5 | callers 0x23DC20/0x23DC70 (state, on) and 0x23DFE0 (all 28 off); jump table over the states |
| `func_0023E920` | `ig_ps2_gs_set_alpha` | function | alchemy/alchemy_23DC20 | aread5 | writes A/B/C/D/FIX of copy 0x110/0x118 (GS ALPHA_1/2, slot 0x22/0x23 = dirty bits 34/35 of D_0047C4E8) |
| `func_0023EB10` | `ig_ps2_gs_set_fba` | function | alchemy/alchemy_23DC20 | aread5 | bit 0 of copy 0x150/0x158 = GS FBA_1/2 (copies 0x100.. are GS regs 0x40.. in order: SCISSOR 0x100, ALPHA 0x110, FRAME ... |
| `func_0023EC20` | `ig_ps2_gs_set_pabe` | function | alchemy/alchemy_23DC20 | aread5 | bit 0 of copy 0x148 = GS PABE (0x49), dirty bit 41 |
| `func_0023EC80` | `ig_ps2_gs_set_alpha_test` | function | alchemy/alchemy_23DC20 | aread5 | ATST bits 1-3, AREF 4-11, AFAIL 12-13 of copy 0x138/0x140 (GS TEST_1/2) |
| `func_0023EE60` | `ig_ps2_gs_set_datm` | function | alchemy/alchemy_23DC20 | aread5 | bit 15 of TEST_1/2 (DATM) |
| `func_0023EF80` | `ig_ps2_gs_set_fog_color` | function | alchemy/alchemy_23DC20 | aread5 | r/g/b * 255 into bytes 0xE0-0xE2 (FOGCOL FCR/FCG/FCB); igPsx2VisualContext slot 0x3D0 passes an igVec4f |
| `func_0023F270` | `ig_ps2_gs_set_dimx` | function | alchemy/alchemy_23DC20 | aread5 | whole 64-bit copy 0x120 = GS DIMX (0x44), dirty bit 36 |
| `func_0023F2B0` | `ig_ps2_gs_set_colclamp` | function | alchemy/alchemy_23DC20 | aread5 | bit 0 of copy 0x130 = GS COLCLAMP (0x46), dirty bit 38 |
| `func_0023F0C0` | `ig_ps2_fog_send` | function | alchemy/alchemy_23DC20 | aread5 | appends the 0x30-byte packet with the fog scale/offset floats D_003F6C88-90; called by 0x23F1C0 and the state applier |
| `func_0023F1C0` | `ig_ps2_fog_set_mode` | function | alchemy/alchemy_23DC20 | aread5 | stores the fog mode D_00474338 and the linear (near/far) or density parameters, then 0x23F0C0 |
| `func_00240350` | `ig_ps2_clear_screen` | function | alchemy/alchemy_23DC20 | aread5 | one full-screen sprite (PRIM 6, scissor = screen size) with RGBAQ = rgba and z, saved and restored registers; called by ... |
| `func_00240830` | `ig_ps2_clut_init_pool` | function | alchemy/alchemy_23DC20 | aread5 | clears D_00474408 and fills it with 0x258E80(3, &D_00474408) (the CLUT list nodes popped by 0x240870) |
| `func_00240870` | `ig_ps2_clut_create` | function | alchemy/alchemy_23DC20 | aread5 | pops a list node, gives it a GS memory block of 8x2 PSM 13 or 16x16 PSM 14 (CLUT sizes) that points back at it ... |
| `func_00240CE0` | `ig_ps2_clut_free` | function | alchemy/alchemy_23DC20 | aread5 | pushes the node back on D_00474408, clears block and data |
| `func_00240860` | `ig_ps2_clut_get_block` | function | alchemy/alchemy_23DC20 | aread5 | returns node->_0C, the block 0x240870 stored |
| `func_00240FA0` | `ig_ps2_microcode_upload` | function | alchemy/alchemy_23DC20 | aread5 | MPG chunks of <= 256 instructions (addr += cnt * 8) into VU0/VU1 micro memory, capacities 0x200/0x800 (4 KB/16 KB of ... |
| `func_00240E00` | `ig_ps2_microcode_reset_memory` | function | alchemy/alchemy_23DC20 | aread5 | zeroes the use count of unit `which`, keeps resident blocks (bit 2 of 0x28) counted, clears the loaded bit of the others |
| `func_00240E90` | `ig_ps2_microcode_upload_list` | function | alchemy/alchemy_23DC20 | aread5 | 0x240FA0 over a list; on a miss 0x240E00(1) and upload again; returns 1/0/-1 |
| `func_00241230` | `ig_ps2_microcode_get_address` | function | alchemy/alchemy_23DC20 | aread5 | returns word 0x20 of block i, the micro memory address 0x240FA0 stored; read for the MSCAL templates |
| `func_00241250` | `ig_ps2_microcode_set_parent` | function | alchemy/alchemy_23DC20 | aread5 | block a: parent pointer 0x18 = &block b, bit 1 of 0x28 (load after the parent in 0x240FA0) |
| `func_002417C0` | `ig_ps2_microcode_get_name` | function | alchemy/alchemy_241750 | aread5 | returns the heap name at 0x2C of block i; printed by the watchdog dump |
| `func_00241820` | `ig_ps2_microcode_is_loaded` | function | alchemy/alchemy_241750 | aread5 | returns bit 0 of word 0x0C of block i (set by 0x240FA0, cleared by 0x240E00) |
| `func_00241840` | `ig_ps2_microcode_find` | function | alchemy/alchemy_241750 | aread5 | strcmp over the names of blocks 0..D_0047A420, returns the index or -1 |
| `func_00242000` | `p2SetDisplayFrameCount` | function | alchemy/alchemy_241750 | aread5 | its own error string "p2SetDisplayFrameCount: invalid frame count, %d" (the layer's real C name; accepts 1 or 2) |
| `func_00246380` | `p2PreviousFinishFuncDonePredicate` | function | alchemy/alchemy_241750 | aread5 | 0x245D50 registers it with 0x246400 under the string "p2PreviousFinishFuncDonePredicate"; 0x246390 adds it as a packet ... |
| `func_00243E80` | `ig_ps2_display_close` | function | alchemy/alchemy_241750 | aread5 | prints "Alchemy display closed", removes the VIF1/VIF0/GIF DMA handlers; igPsx2VisualContext slot 0x24 |
| `func_002454F0` | `ig_ps2_dma_vif0_handler` | function | alchemy/alchemy_241750 | aread5 | AddDmacHandler(0, ...) in 0x245A20; clears bit 0x20 of D_0047EC40/48, calls 0x2452B0, sync; ei |
| `func_00245550` | `ig_ps2_dma_vif1_handler` | function | alchemy/alchemy_241750 | aread5 | AddDmacHandler(1, ...) in 0x245A20 |
| `func_002456F0` | `ig_ps2_dma_gif_handler` | function | alchemy/alchemy_241750 | aread5 | AddDmacHandler(2, ...) in 0x245A20 |
| `func_00245A20` | `ig_ps2_dma_channel_init` | function | alchemy/alchemy_241750 | aread5 | per channel: packet ring from pool ch, handler with AddDmacHandler, EnableDmac |
| `func_00244ED0` | `ig_ps2_packet_flush` | function | alchemy/alchemy_241750 | aread5 | flushes packet buffer n (handbook alch151/alch168); every full packet writer calls it |
| `func_00245DA0` | `ig_ps2_packet_add_predicate` | function | alchemy/alchemy_241750 | aread5 | pushes {fn, arg} on D_0047A5A0[ch]->_10; 0x245ED0 calls them before a send |
| `func_00245ED0` | `ig_ps2_packet_predicates_pass` | function | alchemy/alchemy_241750 | aread5 | ANDs the predicate results of D_0047A600[ch]->_10, stops at the first 0 |
| `func_00245F70` | `ig_ps2_packet_add_job` | function | alchemy/alchemy_241750 | aread5 | pushes {fn, arg} on D_0047A5A0[ch]->_18 (jobs run at the transfer's end; 0x246040 frees them) |
| `func_00241EB0` | `ig_ps2_dma_chain_next` | function | alchemy/alchemy_241750 | aread5 | switch on the DMA tag ID (bits 28-30): cnt/next/ref/call/ret/end, call pushes 0x241E60, ret pops 0x241E80 |
| `func_00241E60` | `ig_ps2_dma_call_push` | function | alchemy/alchemy_241750 | aread5 | two-entry return-address stack D_0047A450/D_0047A458, push |
| `func_00241E80` | `ig_ps2_dma_call_pop` | function | alchemy/alchemy_241750 | aread5 | same stack, pop |
| `func_00241F60` | `ig_ps2_dma_chain_qword_count` | function | alchemy/alchemy_241750 | aread5 | sums tag QWC + 1 over the chain walked by 0x241EB0 |
| `func_00244120` | `ig_ps2_render_list_node_alloc` | function | alchemy/alchemy_241750 | aread5 | pops a 0x38-byte node from D_0047A4D8 (pool 13), resets it |
| `func_00244100` | `ig_ps2_render_list_node_free` | function | alchemy/alchemy_241750 | aread5 | pushes the node back on D_0047A4D8 |
| `func_00244CB0` | `ig_ps2_render_list_free_chain` | function | alchemy/alchemy_241750 | aread5 | recursive: frees the later nodes, the node's buffer (tag 9) and the node |
| `func_0025FE20` | `p2LoadTexture` | function | alchemy/alchemy_25BE10 | aread5 | its own error string "Unsupported texture format in p2LoadTexture: %d" (the layer's real C name) |
| `func_0025BF70` | `ig_ps2_vram_block_alloc` | function | alchemy/alchemy_25BE10 | aread5 | pops a GS memory block record from D_0047D6B8 (pool 10), counts it in D_0047D660 |
| `func_0025C020` | `ig_ps2_vram_block_release` | function | alchemy/alchemy_25BE10 | aread5 | pushes the record back on D_0047D6B8, D_0047D660-- |
| `func_00260590` | `ig_ps2_vram_block_free` | function | alchemy/alchemy_25BE10 | aread5 | unlinks the block, merges its area with free neighbours, 0x25C020 (handbook ps2l6, sig28) |
| `func_0025C270` | `ig_ps2_vram_block_bind` | function | alchemy/alchemy_25BE10 | aread5 | sets TEX0_1/2 from the block (handbook ps2l11) |
| `func_0025CD00` | `ig_ps2_gs_set_tfx` | function | alchemy/alchemy_25BE10 | aread5 | writes TEX0.TFX of the context's copy (bitfield name in the struct), D_0047D670[context] |
| `func_0025CE20` | `ig_ps2_gs_set_tfx_tcc` | function | alchemy/alchemy_25BE10 | aread5 | TEX0.TFX and TEX0.TCC |
| `func_0025CFA0` | `ig_ps2_gs_set_clamp` | function | alchemy/alchemy_25BE10 | aread5 | CLAMP_1/2 fields WMS, WMT, MINU, MAXU, MINV, MAXV (handbook ps2l6) |
| `func_0025D510` | `ig_ps2_gs_set_texa` | function | alchemy/alchemy_25BE10 | aread5 | copy 0xD8 = slot 27 = GS TEXA (0x3B): TA0 byte 0, AEM bit 15, TA1 byte 4; dirty bit 27 |
| `func_00260800` | `ig_ps2_timer_start` | function | alchemy/alchemy_25BE10 | aread5 | nested count D_0047D890, first call runs the timer setup 0x260900 |
| `func_002608C0` | `ig_ps2_timer_stop` | function | alchemy/alchemy_25BE10 | aread5 | last nested call runs the shutdown 0x260840 (DisableIntc 9/10, DeleteSema) |
| `func_00260EF0` | `ig_ps2_sleep_msec` | function | alchemy/alchemy_25BE10 | aread5 | 0x260F10(msec * 1000) |
| `func_00260F10` | `ig_ps2_sleep_usec` | function | alchemy/alchemy_25BE10 | aread5 | CreateSema, alarm 0x2611A0(sema, usec), WaitSema, DeleteSema |
| `func_002611A0` | `ig_ps2_alarm_set` | function | alchemy/alchemy_25BE10 | aread5 | "TimerCallback resource exhausted."; inserts with 0x260FB0, re-arms Timer 0 with 0x261070 |
| `func_002613E0` | `ig_ps2_symbol_find` | function | alchemy/alchemy_25BE10 | aread5 | strcmp over the name;value table D_003F98F0, returns base + atoi(value) or -1 |
| `func_00261710` | `ig_ps2_viewport_set` | function | alchemy/alchemy_25BE10 | aread5 | stores x/y/w/h/zmin/zmax and the scale/offset vectors, sends them with 0x261580 (handbook ps2l16) |
| `script_op_4157B0_31` | `script_op_actor_add_linked_entry` | function | game/game_2D9980 | read51 | creates one stage entry (card record byte 0x11 or owner record byte), links it after actor op[0]'s entry, adds both ... |
| `script_op_4157B0_57` | `script_op_actor_create_linked_pair` | function | game/game_2D9980 | read51 | creates entries 0 and 1 of an actor's id list, the first as the actor's entry, chains and makes the second follow the ... |
| `script_op_4157B0_34` | `script_op_actor_assign_card` | function | game/game_2D9980 | read51 | sets actor op[0]'s owner to actor / 16 and its battle card slot to present with card op[2..3] (0x115 for leaders 0 and ... |
| `script_op_4157B0_41` | `script_op_actor_copy_or_remove` | function | game/game_2D9980 | read51 | op[0] set: actor_spawn of op[2] with op[1]'s entry, owner, state and pose; clear: actor_remove of op[1] after clearing ... |
| `script_op_4157B0_45` | `script_op_menu_cell_from_leader` | function | game/game_2D9980 | read51 | stores the turn player's leader's position / 10 in g_actor_set.menu cell bytes 0x1F/0x20 |
| `script_op_4157B0_46` | `script_op_actors_refresh_dim` | function | game/game_2D9980 | read51 | actor_refresh_dim on every present actor op[0] names (0xFF all, 0x40-0x7F an owner, else one) |
| `script_op_4157B0_48` | `script_op_actors_effect` | function | game/game_2D9980 | read51 | one of effect_list_remove_id/set_entry/show/set_value by op[0] on the entry of each actor op[1] names |
| `script_op_4157B0_50` | `script_op_actor_clip_slot_set` | function | game/game_2D9980 | read51 | actor_clip_slot_set on actor op[0]'s slot op[1] with the clip of an entry from the actor's id list |
| `script_op_4157B0_51` | `script_op_marked_actors_rotate_z` | function | game/game_2D9980 | read51 | six steps: the z angle of every actor in g_actor_set.mask to the step's degrees from D_004158C0 (xform_turn_to_angles) |
| `script_op_4157B0_55` | `script_op_jump_if_leader_flag` | function | game/game_2D9980 | read51 | relative jump by op[1..2] when actor op[0] is leader 0 with flag 0x15C or leader 0x10 with flag 0x15D |
| `script_op_4157B0_56` | `script_op_actor_card_restore` | function | game/game_2D9980 | read51 | actor_set_card with the actor's battle card slot's card again, info bit 3 set, registers filled |
| `func_002DB680` | `battle_fit_target_model` | function | game/game_2D9980 | read51 | scales and moves actor code 0x1E by g_card_model_fit of g_attack.target's card (scale / 100, offsets / 10); caller ... |
| `func_00334EB0` | `lightset_init` | function | game/game_32E630 | read51 | constructor of the stage entry's 0x60-byte light set (11 refs, 11 nodes, lights at 0x58; destructor lightset_delete) ... |
| `func_00335A00` | `stage_entry_delete` | function | game/game_32E630 | read51 | StageEntry's deleting destructor (its twelve references, then func_0014F780 by the flags); base constructor ... |
| `script_op_4157B0_47` | `script_op_actors_fader` | function | game/game_2D9980 | read51 | fader_* on the entry fader (0x144) of each present actor op[1] names: op[0] 1 makes (0x70 bytes) and starts it with ... |
| `func_0032FEF0` | `gfx_attrs_make_transparent` | function | game/game_32E630 | read51 | adds blend function, blend state, depth-write state and cull-face attributes to the list at 0xC and calls ... |
| `func_00330240` | `gfx_attrs_undo_transparent` | function | game/game_32E630 | read51 | removes the igBlendStateAttr entries (attrlist_remove_type) and calls shaderbuf_restore_transparent; func_0032FEF0 ... |
| `func_00246400` | `ig_ps2_predicate_register` | function | alchemy/alchemy_246400 | aread6 | stores (fn, name) in the first free of 10 slots at D_0047A870; callers pass each predicate with its own name string |
| `func_00246460` | `textureDeferredPredicate` | function | alchemy/alchemy_246400 | aread6 | registered by 0x25C070 as func_00246400(func_00246460, "textureDeferredPredicate") (ruling aread5: name spelled in the ... |
| `func_00246480` | `textureLoadedPredicate` | function | alchemy/alchemy_246400 | aread6 | registered by 0x25C070 as func_00246400(func_00246480, "textureLoadedPredicate") |
| `func_0025B260` | `swapbuffersPredicate` | function | alchemy/alchemy_251940 | aread6 | registered by 0x25B000 as func_00246400(func_0025B260, "swapbuffersPredicate") |
| `func_0025B280` | `swapbuffersDrawPredicate` | function | alchemy/alchemy_251940 | aread6 | registered by 0x25B000 as func_00246400(func_0025B280, "swapbuffersDrawPredicate") |
| `func_0024DD50` | `p2readGSPrivRegister` | function | alchemy/alchemy_246400 | aread6 | its default case prints "p2readGSPrivRegister(%d)"; switch over GS privileged register addresses 0x12000000/0x12001000 |
| `func_0024DE90` | `ig_ps2_gs_priv_write` | function | alchemy/alchemy_246400 | aread6 | write twin of p2readGSPrivRegister: stores the 64-bit mirror to the same GS privileged registers |
| `func_00246550` | `ig_ps2_packet_wait_sequence` | function | alchemy/alchemy_246400 | aread6 | (ch, seq): sleeps on semaphore D_0047A6D0 until D_0047A680[ch] >= seq, timing the wait |
| `func_002466E0` | `ig_ps2_packet_channels_shutdown` | function | alchemy/alchemy_246400 | aread6 | frees the three channels' packet rings and resets their state; called by ig_ps2_display_close |
| `func_00246910` | `ig_ps2_gs_readback_fifo` | function | alchemy/alchemy_246400 | aread6 | DMA off, VIF1_STAT FDR and BUSDIR set, reads the VIF1 FIFO 0x10005000; callers 0x258310/0x258890 |
| `func_0024A0A0` | `ig_ps2_packet_pad16` | function | alchemy/alchemy_246400 | aread6 | pads a packet cursor to 16 bytes with the filler word D_0043B3B0 |
| `func_0024A0E0` | `ig_ps2_vif_write_unpack` | function | alchemy/alchemy_246400 | aread6 | writes a VIF UNPACK (optional DMA cnt tag) of count elements (handbook ps2l3) |
| `func_00247040` | `ig_ps2_draw_points` | function | alchemy/alchemy_246400 | aread6 | draw-arrays entry, layer primitive 0 (igPsx2VisualContext slot 0x110) |
| `func_002473E0` | `ig_ps2_draw_lines` | function | alchemy/alchemy_246400 | aread6 | draw-arrays entry, primitive 1, even chunk size |
| `func_00247790` | `ig_ps2_draw_line_strip` | function | alchemy/alchemy_246400 | aread6 | draw-arrays entry, primitive 2 |
| `func_00247B40` | `ig_ps2_draw_triangles` | function | alchemy/alchemy_246400 | aread6 | draw-arrays entry, primitive 3, chunk a multiple of 3 |
| `func_00247F20` | `ig_ps2_draw_triangle_strip` | function | alchemy/alchemy_246400 | aread6 | draw-arrays entry, primitive 4 |
| `func_002482E0` | `ig_ps2_draw_triangle_fan` | function | alchemy/alchemy_246400 | aread6 | draw-arrays entry, primitive 5 |
| `func_00249860` | `ig_ps2_draw_sprites` | function | alchemy/alchemy_246400 | aread6 | draw-arrays entry, primitive 6 (slot 0x110's prim 0x1000) |
| `func_00248680` | `ig_ps2_draw_strips` | function | alchemy/alchemy_246400 | aread6 | (count, lengths): draws count strips, primitive 7 |
| `func_00248CF0` | `ig_ps2_draw_indexed_triangle_strip` | function | alchemy/alchemy_246400 | aread6 | primitive 4 through the indexed writer 0x24C220 |
| `func_002490C0` | `ig_ps2_draw_indexed_triangles` | function | alchemy/alchemy_246400 | aread6 | primitive 3 through 0x24C220 |
| `func_002494B0` | `ig_ps2_draw_indexed_triangle_fan` | function | alchemy/alchemy_246400 | aread6 | primitive 5 through 0x24C220 |
| `func_00249C60` | `ig_ps2_draw_indexed_sprites` | function | alchemy/alchemy_246400 | aread6 | primitive 6 through 0x24C220 |
| `func_0024D270` | `ig_ps2_gs_interrupt_handler` | function | alchemy/alchemy_246400 | aread6 | installed with AddIntcHandler by 0x24E050; reads/clears CSR SIGNAL/FINISH/VSINT and dispatches |
| `func_0024E050` | `ig_ps2_gs_interrupt_init` | function | alchemy/alchemy_246400 | aread6 | AddIntcHandler(0x24D270), EnableIntc, VIF code quads at D_0047C540/D_0047C550 |
| `func_0024DB90` | `ig_ps2_gs_send_registers` | function | alchemy/alchemy_246400 | aread6 | (count, regs, flush): A+D packets of mirror values, 16 per chunk (handbook ps2l4) |
| `func_0025B670` | `ig_ps2_gs_vblank_handler` | function | alchemy/alchemy_251940 | aread6 | called from the GS interrupt handler on VSINT; flips when a flip is pending (handbook ps2l14) |
| `func_0025BAB0` | `ig_ps2_gs_finish_handler` | function | alchemy/alchemy_251940 | aread6 | called from the GS interrupt handler on FINISH; runs queued timed callbacks |
| `func_0025BBC0` | `ig_ps2_timed_callback_add` | function | alchemy/alchemy_251940 | aread6 | queues fn(record, arg) with a clock stamp (handbook alch71) |
| `func_0025BC90` | `ig_ps2_gs_signal_issue` | function | alchemy/alchemy_251940 | aread6 | ++D_0047D588 into the SIGNAL register copy, sent when flag set; returns the id |
| `func_0025BD00` | `ig_ps2_gs_signal_wait` | function | alchemy/alchemy_251940 | aread6 | sleeps on semaphore D_0047D550 until D_0047D590 >= target |
| `func_0025B1F0` | `ig_ps2_flip_request` | function | alchemy/alchemy_251940 | aread6 | igPsx2VisualContext slot 0x2AC, just before 0x25B2E0; queues 0x25AF60, which sets the flip-requested flag D_0047D530 ... |
| `func_0025B2E0` | `ig_ps2_frame_end` | function | alchemy/alchemy_251940 | aread6 | igPsx2VisualContext slot 0x2AC; throttles on D_0047D560 and queues the flip |
| `func_0025B000` | `ig_ps2_timing_init` | function | alchemy/alchemy_251940 | aread6 | semaphores, swap-buffer predicates, frame time counters (handbook ps2l18) |
| `func_00258E80` | `ig_ps2_pool_grow` | function | alchemy/alchemy_251940 | aread6 | (id, &head): allocates the pool's count of records onto the free list (handbook ps2l19) |
| `func_00259590` | `ig_ps2_pool_release` | function | alchemy/alchemy_251940 | aread6 | (kind): releases the chunks of one pool kind (handbook ps2l12) |
| `func_00258310` | `ig_ps2_gs_read_rect` | function | alchemy/alchemy_251940 | aread6 | reads a rectangle of GS memory back to addr (handbook ps2l19) |
| `func_00258890` | `ig_ps2_gs_upload_image` | function | alchemy/alchemy_251940 | aread6 | uploads an image to GS memory (handbook ps2l10) |
| `func_00251940` | `ig_ps2_matrix_adjugate` | function | alchemy/alchemy_251940 | aread6 | 4x4 adjugate used by 0x251BA0 |
| `func_00251BA0` | `ig_ps2_matrix_invert` | function | alchemy/alchemy_251940 | aread6 | adjugate / determinant (cofactors along row 0) |
| `func_00251D90` | `ig_ps2_det3` | function | alchemy/alchemy_251940 | aread6 | a(ei - fh) - d(bi - ch) + g(bf - ce) over nine float arguments |
| `func_00252F40` | `ig_ps2_particle_set_positions` | function | alchemy/alchemy_251940 | aread6 | igPsx2ParticleArray buffer writer, positions (handbook: 0x1BEC20 copies records in with it) |
| `func_00253000` | `ig_ps2_particle_set_colors` | function | alchemy/alchemy_251940 | aread6 | colours scaled 255/128 |
| `func_00253140` | `ig_ps2_particle_set_size` | function | alchemy/alchemy_251940 | aread6 | width or width/height, halved |
| `func_002532B0` | `ig_ps2_particle_set_texcoords` | function | alchemy/alchemy_251940 | aread6 | texture coordinates |
| `func_00253320` | `ig_ps2_particle_get_positions` | function | alchemy/alchemy_251940 | aread6 | reverse of 0x252F40; igPsx2ParticleArray slot 0x60 |
| `func_002533E0` | `ig_ps2_particle_get_colors` | function | alchemy/alchemy_251940 | aread6 | reverse of 0x253000 |
| `func_00253530` | `ig_ps2_particle_get_size` | function | alchemy/alchemy_251940 | aread6 | reverse of 0x253140 |
| `func_002536A0` | `ig_ps2_particle_get_texcoords` | function | alchemy/alchemy_251940 | aread6 | reverse of 0x2532B0 |
| `func_00253710` | `ig_ps2_particle_draw` | function | alchemy/alchemy_251940 | aread6 | igPsx2ParticleArray slot 0x6C; state flush then particle packets |
| `func_0024E510` | `ig_ps2_light_enable` | function | alchemy/alchemy_246400 | aread6 | (i): sets the in-use flag of light slot i and counts it in D_0047C590 |
| `func_0024E590` | `ig_ps2_light_disable` | function | alchemy/alchemy_246400 | aread6 | (i): clears the flag and the slot |
| `func_0024E6D0` | `ig_ps2_light_set` | function | alchemy/alchemy_246400 | aread6 | (index, light): stores the light in slot index of D_0047C5E0 |
| `func_0024E480` | `ig_ps2_lights_reset` | function | alchemy/alchemy_246400 | aread6 | clears the 8 light slots and turns render state 12 off |
| `func_00258D90` | `ig_ps2_internal_buffer_set_size` | function | alchemy/alchemy_251940 | aread6 | (id, size): switch over ids 0..13 storing pool growth counts D_003F9688.. and channel slot counts; igPsx2VisualContext ... |
| `vfunc58__25igNonRefCountedObjectListFv` | `getElementMeta__25igNonRefCountedObjectListFv` | function | alchemy/alchemy_1027D0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__12igObjectListFv` | `getElementMeta__12igObjectListFv` | function | alchemy/alchemy_1027D0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__35igTNonRefCountedObjectList<6igAttr>Fv` | `getElementMeta__35igTNonRefCountedObjectList<6igAttr>Fv` | function | alchemy/alchemy_1027D0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__41igTObjectList<24igBlendMatrixPaletteAttr>Fv` | `getElementMeta__41igTObjectList<24igBlendMatrixPaletteAttr>Fv` | function | alchemy/alchemy_1027D0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__33igTObjectList<16igLightStateAttr>Fv` | `getElementMeta__33igTObjectList<16igLightStateAttr>Fv` | function | alchemy/alchemy_1027D0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__28igTObjectList<11igLightAttr>Fv` | `getElementMeta__28igTObjectList<11igLightAttr>Fv` | function | alchemy/alchemy_1027D0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__38igTObjectList<21igModelViewMatrixAttr>Fv` | `getElementMeta__38igTObjectList<21igModelViewMatrixAttr>Fv` | function | alchemy/alchemy_1027D0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__30igTObjectList<13igTextureAttr>Fv` | `getElementMeta__30igTObjectList<13igTextureAttr>Fv` | function | alchemy/alchemy_1027D0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__31igTObjectList<14igGeometryAttr>Fv` | `getElementMeta__31igTObjectList<14igGeometryAttr>Fv` | function | alchemy/alchemy_1027D0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__23igTObjectList<7igImage>Fv` | `getElementMeta__23igTObjectList<7igImage>Fv` | function | alchemy/alchemy_1027D0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__27igTObjectList<10igAttrList>Fv` | `getElementMeta__27igTObjectList<10igAttrList>Fv` | function | alchemy/alchemy_1027D0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__22igTObjectList<6igAttr>Fv` | `getElementMeta__22igTObjectList<6igAttr>Fv` | function | alchemy/alchemy_1027D0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__38igTNonRefCountedObjectList<9igContext>Fv` | `getElementMeta__38igTNonRefCountedObjectList<9igContext>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__37igTNonRefCountedObjectList<8igThread>Fv` | `getElementMeta__37igTNonRefCountedObjectList<8igThread>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__29igTObjectList<12igContextExt>Fv` | `getElementMeta__29igTObjectList<12igContextExt>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__33igTObjectList<16igContextExtInfo>Fv` | `getElementMeta__33igTObjectList<16igContextExtInfo>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__23igTObjectList<7igMedia>Fv` | `getElementMeta__23igTObjectList<7igMedia>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__34igTObjectList<17igMemoryFileEntry>Fv` | `getElementMeta__34igTObjectList<17igMemoryFileEntry>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__33igTObjectList<16igMemoryPoolInfo>Fv` | `getElementMeta__33igTObjectList<16igMemoryPoolInfo>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__22igTObjectList<6igInfo>Fv` | `getElementMeta__22igTObjectList<6igInfo>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__35igTObjectList<18igPluginRepository>Fv` | `getElementMeta__35igTObjectList<18igPluginRepository>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__32igTObjectList<15igRegistryValue>Fv` | `getElementMeta__32igTObjectList<15igRegistryValue>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__28igTObjectList<11igDirectory>Fv` | `getElementMeta__28igTObjectList<11igDirectory>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__27igTObjectList<10igDirEntry>Fv` | `getElementMeta__27igTObjectList<10igDirEntry>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__28igTObjectList<11igStringObj>Fv` | `getElementMeta__28igTObjectList<11igStringObj>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__24igTObjectList<8igThread>Fv` | `getElementMeta__24igTObjectList<8igThread>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__30igTObjectList<13igNamedObject>Fv` | `getElementMeta__30igTObjectList<13igNamedObject>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__25igTObjectList<9igLibrary>Fv` | `getElementMeta__25igTObjectList<9igLibrary>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__32igTObjectList<15igStringRefList>Fv` | `getElementMeta__32igTObjectList<15igStringRefList>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__25igTObjectList<9igIntList>Fv` | `getElementMeta__25igTObjectList<9igIntList>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__28igTObjectList<11igMetaField>Fv` | `getElementMeta__28igTObjectList<11igMetaField>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__29igTObjectList<12igMetaObject>Fv` | `getElementMeta__29igTObjectList<12igMetaObject>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__28igTObjectList<11igShortList>Fv` | `getElementMeta__28igTObjectList<11igShortList>Fv` | function | alchemy/alchemy_1169E0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__29igTObjectList<12igController>Fv` | `getElementMeta__29igTObjectList<12igController>Fv` | function | alchemy/alchemy_18D5C0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__32igTObjectList<15igEventProducer>Fv` | `getElementMeta__32igTObjectList<15igEventProducer>Fv` | function | alchemy/alchemy_18D5C0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__45igTNonRefCountedObjectList<15igVisualContext>Fv` | `getElementMeta__45igTNonRefCountedObjectList<15igVisualContext>Fv` | function | alchemy/alchemy_1911B0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__35igTObjectList<18igCustomStateField>Fv` | `getElementMeta__35igTObjectList<18igCustomStateField>Fv` | function | alchemy/alchemy_1911B0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__40igTObjectList<23igCustomStateCollection>Fv` | `getElementMeta__40igTObjectList<23igCustomStateCollection>Fv` | function | alchemy/alchemy_1911B0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__30igTObjectList<13igCustomState>Fv` | `getElementMeta__30igTObjectList<13igCustomState>Fv` | function | alchemy/alchemy_1911B0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__29igTObjectList<12igVertexData>Fv` | `getElementMeta__29igTObjectList<12igVertexData>Fv` | function | alchemy/alchemy_1911B0 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__28igTObjectList<11igVec3fList>Fv` | `getElementMeta__28igTObjectList<11igVec3fList>Fv` | function | alchemy/alchemy_1C9820 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__21igTObjectList<5igRay>Fv` | `getElementMeta__21igTObjectList<5igRay>Fv` | function | alchemy/alchemy_1C9820 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__24igTObjectList<8igVolume>Fv` | `getElementMeta__24igTObjectList<8igVolume>Fv` | function | alchemy/alchemy_1C9820 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__45igTNonRefCountedObjectList<15igRenderPackage>Fv` | `getElementMeta__45igTNonRefCountedObjectList<15igRenderPackage>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__48igTNonRefCountedObjectList<18igAttrStackManager>Fv` | `getElementMeta__48igTNonRefCountedObjectList<18igAttrStackManager>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__41igTNonRefCountedObjectList<11igTransform>Fv` | `getElementMeta__41igTNonRefCountedObjectList<11igTransform>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__35igTNonRefCountedObjectList<6igNode>Fv` | `getElementMeta__35igTNonRefCountedObjectList<6igNode>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__23igTObjectList<7igActor>Fv` | `getElementMeta__23igTObjectList<7igActor>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__36igTObjectList<19igAnimationCombiner>Fv` | `getElementMeta__36igTObjectList<19igAnimationCombiner>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__33igTObjectList<16igAnimationState>Fv` | `getElementMeta__33igTObjectList<16igAnimationState>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__48igTObjectList<31igAnimationCombinerBoneInfoList>Fv` | `getElementMeta__48igTObjectList<31igAnimationCombinerBoneInfoList>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__44igTObjectList<27igAnimationCombinerBoneInfo>Fv` | `getElementMeta__44igTObjectList<27igAnimationCombinerBoneInfo>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__29igTObjectList<12igAppearance>Fv` | `getElementMeta__29igTObjectList<12igAppearance>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__34igTObjectList<17igBlendListRecord>Fv` | `getElementMeta__34igTObjectList<17igBlendListRecord>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__40igTObjectList<23igEnvironmentMapShader2>Fv` | `getElementMeta__40igTObjectList<23igEnvironmentMapShader2>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__28igTObjectList<11igGraphPath>Fv` | `getElementMeta__28igTObjectList<11igGraphPath>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__28igTObjectList<11igAnimation>Fv` | `getElementMeta__28igTObjectList<11igAnimation>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__48igTObjectList<31igAnimationTransitionDefinition>Fv` | `getElementMeta__48igTObjectList<31igAnimationTransitionDefinition>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__43igTObjectList<26igAnimationTransitionPoint>Fv` | `getElementMeta__43igTObjectList<26igAnimationTransitionPoint>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__33igTObjectList<16igAnimationTrack>Fv` | `getElementMeta__33igTObjectList<16igAnimationTrack>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__35igTObjectList<18igAnimationBinding>Fv` | `getElementMeta__35igTObjectList<18igAnimationBinding>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__44igTObjectList<27igModelViewMatrixBoneSelect>Fv` | `getElementMeta__44igTObjectList<27igModelViewMatrixBoneSelect>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__36igTObjectList<19igMorphSequenceData>Fv` | `getElementMeta__36igTObjectList<19igMorphSequenceData>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__27igTObjectList<10igProperty>Fv` | `getElementMeta__27igTObjectList<10igProperty>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__32igTObjectList<15igShaderFactory>Fv` | `getElementMeta__32igTObjectList<15igShaderFactory>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__27igTObjectList<10igSkeleton>Fv` | `getElementMeta__27igTObjectList<10igSkeleton>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__35igTObjectList<18igSkeletonBoneInfo>Fv` | `getElementMeta__35igTObjectList<18igSkeletonBoneInfo>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__36igTObjectList<19igAnimationModifier>Fv` | `getElementMeta__36igTObjectList<19igAnimationModifier>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__22igTObjectList<6igSkin>Fv` | `getElementMeta__22igTObjectList<6igSkin>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__36igTObjectList<19igCompiledTransform>Fv` | `getElementMeta__36igTObjectList<19igCompiledTransform>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__27igTObjectList<10igGeometry>Fv` | `getElementMeta__27igTObjectList<10igGeometry>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__28igTObjectList<11igAttrStack>Fv` | `getElementMeta__28igTObjectList<11igAttrStack>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__27igTObjectList<10igNodeList>Fv` | `getElementMeta__27igTObjectList<10igNodeList>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__22igTObjectList<6igNode>Fv` | `getElementMeta__22igTObjectList<6igNode>Fv` | function | alchemy/alchemy_1DDC30 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__44igTNonRefCountedObjectList<14igMatrixObject>Fv` | `getElementMeta__44igTNonRefCountedObjectList<14igMatrixObject>Fv` | function | alchemy/alchemy_238790 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__27igTObjectList<10igDataPump>Fv` | `getElementMeta__27igTObjectList<10igDataPump>Fv` | function | alchemy/alchemy_238790 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `vfunc58__31igTObjectList<14igMatrixObject>Fv` | `getElementMeta__31igTObjectList<14igMatrixObject>Fv` | function | alchemy/alchemy_238790 | anames2 | igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element class's _Meta (T of ... |
| `func_003A3430` | `actor_markers_update_alpha` | function | game/game_39B9F0 | cdraft11 | after func_003A2460: fades each marker entry (flag 0x200000, actor at 0x17C) to alpha 0 over 30 frames through ... |
| `script_op_4594B0_61` | `script_op_jump_on_element_part_count` | function | game/game_385700 | cdraft11 | counts the present parts of every card of element op[2] and jumps by op[0..1] on the op[3] test against op[4..5], as ... |
| `UnkLight` | `Image2D` | type | - | fold12 | the 0xA8 2D image object of include/game/image2d.h (image2d_init constructs it; image2d_* in game_33D360 act on it ... |
| `UnkLightSlot` | `Image2DSlot` | type | - | fold12 | an Image2DBank slot (image2d.h; __dt__12UnkLightSlotFv), ruling fold11 |
| `UnkRec33D` | `Image2DBankBase` | type | - | fold12 | the image2d bank base (items, usedBits, count; func_0033FF40 builds it, image2d_bank_find_free scans usedBits), ruling ... |
| `bitset_init` | `image2d_bank_base_init` | function | game/game_33D360 | fold12 | fills the Image2DBankBase (items, usedBits, count) for the bank; its only users are the image2d bank (game_33D360) ... |
| `vfunc120__19igPsx2VisualContextFb` | `setLightingEnabled__19igPsx2VisualContextFb` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x120 (pure in igVisualContext) stores its bool in _bLightingEnabled, which getLightingEnabled (0x124) returns ... |
| `vfunc1AC__19igPsx2VisualContextFb` | `setMaterialSpecularState__19igPsx2VisualContextFb` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x1AC stores _materialSpecularState, which getMaterialSpecularState (0x1B0) returns, and passes it to ... |
| `vfunc1B8__19igPsx2VisualContextFb` | `setNormalizeNormalsState__19igPsx2VisualContextFb` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x1B8 stores _bNormalizeNormalsState, which getNormalizeNormalsState (0x1BC) returns; C++ body |
| `vfunc254__19igPsx2VisualContextFb` | `setBlendingEnabled__19igPsx2VisualContextFb` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x254 stores _bBlendingEnabled, which getBlendingEnabled (0x258) returns; forced off by D_0046EA24; C++ body |
| `vfunc278__19igPsx2VisualContextFi` | `setStencilRefVal__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x278 stores _stencilRefVal, which getStencilRefVal (0x27C) returns, and sends its low bit to ig_ps2_gs_set_datm ... |
| `vfunc280__19igPsx2VisualContextF23IG_GFX_STENCIL_FUNCTION` | `setStencilFunc__19igPsx2VisualContextF23IG_GFX_STENCIL_FUNCTION` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x280 stores _stencilFunc, which getStencilFunc (0x284) returns, switching PS2 state 4; C++ body |
| `vfunc2C8__19igPsx2VisualContextFf` | `setClearDepth__19igPsx2VisualContextFf` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x2C8 stores _clearDepth, which getClearDepth (0x2CC) returns, and its GS value _uiClearDepth; C++ body |
| `vfunc340__19igPsx2VisualContextFb` | `setVertexBlendingEnabled__19igPsx2VisualContextFb` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x340 stores _bVertexBlendingEnabled, which getVertexBlendingEnabled (0x344) returns; forced off by D_0046EA28 ... |
| `vfunc358__19igPsx2VisualContextFb` | `setAlphaEnable__19igPsx2VisualContextFb` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x358 stores _alphaEnable, which getAlphaEnable (0x35C) returns; forced off by D_0046EA2C; C++ body |
| `vfunc360__19igPsx2VisualContextF21IG_GFX_ALPHA_FUNCTION` | `setAlphaFunc__19igPsx2VisualContextF21IG_GFX_ALPHA_FUNCTION` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x360 stores _alphaFunc, which getAlphaFunc (0x364) returns, then func_001BD2E0; C++ body |
| `vfunc368__19igPsx2VisualContextFf` | `setAlphaVal__19igPsx2VisualContextFf` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x368 stores _alphaVal, which getAlphaVal (0x36C) returns, then func_001BD2E0; C++ body |
| `vfunc370__19igPsx2VisualContextFb` | `setClippingEnable__19igPsx2VisualContextFb` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x370 stores _clippingEnable, which getClippingEnable (0x374) returns; forced off by D_0046EA30; C++ body |
| `vfunc380__19igPsx2VisualContextFUi` | `setShadingMode__19igPsx2VisualContextFUi` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x380 stores _shadingMode, which getShadingMode (0x384) returns, switching PS2 state 0x11; C++ body |
| `vfunc388__19igPsx2VisualContextFb` | `setCullFaceEnable__19igPsx2VisualContextFb` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x388 stores _cullFaceEnable, which getCullFaceEnable (0x38C) returns; forced off by D_0046EA34; C++ body |
| `vfunc390__19igPsx2VisualContextF21IG_GFX_CULL_FACE_MODE` | `setCullFaceMode__19igPsx2VisualContextF21IG_GFX_CULL_FACE_MODE` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x390 stores _cullFaceMode, which getCullFaceMode (0x394) returns, swapping the PS2 cull state; C++ body |
| `vfunc398__19igPsx2VisualContextFb` | `setDepthTestEnable__19igPsx2VisualContextFb` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x398 stores _depthTestEnable, which getDepthTestEnable (0x39C) returns; forced off by D_0046EA38; C++ body |
| `vfunc3A0__19igPsx2VisualContextFi` | `setDepthTestFunc__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x3A0 stores _depthTestFunc, which getDepthTestFunc (0x3A4) returns, then func_001BD8A0; C++ body |
| `vfunc3A8__19igPsx2VisualContextFb` | `setDepthWrite__19igPsx2VisualContextFb` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x3A8 stores _bDepthWrite, which getDepthWrite (0x3AC) returns, then func_001BD8A0; C++ body |
| `vfunc3B0__19igPsx2VisualContextFi` | `setRenderMode__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x3B0 stores _renderMode, which getRenderMode (0x3B4) returns, and passes 2, 1 or 0 to func_0024D150; C++ body |
| `vfunc3B8__19igPsx2VisualContextFb` | `setFogEnable__19igPsx2VisualContextFb` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x3B8 stores _fogEnable, which getFogEnable (0x3BC) returns; forced off by D_0046EA3C; C++ body |
| `vfunc3C0__19igPsx2VisualContextFf` | `setFogDensity__19igPsx2VisualContextFf` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x3C0 stores _fogDensity, which getFogDensity (0x3C4) returns, then ig_ps2_fog_set_mode; C++ body |
| `vfunc3C8__19igPsx2VisualContextFUi` | `setFogMode__19igPsx2VisualContextFUi` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x3C8 stores _fogMode, which getFogMode (0x3CC) returns, then ig_ps2_fog_set_mode; C++ body |
| `vfunc3D8__19igPsx2VisualContextFf` | `setFogNear__19igPsx2VisualContextFf` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x3D8 stores _fogNear, which getFogNear (0x3DC) returns, then ig_ps2_fog_set_mode; C++ body |
| `vfunc3E0__19igPsx2VisualContextFf` | `setFogFar__19igPsx2VisualContextFf` | function | alchemy/alchemy_1911B0 | aread7 | slot 0x3E0 stores _fogFar, which getFogFar (0x3E4) returns, then ig_ps2_fog_set_mode; C++ body |
| `func_00306850` | `battle_obj_run_msg` | function | game/game_300F70 | bigname1 | battle_obj_update calls it on flag 2 or 4 and it clears both: walks the codes of the message at obj 0x1A4 ... |
| `script_op_415500_3` | `script_op_board_cursor` | function | game/game_2C3500 | bigname1 | per-frame opcode (returns 0x80) that moves the cursor (g_cursor_cell_x/y, board_highlight_show, board_cell_world_height ... |
| `func_0039FF70` | `battle_side_script_update` | function | game/game_39B9F0 | bigname1 | battle_mgr_update calls it with g_side_sub_script while its active byte is set; steps 0-0xC slide the side object in ... |
| `func_00327370` | `board_cursor_move_by_pad` | function | game/game_3239B0 | bigname1 | the cell editors call it each frame: stick or held d-pad moves D_004FE940/D_004FE948 along the camera heading, clamped ... |
| `func_00329340` | `board_markers_update` | function | game/game_3239B0 | bigname1 | game_frame calls it each frame; by g_board_marker_flags bits 0x20/1/2 it shows the g_board_markers entries, places the ... |
| `script_op_415750_3` | `script_op_actor_move_to_cell` | function | game/game_2D2310 | bigname1 | step opcode that animates g_board_actors[g_current_actor] in an arc (anim_start up and down, xform_move_to) to the ... |
| `func_00345820` | `battle_screen_card_stats` | function | game/game_341B00 | bigname1 | g_battle_screen_ops entry 20: builds a scratch actor from the card its operand selects (actor_set_card), applies stat ... |
| `func_00393C50` | `battle_find_card_combos` | function | game/game_38C400 | bigname1 | finds groups of 2, 3 or 5 neighbouring actors of the moving side whose cards match an entry of D_004240C0 (cards from ... |
| `func_003919D0` | `actor_can_use_card_effect` | function | game/game_38C400 | bigname1 | returns 1 when the actor reaches the level and the owner the cost of its card record D_0041AB90 (the AI calls these ... |
| `func_003CFEA0` | `ai_best_walk_move` | function | game/game_3BC880 | bigname1 | ai_choose_walk_move calls it: over the AI move list (0xFC0, count 0x2FC0) it scores each qualifying move of the actor ... |
| `func_003322F0` | `anim_track_set_frame_range` | function | game/game_32E630 | fold13 | AnimTrack slot 0x20 (__vt__9AnimTrack + 0x20): converts the start and end frames to nanoseconds and passes them to ... |
| `func_00331660` | `timed_track_set_frame_range` | function | game/game_32E630 | fold13 | TimedTrack slot 0x20 (__vt__10TimedTrack + 0x20): sets the time to the start frame and the end to the target length at ... |
| `func_003323E0` | `anim_track_setup` | function | game/game_32E630 | fold13 | AnimTrack slot 0x24: calls slot 0x20 with the range, setMode, stores 0x90 and an end time of at least 0 (frames and ... |
| `func_00331780` | `timed_track_setup` | function | game/game_32E630 | fold13 | TimedTrack slot 0x24 (__vt__10TimedTrack + 0x24): calls slot 0x20 and setMode (mode & 3), then stores 0x90 and the end ... |
| `vfunc8C__17igArenaMemoryPoolFUs` | `setAlignment__17igArenaMemoryPoolFUs` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x8C stores _alignment, which getAlignment (0x90) returns, in the arena, malloc, stack and alias pools; C++ body |
| `vfunc94__17igArenaMemoryPoolFUi` | `setElementSize__17igArenaMemoryPoolFUi` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x94 stores _elementSize, which getElementSize (0x98) returns, in all four pools; C++ body |
| `vfunc9C__17igArenaMemoryPoolFUl` | `setMaxSize__17igArenaMemoryPoolFUl` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x9C stores _maxSize (arena: only up to a fixed _size; malloc, alias: always; stack: fails), which 0xA0 returns ... |
| `vfuncA0__17igArenaMemoryPoolFv` | `getMaxSize__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | slot 0xA0 returns _maxSize in the arena, malloc and alias pools (the stack pool its _totalSize); C++ body |
| `vfuncA4__17igArenaMemoryPoolFUi` | `setPreSize__17igArenaMemoryPoolFUi` | function | alchemy/alchemy_1169E0 | aread8 | slot 0xA4 stores _preSize, which 0xA8 returns, and clears _poolPreSized; C++ body |
| `vfuncA8__17igArenaMemoryPoolFv` | `getPreSize__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | slot 0xA8 returns _preSize (the base returns 0); C++ body |
| `vfuncB4__17igArenaMemoryPoolFv` | `getAllocedBytes__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | slot 0xB4 returns _allocedBytes in the arena, malloc and alias pools, next to getAllocedBytesHigh; C++ body |
| `vfuncB8__17igArenaMemoryPoolFv` | `getAllocedBytesWithOverhead__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | slot 0xB8 returns _allocedBytesWithOverhead (arena, malloc), next to getAllocedBytesHighWithOverhead; C++ body |
| `vfunc14C__17igArenaMemoryPoolFv` | `getEventTracker__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x14C returns _eventTracker in every pool (the base NULL); igMemoryPool 0xF8 hands its records to it; C++ body |
| `vfunc150__17igArenaMemoryPoolFP14igEventTracker` | `setEventTracker__17igArenaMemoryPoolFP14igEventTracker` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x150 stores the counted _eventTracker that 0x14C returns; C++ body |
| `vfunc154__17igArenaMemoryPoolFv` | `getPoolIndex__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x154 returns _poolIndex in all four pools (the base computes the same handle from the pool arrays ... |
| `vfunc158__17igArenaMemoryPoolFi` | `setPoolIndex__17igArenaMemoryPoolFi` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x158 stores _poolIndex, which 0x154 returns; func_00152400 calls it at registration; C++ body |
| `vfunc5C__17igArenaMemoryPoolFv` | `getIsAlchemyMemory__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x5C returns _isAlchemyMemory, the bool init stores (arena, stack; malloc and alias return 0); C++ body |
| `vfunc60__17igArenaMemoryPoolFv` | `getRawMemory__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x60 returns _rawMemory, the block init stores (arena, stack; malloc and alias return NULL); C++ body |
| `vfunc174__17igAliasMemoryPoolFP12igMemoryPool` | `setAliasedMemoryPool__17igAliasMemoryPoolFP12igMemoryPool` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x174 stores _aliasedMemoryPool, which getAliasedMemoryPool (0x170) returns, and sets _isReassignable from it; C++ ... |
| `vfunc60__15igPsx2SemaphoreFUi` | `setInitCount__15igPsx2SemaphoreFUi` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x60 stores _initCount, which getInitCount returns, before the kernel semaphore exists; C++ body |
| `vfunc68__15igPsx2SemaphoreFUi` | `setMaxCount__15igPsx2SemaphoreFUi` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x68 stores _maxCount, which getMaxCount returns, before the kernel semaphore exists; C++ body |
| `vfunc70__15igStandardQueueFUi` | `setCapacity__15igStandardQueueFUi` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x70 sets _capacity, which getCapacity returns, resizing the ring buffer; C++ body |
| `vfunc78__15igStandardQueueFUi` | `setMaxCapacity__15igStandardQueueFUi` | function | alchemy/alchemy_1169E0 | aread8 | slot 0x78 sets _maxCapacity, which getMaxCapacity returns; C++ body |
| `vfunc8C__17igAliasMemoryPoolFUs` | `setAlignment__17igAliasMemoryPoolFUs` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc8C__17igArenaMemoryPoolFUs (renamed setAlignment in this block) |
| `vfunc94__17igAliasMemoryPoolFUi` | `setElementSize__17igAliasMemoryPoolFUi` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc94__17igArenaMemoryPoolFUi (renamed setElementSize in this block) |
| `vfunc9C__17igAliasMemoryPoolFUl` | `setMaxSize__17igAliasMemoryPoolFUl` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc9C__17igArenaMemoryPoolFUl (renamed setMaxSize in this block) |
| `vfuncA0__17igAliasMemoryPoolFv` | `getMaxSize__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfuncA0__17igArenaMemoryPoolFv (renamed getMaxSize in this block) |
| `vfuncA4__12igMemoryPoolFUi` | `setPreSize__12igMemoryPoolFUi` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfuncA4__17igArenaMemoryPoolFUi (renamed setPreSize in this block) |
| `vfuncA8__12igMemoryPoolFv` | `getPreSize__12igMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfuncA8__17igArenaMemoryPoolFv (renamed getPreSize in this block) |
| `vfuncB4__17igAliasMemoryPoolFv` | `getAllocedBytes__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfuncB4__17igArenaMemoryPoolFv (renamed getAllocedBytes in this block) |
| `vfuncB8__17igAliasMemoryPoolFv` | `getAllocedBytesWithOverhead__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfuncB8__17igArenaMemoryPoolFv (renamed getAllocedBytesWithOverhead in this block) |
| `vfunc14C__17igAliasMemoryPoolFv` | `getEventTracker__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc14C__17igArenaMemoryPoolFv (renamed getEventTracker in this block) |
| `vfunc150__17igAliasMemoryPoolFP14igEventTracker` | `setEventTracker__17igAliasMemoryPoolFP14igEventTracker` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc150__17igArenaMemoryPoolFP14igEventTracker (renamed setEventTracker in this block) |
| `vfunc154__17igAliasMemoryPoolFv` | `getPoolIndex__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc154__17igArenaMemoryPoolFv (renamed getPoolIndex in this block) |
| `vfunc158__17igAliasMemoryPoolFi` | `setPoolIndex__17igAliasMemoryPoolFi` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc158__17igArenaMemoryPoolFi (renamed setPoolIndex in this block) |
| `vfunc5C__17igAliasMemoryPoolFv` | `getIsAlchemyMemory__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc5C__17igArenaMemoryPoolFv (renamed getIsAlchemyMemory in this block) |
| `vfunc60__17igAliasMemoryPoolFv` | `getRawMemory__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc60__17igArenaMemoryPoolFv (renamed getRawMemory in this block) |
| `vfunc8C__18igMallocMemoryPoolFUs` | `setAlignment__18igMallocMemoryPoolFUs` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc8C__17igArenaMemoryPoolFUs (renamed setAlignment in this block) |
| `vfunc94__18igMallocMemoryPoolFUi` | `setElementSize__18igMallocMemoryPoolFUi` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc94__17igArenaMemoryPoolFUi (renamed setElementSize in this block) |
| `vfunc9C__18igMallocMemoryPoolFUl` | `setMaxSize__18igMallocMemoryPoolFUl` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc9C__17igArenaMemoryPoolFUl (renamed setMaxSize in this block) |
| `vfuncA0__18igMallocMemoryPoolFv` | `getMaxSize__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfuncA0__17igArenaMemoryPoolFv (renamed getMaxSize in this block) |
| `vfuncB4__18igMallocMemoryPoolFv` | `getAllocedBytes__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfuncB4__17igArenaMemoryPoolFv (renamed getAllocedBytes in this block) |
| `vfuncB8__18igMallocMemoryPoolFv` | `getAllocedBytesWithOverhead__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfuncB8__17igArenaMemoryPoolFv (renamed getAllocedBytesWithOverhead in this block) |
| `vfunc14C__18igMallocMemoryPoolFv` | `getEventTracker__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc14C__17igArenaMemoryPoolFv (renamed getEventTracker in this block) |
| `vfunc150__12igMemoryPoolFP14igEventTracker` | `setEventTracker__12igMemoryPoolFP14igEventTracker` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc150__17igArenaMemoryPoolFP14igEventTracker (renamed setEventTracker in this block) |
| `vfunc154__12igMemoryPoolFv` | `getPoolIndex__12igMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc154__17igArenaMemoryPoolFv (renamed getPoolIndex in this block) |
| `vfunc158__12igMemoryPoolFi` | `setPoolIndex__12igMemoryPoolFi` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc158__17igArenaMemoryPoolFi (renamed setPoolIndex in this block) |
| `vfunc5C__17igStackMemoryPoolFv` | `getIsAlchemyMemory__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc5C__17igArenaMemoryPoolFv (renamed getIsAlchemyMemory in this block) |
| `vfunc60__17igStackMemoryPoolFv` | `getRawMemory__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc60__17igArenaMemoryPoolFv (renamed getRawMemory in this block) |
| `vfunc8C__17igStackMemoryPoolFUs` | `setAlignment__17igStackMemoryPoolFUs` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc8C__17igArenaMemoryPoolFUs (renamed setAlignment in this block) |
| `vfunc94__17igStackMemoryPoolFUi` | `setElementSize__17igStackMemoryPoolFUi` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc94__17igArenaMemoryPoolFUi (renamed setElementSize in this block) |
| `vfunc9C__17igStackMemoryPoolFUl` | `setMaxSize__17igStackMemoryPoolFUl` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc9C__17igArenaMemoryPoolFUl (renamed setMaxSize in this block) |
| `vfuncA0__17igStackMemoryPoolFv` | `getMaxSize__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfuncA0__17igArenaMemoryPoolFv (renamed getMaxSize in this block) |
| `vfuncB4__17igStackMemoryPoolFv` | `getAllocedBytes__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfuncB4__17igArenaMemoryPoolFv (renamed getAllocedBytes in this block) |
| `vfuncB8__17igStackMemoryPoolFv` | `getAllocedBytesWithOverhead__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfuncB8__17igArenaMemoryPoolFv (renamed getAllocedBytesWithOverhead in this block) |
| `vfunc14C__17igStackMemoryPoolFv` | `getEventTracker__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc14C__17igArenaMemoryPoolFv (renamed getEventTracker in this block) |
| `vfunc150__18igMallocMemoryPoolFP14igEventTracker` | `setEventTracker__18igMallocMemoryPoolFP14igEventTracker` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc150__17igArenaMemoryPoolFP14igEventTracker (renamed setEventTracker in this block) |
| `vfunc154__18igMallocMemoryPoolFv` | `getPoolIndex__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc154__17igArenaMemoryPoolFv (renamed getPoolIndex in this block) |
| `vfunc158__18igMallocMemoryPoolFi` | `setPoolIndex__18igMallocMemoryPoolFi` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc158__17igArenaMemoryPoolFi (renamed setPoolIndex in this block) |
| `vfunc5C__18igMallocMemoryPoolFv` | `getIsAlchemyMemory__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc5C__17igArenaMemoryPoolFv (renamed getIsAlchemyMemory in this block) |
| `vfunc60__18igMallocMemoryPoolFv` | `getRawMemory__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc60__17igArenaMemoryPoolFv (renamed getRawMemory in this block) |
| `vfunc14C__12igMemoryPoolFv` | `getEventTracker__12igMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc14C__17igArenaMemoryPoolFv (renamed getEventTracker in this block) |
| `vfunc150__17igStackMemoryPoolFP14igEventTracker` | `setEventTracker__17igStackMemoryPoolFP14igEventTracker` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc150__17igArenaMemoryPoolFP14igEventTracker (renamed setEventTracker in this block) |
| `vfunc154__17igStackMemoryPoolFv` | `getPoolIndex__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc154__17igArenaMemoryPoolFv (renamed getPoolIndex in this block) |
| `vfunc158__17igStackMemoryPoolFi` | `setPoolIndex__17igStackMemoryPoolFi` | function | alchemy/alchemy_1169E0 | aread8 | same virtual as vfunc158__17igArenaMemoryPoolFi (renamed setPoolIndex in this block) |
| `func_00396FC0` | `actor_card_effect_can_target` | function | game/game_38C400 | bigname2 | returns 1 when the target passes the tests of the actor's D_0041AB90 record: byte 2 low nibble picks the other owner ... |
| `func_00397640` | `actor_card_effect_target_mask` | function | game/game_38C400 | bigname2 | sets bit i of *mask for each live board actor accepted by func_00396FC0 on an effect range cell (flag 0x40), with ... |
| `func_00398200` | `actor_card_effect_list_targets` | function | game/game_38C400 | bigname2 | same tests as func_00397640 but writes the actor indices to list and their number to *count; script_op_list_fill_roll ... |
| `func_00398D90` | `actor_card_effect_list_targets_at` | function | game/game_38C400 | bigname2 | the list of func_00398200 restricted to the actors standing on cell (x, z) when it has flag 0x40, with types 9, 0xC ... |
| `func_00347F70` | `battle_screen_card_ranges` | function | game/game_341B00 | bigname2 | g_battle_screen_ops entry 21: from the card battle_screen_card_stats would pick, writes the move and attack pattern ... |
| `func_003471F0` | `battle_screen_put_card_effect_text` | function | game/game_341B00 | bigname2 | writes the D_0041AB90 record index and 0x200 + its text halfword 0x0C to the packet (0x1FF twice without a usable ... |
| `func_0034C640` | `script_op_target_status` | function | game/game_34A070 | bigname2 | entry 40 of the op table at 0x417200: the status line (side mark, owner, element and level glyphs, cost and stat ... |
| `script_op_4174A0_33` | `script_op_two_player_setup_menu` | function | game/game_37E970 | bigname2 | both pads (D_00486652, D_004867AA) move their own cursor (D_004934E5/E6) over three values of player 0's record (0x0C ... |
| `func_003A2460` | `hit_waits_update` | function | game/game_39B9F0 | bigname2 | once a frame (actor_markers_update_alpha) steps the command list at 0x08 of each used, unfinished g_hit_waits entry ... |
| `script_op_424660_36` | `script_op_group_combo_anim` | function | game/game_3B1960 | bigname2 | step machine on g_script_subop over the found group D_005051A3/D_005051AA (the card combination group): eight 0x300A6 ... |
| `func_002B2300` | `file_load_start_at` | function | game/game_2AFC10 | cdraft12 | takes a free load slot of the 64 for file index of archive table from an offset into the file, at most maxSize bytes of ... |
| `vfunc54__6igNodeFv` | `getParentCount__6igNodeFv` | function | alchemy/alchemy_1DDC30 | aread9 | igNode slot 0x54: whole body returns _parentList->_count (0 without a list); vfunc78 and vfunc60 use it as the parent ... |
| `vfunc58__6igNodeFi` | `getParent__6igNodeFi` | function | alchemy/alchemy_1DDC30 | aread9 | igNode slot 0x58: whole body returns ((igNode**)_parentList->_data)[index]; vfunc78 walks parents with it up to slot ... |
| `vfunc7C__6igNodeFP6igNode` | `addParent__6igNodeFP6igNode` | function | alchemy/alchemy_1DDC30 | aread9 | igNode slot 0x7C: appends its argument to _parentList; igGroup::vfunc84 calls it on the child with the group before ... |
| `vfunc80__6igNodeFP6igNode` | `removeParent__6igNodeFP6igNode` | function | alchemy/alchemy_1DDC30 | aread9 | igNode slot 0x80: removes its argument from _parentList (find, then func_0013AA20), true when found; igGroup::vfunc24 ... |
| `g_board_markers` | `g_board_marker` | data | data_46E620 | fold14 | one BoardMarker object (0x80 bytes, board_marker_reset memsets it): the marker and cursor entries, the cursor cell and ... |
| `func_003147C0` | `node_tree_clone` | function | game/game_312140 | bigname3 | makes a new object of each node's meta (func_0015D610 on slot 0x50) with its name, copies colour, material and ... |
| `func_00314330` | `node_clone_actor` | function | game/game_312140 | bigname3 | node_tree_clone's igActor case: new igAnimationCombiner, igAppearance and igSkin in the copy, the skin's graph at 0x2C ... |
| `script_op_4174A0_13` | `script_op_turn_order_pick` | function | game/game_378090 | bigname3 | both sides move a cursor (D_005051C0/C1) over eight hidden tiles and pick one (pads D_00486652/D_004867AA, or the ... |
| `script_op_4174A0_16` | `script_op_turn_order_choose` | function | game/game_378090 | bigname3 | winner D_005051CC picks column D_005051CD 0 or 1; the choice sets bit 0 of bits18A (D_0048FF6A), which ... |
| `func_00350A90` | `script_op_turn_order_tiles` | function | game/game_34A070 | bigname3 | draws the eight tiles of the turn-order game on a 4 x 2 grid (0x78 px) by page D_005051C4: hidden, the two picks turned ... |
| `script_op_shuffle_init` | `script_op_turn_order_init` | function | game/game_378090 | bigname3 | shuffles the numbers 0-7 of the eight tiles D_005051B0 for script_op_turn_order_pick and resets its cursors (0 and 7) ... |
| `script_op_shuffle_page_next` | `script_op_turn_order_page_next` | function | game/game_378090 | bigname3 | D_005051C4 += 1; the page of the turn-order game (script_op_turn_order_pick, _choose and _tiles switch on it) |
| `script_op_shuffle_page_set` | `script_op_turn_order_page_set` | function | game/game_378090 | bigname3 | D_005051C4 = op[0]; the page of the turn-order game |
| `D_005051B0` | `g_turn_order_tiles` | data | data_46E620 | bigname3 | eight two-byte tiles of the turn-order game; byte 0 is the hidden number 0-7 (script_op_turn_order_init shuffles it ... |
| `D_005051C4` | `g_turn_order_page` | data | data_46E620 | bigname3 | the step of the turn-order game: the ops _pick, _choose and _tiles switch on it; script_op_turn_order_page_next/_set ... |
| `D_005051CC` | `g_turn_order_winner` | data | data_46E620 | bigname3 | side whose picked number is higher (script_op_turn_order_pick); script_op_turn_order_choose lets it choose first or ... |
| `D_005051C8` | `g_turn_order_cpu_timer` | data | data_46E620 | bigname3 | float seconds until the computer side moves its cursor again in script_op_turn_order_pick/_choose (minus g_frame_time ... |
| `script_op_4243C0_29` | `script_op_card_effect_result` | function | game/game_3A63C0 | bigname3 | switches on the low nibble of the D_0041AB90 record of the current actor (0xFE) card: damage (battle_attack_calc/roll ... |
| `script_op_424320_17` | `script_op_attack_test_menu` | function | game/game_39B9F0 | bigname3 | pad-edited rows of four 3-digit numbers (0-999) and four on/off glyphs (0x147/0x146); start saves them to ... |
| `func_0032C6C0` | `board_mark_sides_around` | function | game/game_32B1C0 | bigname3 | sets every cell kind (0x0E bits 2-3) to 1, then by the actor yaw (xform_get_angles, quarter turns at +-pi/4, +-3pi/4) ... |
| `func_0032D150` | `battle_attack_side` | function | game/game_32B1C0 | bigname3 | board_mark_sides_around(target), then the kind of the attacker cell; script_op_attack_setup and script_op_attack_each ... |
| `func_00312540` | `effect_trail_curve` | function | game/game_312140 | bigname3 | writes steps vec3 points per segment of a cubic through count points, with tangents from the unit directions to the ... |
| `func_00330480` | `track_apply_tint` | function | game/game_32E630 | bigname3 | scales the colours of the track attribute lists 0x30/0x34 (saved at 0x3C) by its RGBA bytes 0x40-0x43 (rgb / 255, alpha ... |
| `func_0032F580` | `track_collect_tint_attrs` | function | game/game_32E630 | bigname3 | adds the igColorAttrs and igMaterialAttrs under a node (igAttrSets, igSimpleShader shader data, igActor objects) to the ... |
| `script_op_424660_41` | `script_op_points_edit_setup` | function | game/game_3B1960 | bigname3 | the pad step between script_op_points_init and script_op_points_store_player: up/down pick one of three rows ... |
| `script_op_415E10_9` | `script_op_attack_show_damage` | function | game/game_2E2C60 | bigname3 | when the attack state hit bit (0x14 bit 0) is set: twelve 2D layer units show the damage (+0x06, or +0x0A on the ... |
| `func_00137230` | `ig_ark_core_set_event_tracker_file_name` | function | alchemy/alchemy_1169E0 | aread10 | copies name (at most 127 characters, empty for NULL or "") into igArkCore::_eventTrackerFileName ... |
| `func_00137280` | `ig_ark_core_set_system_pool_event_tracker_file_name` | function | alchemy/alchemy_1169E0 | aread10 | copies name (at most 127 characters, empty for NULL or "") into igArkCore::_systemPoolEventTrackerFileName ... |
| `func_001372D0` | `ig_ark_core_set_symbols_file_name` | function | alchemy/alchemy_1169E0 | aread10 | copies name (at most 127 characters, empty for NULL) into igArkCore::_symbolsFileName (src/alchemy/alchemy_1169E0.c) |
| `func_00145F90` | `ig_file_set_open_mode` | function | alchemy/alchemy_1169E0 | aread10 | whole body `file->_openMode = mode;` on igFile::_openMode, next to ig_file_set_file_name (src/alchemy/alchemy_1169E0.c) |
| `func_001613B0` | `ig_object_dir_entry_set_type_meta` | function | alchemy/alchemy_1169E0 | aread10 | sets igObjectDirEntry::_typeMeta and _typeMetaName from the meta (src/alchemy/alchemy_1169E0.c) |
| `func_00150E90` | `ig_memory_dir_entry_set_mem_type` | function | alchemy/alchemy_1169E0 | aread10 | sets igMemoryDirEntry::_memType and its _memTypeIndex in the type list D_00470AE8 (src/alchemy/alchemy_1169E0.c) |
| `vfunc58__10igDirEntryFv` | `vfunc58__10igDirEntryFP8igObject` | function | alchemy/alchemy_1169E0 | fold15 | slot 0x58 takes an igObject * (rulings aread8, fold14): igObjectDirEntry's override adds a reference to its first ... |
| `vfunc58__16igObjectDirEntryFv` | `vfunc58__16igObjectDirEntryFP8igObject` | function | alchemy/alchemy_1169E0 | fold15 | igObjectDirEntry slot 0x58: if the object is non-NULL, _refCount++ (the counterpart of slot 0x5C's release) |
| `script_op_4171B0_10` | `script_op_side_script_voice_wait` | function | game/game_378090 | cdraft14 | returns 1 once the side sub-script slot is inactive (D_00505386); otherwise counts down a 250-frame wait (190 when ... |
| `atan2` | `fmod` | function | sdk/sdk | bigname4 | the body is fdlibm fmod: (x*y)/(x*y) NaN path through dpmul/dpdiv, then the bit-by-bit remainder; no atan call |
| `__ieee754_atan2` | `__ieee754_fmod` | function | sdk/sdk | bigname4 | tail target of the wrapper above; fdlibm fmod body |
| `vfunc68__15igParticleArrayFUiUiPif` | `update__15igParticleArrayFUiUiPif` | function | alchemy/alchemy_1911B0 | bigname4 | igParticleArray slot 0x68 (num, offset, status, time): stores the time (0x1C), num and offset (0x38/0x34), status 1/2 ... |
| `vfunc68__13ParticleArrayFUiUiPif` | `update__13ParticleArrayFUiUiPif` | function | game/game_3D4F40 | bigname4 | ParticleArray override of igParticleArray slot 0x68 (update): the same per-particle values, with _loopTime wrapping the ... |
| `func_0035D610` | `board_make_entries_from_nodes` | function | game/game_35A5E0 | bigname4 | parses the names of the children of a stage entry's graph (_E<clip><n>, _O<n>, _A1/_A groups, _S); entry n not yet in ... |
| `func_003B0460` | `ray_probe_test_geometry` | function | game/game_3AC190 | bigname4 | tests the g_ray_probe segment (origin 0x24 to origin + direction 0x30) against the triangles of an igGeometry (lists of ... |
| `func_0035C240` | `board_fade_cursor_blockers` | function | game/game_35A5E0 | bigname4 | marks board entries between the camera and the cursor cell (entry flag 0x100000: entry cell lists 0x170 by camera ... |
| `func_00367E90` | `board_move_highlight_build` | function | game/game_3654B0 | bigname4 | quads over the cells matching the mask written into the attrset at board 0xC4; every caller passes mask 1 (the ... |
| `func_003687C0` | `board_attack_highlight_build` | function | game/game_3654B0 | bigname4 | the code of board_move_highlight_build on the attrset at board 0xBC; every caller passes mask 0x10 (the attack-range ... |
| `script_op_415300_8` | `script_op_board_cam_next_view` | function | game/game_2BB7A0 | bigname4 | steps g_board->cameraMode 11 -> 12 (pitch +10 degrees, distance 150) -> 13 (from above over the grid centre, yaw ... |
| `func_0034E800` | `battle_screen_points_setup_panel` | function | game/game_34A070 | bigname4 | battle screen op 54 (table 0x417200): writes g_point_alloc pointsLeft of 200 and the three rows of ... |
| `func_00377660` | `anim2d_file_queue_alloc` | function | game/game_373860 | read36 | whole body file_queue_alloc_buffer(g_file_queue, 0x600000, 0) != 0; in game_373860's anim2d section, called on g_anim2d ... |
| `func_00377690` | `anim2d_file_queue_free` | function | game/game_373860 | propose1 | whole body file_queue_free(g_file_queue) != 0; the counterpart of anim2d_file_queue_alloc, called on g_anim2d by ... |
| `PartCounts.unk00` | `slotted` | field | - | read48 | per element: script_op_parts_count_by_element counts the present parts with flag12 (slotted) by their card's element |
| `PartCounts.unk08` | `free` | field | - | read48 | per element: the present parts without flag12, counted by script_op_parts_count_by_element |
| `PartCounts.unk18` | `slottedTotal` | field | - | read48 | incremented with slotted[] by script_op_parts_count_by_element |
| `PartCounts.unk1A` | `freeTotal` | field | - | read48 | incremented with free[] by script_op_parts_count_by_element; script_op_jump_unless_free_parts tests it |
| `PartCounts.unk1C` | `markedCount` | field | - | read48 | script_op_shop_toggle_sell adds 1 when it marks a part for sale and takes 1 when it unmarks ... |
| `Board.unkF4` | `highlightAlpha` | field | - | read40 | script_op_move_range_fade_in and script_op_board_highlight_fade_in raise it 0 to 255 at 32/s, the fade-outs lower it ... |
| `AISettings.counts` | `actionBits` | field | - | read31 | script_op_ai_turn ORs the chosen action (1 none, 2 attack, 3 move, 4 other) into it; script_op_415E80_7 shifts it left ... |
| `BattleSound.alt` | `variant` | field | - | read31 | script_op_battle_sound_from_attacker writes 0, _alt writes 1; script op bank 0xFE passes it as the low byte of ... |
| `UnkTransform` | `Transform` | type | - | read41 | an actor's position, rotation, scale and flags (0x34 bytes); xform_reset sets the defaults; the name is free (Alchemy's ... |
| `UnkPose` | `Pose` | type | - | read41 | a Transform and the matrix built from it (xform_build_matrix), the start of stage entries, camera nodes and battle ... |
| `UnkBoardColor` | `BoardColor` | type | - | read23 | RGBA bytes; the board_quad_color_* functions fill four per quad |
| `UnkUnitBlock` | `UnitWave` | type | - | read7 | the 0x10-byte block of a wave unit (layer2d_unit_new_wave); layer2d_draw_wave_unit moves each column by y * sin(value + ... |
| `UnkUnitBlock.x` | `span` | field | - | read7 | layer2d_draw_wave_unit: the phase step across the strip (0x04); unit_wave_set_shape animates it |
| `UnkUnitBlock.y` | `amplitude` | field | - | read7 | layer2d_draw_wave_unit: the factor of the sine (0x08); unit_wave_set_shape animates it |
| `UnkUnitBlock.value` | `phase` | field | - | read7 | layer2d_draw_wave_unit: the sine's start angle (0x0C); unit_wave_set_phase animates it |
| `D_005055C0` | `g_hit_grid` | data | data_46E620 | read40 | the HitGrid (fold16, hitarea.h; tested by hit_grid_test_point) script_op_hit_area_set makes (hit_area_init(1, 2, 8, 9)) ... |
| `UnkActorBase.unk158` | `value` | field | - | read44 | the base of actor_card_price (scaled by the card's nibble, at most 999); battle_side_items_value sums it; the card-list ... |
| `script_op_4157B0_11` | `script_op_parts_reset_starting_set` | function | game/game_2D2310 | bigname5 | clears every item slot (0x2D8), card record level and part record (0xF08), g_money = 1000, then with flag 0x461 (all ... |
| `func_00363BD0` | `board_mark_effect_direction` | function | game/game_35A5E0 | bigname5 | cell flag 0x80 on the chosen direction cell D_004934EF/F0 and the in-range (0x40) cells chained behind it, stopping at ... |
| `func_00364D60` | `board_effect_direction_update` | function | game/game_35A5E0 | bigname5 | clears cell flag 0x80 and runs board_mark_effect_direction passes 0 and 1 for a card of record kind 3 (the direction ... |
| `script_op_4594B0_38` | `script_op_shop_list_build` | function | game/game_385700 | bigname5 | fills g_shop_card_list from the stock counts at flags 0x600 + card * 3 (restocked from message-table card lists by game ... |
| `script_op_4594B0_66` | `script_op_card_model_spin` | function | game/game_385700 | bigname5 | turns the stage entry and the actor of op[1] by 0.04 rad of yaw per call, placed and scaled by the card's fit record ... |
| `func_00361BA0` | `board_grid_make_model` | function | game/game_35A5E0 | bigname5 | igAttrSet (blend, texture, lighting off) with an igGeometry of board_grid_build_mesh's triangles, vertex-coloured by ... |
| `func_003654D0` | `board_make_border` | function | game/game_3654B0 | bigname5 | igAttrSet with four quads at height 5 reaching 300 units out from each edge of the current grid, in the board's colour ... |
| `func_003AFC80` | `geom_tri_push_sphere` | function | game/game_3AC190 | bigname5 | unit normal by cross product, plane distance (vec3_plane_distance) and crossing time (func_003D7470); returns -1 out of ... |
| `func_003D7470` | `geom_sphere_plane_time` | function | game/game_3D6B00 | bigname5 | root t of (a t + c)^2 = r^2: when the centre moving from `to` toward `from` comes within the radius of the plane ... |
| `vfunc68__19igPsx2ParticleArrayFUiUiPif` | `update__19igPsx2ParticleArrayFUiUiPif` | function | alchemy/alchemy_1911B0 | orchestrator | the PS2 override of igParticleArray slot 0x68 (update, bigname4); its row lets the family rename go through |
| `vfunc70__16igPsx2ScissorExtFb` | `setScissorEnable__16igPsx2ScissorExtFb` | function | alchemy/alchemy_1911B0 | aread11 | slot 0x70 (pure in igScissorExt) stores its bool in _scissorEnable, which getScissorEnable (0x74) returns, then sends ... |
| `func_001BD340` | `ig_psx2_visual_context_set_matrix_optimization_enable` | function | alchemy/alchemy_1911B0 | aread11 | stores igPsx2VisualContext::_matrixOptimizationEnable, which ig_psx2_visual_context_get_matrix_optimization_enable ... |
| `func_001C4F20` | `ig_psx2_visual_context_set_current_texture_projective_state` | function | alchemy/alchemy_1911B0 | aread11 | stores igPsx2VisualContext::_currentTextureProjectiveState[unitID], which ... |
| `func_001BE0D0` | `ig_psx2_visual_context_set_color_clamp_state` | function | alchemy/alchemy_1911B0 | aread11 | stores igPsx2VisualContext::_colorClampState (counter D_0047205C) and calls ig_ps2_gs_set_colclamp with it |
| `func_001BE130` | `ig_psx2_visual_context_set_alpha_blending_control` | function | alchemy/alchemy_1911B0 | aread11 | stores igPsx2VisualContext::_alphaBlendingControl (counter D_00472060) and calls ig_ps2_gs_set_pabe with it |
| `func_001BE160` | `ig_psx2_visual_context_set_alpha_blending_correction` | function | alchemy/alchemy_1911B0 | aread11 | stores igPsx2VisualContext::_alphaBlendingCorrection (counter D_00472064) and calls ig_ps2_gs_set_fba with it |
| `func_001BE280` | `ig_psx2_visual_context_set_dither_matrix` | function | alchemy/alchemy_1911B0 | aread11 | stores igPsx2VisualContext::_ditherMatrix (counter D_00472070) and calls ig_ps2_gs_set_dimx with it |
| `func_001BDFA0` | `ig_psx2_visual_context_set_color_scaler_state` | function | alchemy/alchemy_1911B0 | aread11 | stores igPsx2VisualContext::_colorScalerState (counter D_00472054) and sends it with _colorScalerValue to func_0023F310 |
| `func_001BE000` | `ig_psx2_visual_context_set_color_scaler_value` | function | alchemy/alchemy_1911B0 | aread11 | stores igPsx2VisualContext::_colorScalerValue (counter D_00472058) and sends it with _colorScalerState to func_0023F310 |
| `func_001BDB80` | `ig_psx2_visual_context_set_render_sides` | function | alchemy/alchemy_1911B0 | aread11 | whole body stores igPsx2VisualContext::_renderSides, counting an unchanged value in D_00472038 |
| `func_001BE2B0` | `ig_psx2_visual_context_set_multi_pass_num` | function | alchemy/alchemy_1911B0 | aread11 | stores igPsx2VisualContext::_bMultiPassNum (counter D_00472074), sends it to func_00251DD0 and sets PS2 state 0x17 only ... |
| `UnkBattleState` | `BattleState` | type | - | fold17 | the battle state block at g_battle_state (0x2868 bytes; its copies at g_battle_state_copies and D_00493358 have the ... |
| `UnkPlayer.unk00` | `points` | field | - | fold17 | a player's points: game_37E970 adds the gain at 0x04 and clamps the sum to 0x02 (script_op_points_add_gain) ... |
| `UnkPlayer.unk02` | `pointsBound` | field | - | fold17 | the upper bound of points (the clamp in game_37E970's points opcodes) |
| `D_0048FF78` | `g_battle_cards` | data | data_46E620 | orchestrator | g_battle_state.cards (0x48FDE0 + 0x198) under its own label: battle_card_add/battle_card_remove address it so (ruling ... |
| `Board.refC4` | `moveRangeTemplate` | field | - | bigname6 | the model board_move_highlight_build re-heights per cell; board_clear removes it from g_scene (kind 9) |
| `Board.refBC` | `attackRangeTemplate` | field | - | bigname6 | the model board_attack_highlight_build re-heights per cell, the same code as the move one over this template |
| `Board.refC0` | `moveRangeHighlight` | field | - | bigname6 | every store is board_move_highlight_build's result (board_update, board_move_range_show ... |
| `Board.refB8` | `attackRangeHighlight` | field | - | bigname6 | every store is board_attack_highlight_build's result (board_update, script_op_board_new_ref ... |
| `func_00300FB0` | `snd_cmd_bank_load` | function | game/game_300F70 | bigname6 | sound command kind 0x08 (g_snd_cmd_handlers entry 8): loads archive 0x1E entry id into bank slot byte 2 over six steps ... |
| `func_00334030` | `clip_poll_load` | function | game/game_32E630 | bigname6 | stage_update calls it each frame for all 320 clips: with flag 4 (file open) it reads the file's ... |
| `func_00300430` | `snd_cmd_voice_song_load` | function | game/game_2FC0B0 | bigname6 | sound command kind 0x02 (g_snd_cmd_handlers entry 2, queued for song groups below 0x80 before kind 0x03): stops the ... |
| `func_00300B60` | `snd_cmd_voice_song_play` | function | game/game_2FC0B0 | bigname6 | sound command kind 0x03 (entry 3, queued right after kind 0x02): sets g_snd_voice_song's status to 0x81 (the playing ... |
| `script_op_424660_45` | `script_op_name_entry_input` | function | game/game_3B1960 | bigname6 | the name entry screen's pad input: arrows move the cursor on the 17 x 5 letter grid D_00416BC0 (D_004934E6/E7), 0x4000 ... |
| `func_00344590` | `script_op_cell_bonus_stat_diffs` | function | game/game_341B00 | bigname6 | writes the change of g_current_actor's stats 0x142 and 0x144 between a copy without and a copy with the cursor cell's ... |
| `func_002FFC60` | `snd_cmd_driver_song_load` | function | game/game_2FC0B0 | bigname6 | sound command kind 0x00 (g_snd_cmd_handlers entry 0, queued for song groups from 0x80 before kind 0x01 ... |
| `func_00395310` | `actor_effect_mark_update` | function | game/game_38C400 | bigname6 | shows the mark of the actor's timed effect (info 0x18 kind, counter 0x1C) as a stage entry with flag 0x800000 owned ... |
| `UnkPlayer.unk11` | `element` | field | - | orchestrator | game_39B9F0 copies an element (0..7) into it and g_element_glyph is indexed by it (fold18) |
| `D_004906B9` | `g_player_element` | data | data_46E620 | orchestrator | g_battle_state.players[0].element under its own label: script_op_side_colour_name addresses it so (ruling fold18) |
| `func_003C6C40` | `ai_plan_hit_area_walk` | function | game/game_3BC880 | cdraft15 | ai_decide_queued_order's planner for vars.unk149 == 4: queues the walk move whose four neighbour cells score highest by ... |
| `func_003133E0` | `datapump_info_copy_node_pumps` | function | game/game_312140 | bigname7 | for each pump of getDataPumpList(arg1) whose _destObj is arg0: instantiateFromPool a new igDataPump, a new interface of ... |
| `func_0039A810` | `actor_attached_node_update` | function | game/game_38C400 | bigname7 | called per frame while actor 0x1B8 is set (the igTransform script_op_4243C0_54 finds under the actor with a ray probe ... |
| `script_op_424660_37` | `script_op_actor_place_card_model` | function | game/game_3B1960 | bigname7 | moves, turns and scales an actor (actor_resolve_code) to its card's row of the per-card tables D_00424720/D_004249E0 ... |
| `script_op_4171B0_8` | `script_op_actor_command_menu` | function | game/game_378090 | bigname7 | builds an option mask from g_current_actor's card bits, points, actor_can_use_card_effect and actor_cell_rule_met; on ... |
| `script_op_417480_5` | `script_op_song_select_menu` | function | game/game_378090 | bigname7 | cursor over 51 entries in rows of four; confirm turns queued song commands (kinds 0x00-0x03) into 0x0F, sets the song ... |
| `func_003543B0` | `script_op_part_list_status` | function | game/game_353BD0 | bigname7 | message text of the part g_part_list[g_actor_set.menu.index]: number, element, level, exp, stats, cost and patterns of ... |
| `func_0034F8D0` | `script_op_card_list_rows` | function | game/game_34A070 | bigname7 | message text of the four visible rows of the card list D_004933B0 (window D_004934D4, cursor D_004934D2) with each ... |
| `D_005040F8` | `g_actor_menu_options` | data | data_46E620 | bigname7 | option bits script_op_actor_command_menu builds for g_current_actor; the chosen row's bit number is the ... |
| `D_005040F0` | `g_actor_menu_option_count` | data | data_46E620 | bigname7 | the number of bits set in g_actor_menu_options, given to the menu as its row count |
| `func_002A9E20` | `game_draw_frame` | function | game/game_2A7270 | bigname7 | main calls it each loop right after game_frame; its body is the frame's draw calls (scene_rebuild_traversals ... |
| `func_00353190` | `script_op_part_list_rows` | function | game/game_34A070 | bigname7 | message text of up to four rows of g_part_list from D_004934D4 with cursor and count: card number, price ... |
| `script_op_4243C0_25` | `script_op_actor_hp_drop` | function | game/game_3A63C0 | bigname7 | animates the info hp of the attacker or target (operand) from its value to that value less the attack state's loss (at ... |
| `func_00313CF0` | `node_clone_simple_shader` | function | game/game_312140 | bigname7 | node_tree_clone calls it for igSimpleShader nodes; makes a new igShaderData whose per-pass attribute lists copy the ... |
| `func_00302FC0` | `snd_cmd_voice_song` | function | game/game_300F70 | bigname7 | sound command kind 0x15 (g_snd_cmd_handlers entry 21): snd_cmd_song's switch on byte 1 applied to g_snd_voice_song (0 ... |
| `func_00301DB0` | `snd_cmd_voice_play` | function | game/game_300F70 | bigname7 | sound command kind 0x0C (g_snd_cmd_handlers entry 12, the voice command script ops queue): waits for the playing voice ... |
| `func_0034F160` | `script_op_points_edit_status` | function | game/game_34A070 | bigname7 | message text of the points editor: for three player stats (0x1E cap 400, 0x20 cap 999, 0x1D cap 100) the value now and ... |
| `func_00337FF0` | `entry_apply_tint` | function | game/game_337FF0 | bigname7 | track_apply_tint on the entry's track 0xCC, then animates its colour node (0x10C->0x58) to the track's RGBA bytes at ... |
| `func_003A50D0` | `hit_grid_flood` | function | game/game_39B9F0 | cdraft16 | walks the hit grid from a point to its four neighbours while depth >= 0 inside the rectangle, toggling each cell ... |
| `func_00358AF0` | `script_op_part_count_percent` | function | game/game_353BD0 | cdraft16 | message handler (pkt, num): 0xD or 0xE by g_battle_player, then g_part_counts unk1E * 100 / unk20, unk1E and unk20 as ... |
| `func_00300F30` | `snd_cmd_song_ramp` | function | game/game_2FC0B0 | bigname10 | sound command kind 0x06 (g_snd_cmd_handlers entry 6, queued by script_op_song_set_tempo): calls the voice song ramp ... |
| `func_00302900` | `snd_cmd_driver_song_ramp` | function | game/game_300F70 | bigname10 | sound command kind 0x12 (entry 18): on status 0x81 sets the driver song time (bits 8-23), target (bits 0-6) and 0x0C ... |
| `func_00303620` | `snd_cmd_voice_song_ramp` | function | game/game_300F70 | bigname10 | sound command kind 0x16 (entry 22): the same on g_snd_voice_song (fields 0x08/0x0A/0x0C, status 0x82/0x83 for ... |
| `func_003A3680` | `board_actor_squares_create` | function | game/game_39B9F0 | bigname10 | builds an igAttrSet (blend 0x40000000 or 0x20000000 by mode, texture of g_layer2d unit 0xC4) holding a 10x10 textured ... |
| `func_003A3C30` | `board_top_view_enter` | function | game/game_39B9F0 | bigname10 | called by script_op_board_cam_next_view on its state 12 -> 13 change, the view from above (pitch 90 degrees); fades the ... |
| `func_003A4260` | `board_top_view_leave` | function | game/game_39B9F0 | bigname10 | called by script_op_board_cam_next_view on 13 -> 14: clears flag 0x483 and sets the board groups and actors back to ... |
| `func_002B41A0` | `camera_node_draw_border` | function | game/game_2B2C00 | bigname10 | with CamNode flags 4 and 0x100000, drops repeated points of 0x17C, offsets each edge by the width at 0x18C along its ... |
| `func_0031F1A0` | `layer2d_draw_number_pop` | function | game/game_31DE60 | bigname10 | draws a value digit by digit (powers of ten from D_00416AE0, leading zeros hidden and the number re-centred) with two ... |
| `script_op_415E10_10` | `script_op_actor_remove_effect` | function | game/game_2E2C60 | bigname10 | creates stage entry 0x300C2, places it on the actor of code op[0] (entry_place_in_frame), hides the actor (actor_show ... |
| `script_op_4243C0_0` | `script_op_board_stage_entry_set` | function | game/game_39B9F0 | bigname10 | step 0 of jtbl_004243C0: creates stage entry 0x1A0000 \| op[1] into g_board 0xC8 (unkC8), then turns its depth writes ... |
| `func_002FD1B0` | `snd_voice_songs_stream` | function | game/game_2FC0B0 | bigname10 | snd_update calls it each frame: for both g_snd_voice_songs (group < 0x80, status 0x80-0x85) sends a filled stream half ... |
| `script_op_4243C0_1` | `script_op_board_stage_entry_switch` | function | game/game_39B9F0 | bigname10 | step 1 of jtbl_004243C0, by op[0]: 1 puts the g_board 0xC8 stage entry at g_current_actor and fades it in and the board ... |
| `script_op_415470_0` | `script_op_stage_entry_load` | function | game/game_2C3500 | bigname10 | entry 0 of the stage opcode table D_00415470: makes a stage entry with id special_id_get(op[0..1]) from ... |
| `script_op_4152E0_1` | `script_op_card_image_load` | function | game/game_2BB7A0 | bigname10 | entry 1 of jtbl_004152E0: picks a card id by code[2] (battle state records, actor info ids, lists), adds the player ... |
| `func_0035F950` | `board_cell_quads_create` | function | game/game_35A5E0 | bigname10 | script_op_board_load stores its result at g_board 0x80: an igAttrSet with one 10x10 four-vertex strip per cell of ... |
| `func_0035FE40` | `board_attack_range_template_create` | function | game/game_35A5E0 | bigname10 | script_op_board_load stores it as attackRangeTemplate (0xBC), the template board_attack_highlight_build copies ... |
| `func_00360360` | `board_move_range_template_create` | function | game/game_35A5E0 | bigname10 | script_op_board_load stores it as moveRangeTemplate (0xC4), the template board_move_highlight_build copies: per-cell ... |
| `func_00360860` | `board_grid_lines_create` | function | game/game_35A5E0 | bigname10 | script_op_board_load stores it at g_board 0x84: per cell a five-vertex line strip (geomattr_create primitive 2) round ... |
| `func_0030B290` | `msg_buf_put_signed_number` | function | game/game_30A050 | bigname10 | appends a signed value to a MsgBuf (write position 0x04, data 0x10) by flags: digit count in bits 0-6, 0x400 hex ... |
| `func_003B99D0` | `anim2d_key_msg_battle_objs_move` | function | game/game_3B8680 | bigname10 | Anim2D key message 2 (next to anim2d_key_msg_window_flags and the other anim2d_key_msg_ handlers): moves the battle ... |
| `func_00343610` | `msg_field_save_entry_details` | function | game/game_341B00 | bigname10 | last g_msg_field_handlers entry: for save entry (object - 4) + 3 * D_0050A25C of g_save_image (the numbering of ... |
| `script_op_4594B0_39` | `script_op_shop_toggle_mark` | function | game/game_385700 | bigname10 | toggles bit 1 of the cursor item of g_shop_card_list, updating the marked count (g_part_counts 0x1C) and total ... |
| `D_004934D8` | `g_shop_marked_total` | data | data_46E620 | bigname10 | the summed g_card_data 0x0E prices of the marked shop items: script_op_shop_toggle_mark adds and subtracts them and ... |
| `script_op_415F10_0` | `script_op_edit_pick_number` | function | game/game_2E7D50 | bigname10 | debug editor (game_2E7D50, with the script_op_edit_ opcodes): pad changes a number 0..99 shown in window 0 ... |
| `script_op_424660_11` | `script_op_side_level_sum_transfer` | function | game/game_3B1960 | bigname10 | animates g_side_level_sum down to 0 over 60 frames while each live actor of the active side below level 9 counts its ... |
| `func_00375A80` | `anim2d_update_battle_obj` | function | game/game_373860 | bigname8 | slot-mode counterpart of anim2d_release_battle_obj: creates the g_battle_mgr object 0xCC at the corners of instance ... |
| `script_op_415250_22` | `script_op_anim2d_refresh_battle_obj` | function | game/game_2BB7A0 | bigname8 | sets animation op[0]'s flag 0x1000 (func_00375A80 then runs the 0xD4 callback) and calls func_00375A80 at once when ... |
| `func_00358D70` | `script_op_part_list_full` | function | game/game_353BD0 | bigname8 | message text (0x417200 table entry 133) of all of g_part_list up to 28 entries: frame glyphs in the colour D_004934E5 ... |
| `func_003581B0` | `script_op_side_part_list_window` | function | game/game_353BD0 | bigname8 | message text (0x417200 table entry 130): up to six rows of g_part_list for side g_battle_player from top D_004934D4 ... |
| `func_00369FD0` | `board_tile_bit3_outlines_build` | function | game/game_3654B0 | bigname8 | geometry of grey five-point strips round the cells whose tile has TileDef bit 3 (all cells under game flag 0x42D), at ... |
| `func_0033DD40` | `image2d_rect_blend_colors` | function | game/game_33D360 | bigname8 | sets a rectangle's four corner colours (0x58) to the bilinear mix of the object's four corner colours at its edges over ... |
| `func_00352650` | `script_op_shop_card_list_rows` | function | game/game_34A070 | bigname8 | message text (0x417200 table entry 83): "cursor + 1 / count", arrows, and four rows of g_shop_card_list through ... |
| `func_003339E0` | `clip_read_infos` | function | game/game_32E630 | bigname8 | loader-thread job 3 (stage_loader_job_run): reads an open clip file's igDataPumpInfo, igActorInfo, igSceneInfo and ... |
| `func_003374A0` | `stage_entry_update` | function | game/game_32E630 | bigname8 | per-frame update of a built stage entry chain from stage_update: track end handling (flags 0x20000 hide, 0x40000) ... |
| `script_op_424660_24` | `script_op_add_marked_actor_parts` | function | game/game_3B1960 | bigname8 | adds a part of each actor marked by bit 1 of 0x134 (first free of the card's five part records, first free of the 50 ... |
| `UnkActorBlock` | `ActorSelection` | type | - | typename2 | include/game/actor.h; D_00503230, the 0x18 bytes after g_board_actors: the current actor's index (every script op on ... |
| `UnkColor` | `ColorRGBA` | type | - | typename2 | include/game/color.h; four bytes r, g, b, a: a track's colour at 0x40, the board's saved colours, the 2D layer's colour ... |
| `UnkCamSlots` | `CamNodes` | type | - | typename2 | include/game/stage.h; g_camera_nodes: six CamNode pointers and the current node's number (camera_nodes_init ... |
| `UnkKey` | `Anim2DKey` | type | - | typename2 | game_36EB00 only; a timed key of a 2D animation read from the script stream by anim2d_key_read (format 0-7), sorted by ... |
| `UnkKeyHeader` | `Anim2DKeyHeader` | type | - | typename2 | game_36EB00 only; a 2D animation key's header byte: its value type (5 bits) and data byte count (3 bits) |
| `UnkKeyInfo` | `Anim2DKeyInfo` | type | - | typename2 | game_36EB00 only; what anim2d_key_read_format3 and _format7 read in front of a key's value |
| `UnkKeyArg` | `Anim2DKeyArg` | type | - | typename2 | game_36EB00 only; what anim2d_key_read_format4 and _format6 read in front of a key's value, by key type |
| `UnkActor` | `Actor` | type | - | typename1 | one of the 32 battle actors at g_board_actors (0x240 bytes): transform, matrix, entry, owner, card info at 0x130; every ... |
| `UnkActorBase` | `ActorBase` | type | - | typename1 | the first 0x210 bytes of an actor, the base class with the out-of-line constructor at 0x2D77C0 that the game's stack ... |
| `UnkActorInfo` | `ActorInfo` | type | - | typename1 | the 0x28-byte record an actor points to at 0x130 (its `info`): card id, owner, level, exp, hp, board x/z; 32 of them at ... |
| `UnkPlayer` | `BattlePlayer` | type | - | typename1 | a player record of the battle state (0x54 from 0x8C8, indexed by g_battle_player): points, gain, element, money |
| `UnkPlayerBits` | `BattlePlayerBits` | type | - | typename1 | the flag byte at BattlePlayer + 0x1C (script_op_battle_init clears bits 2-7) |
| `UnkDuelist` | `Duelist` | type | - | typename1 | the full 0x54-byte duelist record from g_battle_state + 0x8A0: the name, then the BattlePlayer fields 0x28 on ... |
| `UnkBattleVars` | `BattleVars` | type | - | typename1 | the first 0x198 bytes of the battle state (its `vars` member) that script_op_context_save saves: game flags, stage ... |
| `UnkBattleCard` | `BattleCard` | type | - | typename1 | a 10-byte card record of the battle state (32 at 0x198): present bit, exp, level, 9-bit card id; battle_card_add and ... |
| `UnkBattleItem` | `BattleItem` | type | - | typename1 | a 4-byte item record of the battle state (50 at 0x2D8): present bit, 9-bit id, level; battle_item_take, battle_item_free |
| `UnkBattlePart` | `BattlePart` | type | - | typename1 | a 2-byte card part record of the battle state (0x578 at 0xF08, five per card): present bit; battle_part_free ... |
| `UnkTexture` | `Texture` | type | - | typename1 | a texture cut from an image with its CLUTs (0x28): texture_cut_image, texture_set_cluts, texture_release; constructor ... |
| `UnkSprite` | `Sprite` | type | - | typename1 | the 0xB0-byte sprite of game_31DE60: corners, size, texture size, colours, two vertex arrays; sprite_init ... |
| `UnkOptions` | `ScriptOptions` | type | - | typename1 | the type of g_script_options: the event scripts' skip-wait and skip-text bits (script_op_msg_wait_page_end ... |
| `UnkSettings` | `Settings` | type | - | typename1 | the type of g_settings, the settings byte the settings menu toggles (game_378090: window menu 13 toggles bits 0-2) ... |
| `UnkMenuState` | `MenuState` | type | - | typename1 | the shop and menu list state at g_actor_set.menu (D_004934D0): list index, count, a 64-bit amount, small values |
| `UnkPlayer.unk18` | `turnTimer` | field | - | typename1 | the turn timer: battle_player_timer_update adds g_frame_time to it each frame and resets it at the character's time ... |
| `UnkPlayer.unk10` | `character` | field | - | typename1 | indexes g_player_char_data (battle_player_timer_update reads the other player's character record for its time and ... |
| `func_00300EB0` | `snd_cmd_loaded_song_volume` | function | game/game_2FC0B0 | bigname9 | sound command kind 0x04 (g_snd_cmd_handlers entry 4): snd_cmd_voice_set_volume (kind 0x14) when the loaded song group ... |
| `func_00300EF0` | `snd_cmd_loaded_song` | function | game/game_2FC0B0 | bigname9 | sound command kind 0x05 (entry 5): snd_cmd_voice_song (kind 0x15) for a loaded voice song, snd_cmd_song (kind 0x11) for ... |
| `func_003D2CD0` | `ai_path_map` | function | game/game_3BC880 | bigname9 | fills a w*h map per cell with the cell it is best reached from (0xFFFF none) and the cost round<<12 + summed \|dx\|+\|dy\| ... |
| `script_op_424660_21` | `script_op_pick_list_build` | function | game/game_3B1960 | bigname9 | fills D_004933B0 with the actors 17-31 of owner 1 with info bit 4, sets g_menu_pick_count 0 and g_menu_pick_max from ... |
| `D_004242C0` | `g_battle_pick_max` | data | data_416C18 | bigname9 | indexed by the battle number (g_battle_state + 0x149) in script_op_424660_21 to give g_menu_pick_max, the pick limit |
| `script_op_424B70_5` | `script_op_jump_by_move_stat_change` | function | game/game_3B1960 | bigname9 | builds two scratch copies of actor op[0] with stats at its prev position (0x80/0x88) and its current one ... |
| `script_op_4157B0_36` | `script_op_actor_swap_hp_variant` | function | game/game_2D9980 | bigname9 | op[0] 2 tests whether the actor's HP percent (after the attack damage) crossed 50% against info 0x11 state; 1 creates ... |
| `D_00493870` | `g_hp_variant_entry` | data | data_46E620 | bigname9 | only user script_op_4157B0_36: the stage entry it creates for the HP variant (stage_entry_create), -1 when none |
| `D_00493878` | `g_hp_variant_state` | data | data_46E620 | bigname9 | only user script_op_4157B0_36: 2 or 0 by the HP test, stored into the state bits of info byte 0x11 at the rebind |
| `script_op_415F10_20` | `script_op_edit_board_entry_anim` | function | game/game_2E7D50 | bigname9 | board editor step (0xFC table): pad 0x10/0x40 pick an index of g_board's entry list (0xE0, mod 200), 0x4000 starts the ... |
| `D_0049BB00` | `g_edit_board_entry_index` | data | data_46E620 | bigname9 | only user script_op_415F10_20: the board entry index it steps with the pad (0-199) and shows |
| `D_0049BB08` | `g_edit_board_entry_inited` | data | data_46E620 | bigname9 | only user script_op_415F10_20: set to 1 the first time it runs, when it clears g_edit_board_entry_index |
| `script_op_415300_50` | `script_op_camera_turn_relative_to_actor` | function | game/game_2BFB00 | bigname9 | turns g_camera (xform_turn_to_angles_wrapped, the shorter way round) to the angles op[1..6] / 1000 less actor op[0]'s ... |
| `func_003CA640` | `ai_plan_attack_target` | function | game/game_3BC880 | bigname9 | best battle_attack_calc_at damage per attacker/target pair of the side from ai->moves (flags 1\|4), tries every ... |
| `func_003CB8F0` | `ai_choose_exchange_move` | function | game/game_3BC880 | bigname9 | scores each live move of the actor: 10000 + its damage percent of the target hp (battle_attack_calc_at) + the threat ... |
| `vfunc5C__6igNodeFv` | `hasChildren__6igNodeFv` | function | alchemy/alchemy_1DDC30 | avname1 | igNode slot 0x5C: false for a plain node; igGroup's override returns _childList's count > 0 (the only override) |
| `vfunc5C__7igGroupFv` | `hasChildren__7igGroupFv` | function | alchemy/alchemy_1DDC30 | avname1 | override of vfunc5C__6igNodeFv (same slot, see its row) |
| `vfunc68__6igNodeFib` | `setFlagBits__6igNodeFib` | function | alchemy/alchemy_1DDC30 | avname1 | igNode slot 0x68 (flags, on): ORs flags into _flags when on is true and clears them otherwise; igGeometry's override ... |
| `vfunc68__10igGeometryFib` | `setFlagBits__10igGeometryFib` | function | alchemy/alchemy_1DDC30 | avname1 | override of vfunc68__6igNodeFib (same slot, see its row) |
| `vfunc70__6igNodeFv` | `getDefaultFlags__6igNodeFv` | function | alchemy/alchemy_1DDC30 | avname1 | igNode slot 0x70: the _flags bits a new node turns on, read only by igNode's slot 0x20 (setFlagBits(vfunc70(), true) ... |
| `vfunc70__10igLightSetFv` | `getDefaultFlags__10igLightSetFv` | function | alchemy/alchemy_1DDC30 | avname1 | override of vfunc70__6igNodeFv (same slot, see its row) |
| `vfunc70__11igTransformFv` | `getDefaultFlags__11igTransformFv` | function | alchemy/alchemy_1DDC30 | avname1 | override of vfunc70__6igNodeFv (same slot, see its row) |
| `vfunc64__6igNodeFPC11igMatrix44f` | `applyMatrix__6igNodeFPC11igMatrix44f` | function | alchemy/alchemy_1DDC30 | avname1 | igNode slot 0x64 (matrix): bakes the matrix into what the node holds; empty in igNode, igGroup passes it to each ... |
| `vfunc64__10igGeometryFPC11igMatrix44f` | `applyMatrix__10igGeometryFPC11igMatrix44f` | function | alchemy/alchemy_1DDC30 | avname1 | override of vfunc64__6igNodeFPC11igMatrix44f (same slot, see its row) |
| `vfunc64__7igGroupFPC11igMatrix44f` | `applyMatrix__7igGroupFPC11igMatrix44f` | function | alchemy/alchemy_1DDC30 | avname1 | override of vfunc64__6igNodeFPC11igMatrix44f (same slot, see its row) |
| `vfunc64__10igLightSetFPC11igMatrix44f` | `applyMatrix__10igLightSetFPC11igMatrix44f` | function | alchemy/alchemy_1DDC30 | avname1 | override of vfunc64__6igNodeFPC11igMatrix44f (same slot, see its row) |
| `vfunc64__15igMorphInstanceFPC11igMatrix44f` | `applyMatrix__15igMorphInstanceFPC11igMatrix44f` | function | alchemy/alchemy_1DDC30 | avname1 | override of vfunc64__6igNodeFPC11igMatrix44f (same slot, see its row) |
| `vfunc64__11igTransformFPC11igMatrix44f` | `applyMatrix__11igTransformFPC11igMatrix44f` | function | alchemy/alchemy_1DDC30 | avname1 | override of vfunc64__6igNodeFPC11igMatrix44f (same slot, see its row) |
| `vfunc68__6igAttrFv` | `releaseContextData__6igAttrFv` | function | alchemy/alchemy_1027D0 | avname1 | igAttr slot 0x68: frees what the attribute holds in the visual context; empty in igAttr, igTextureAttr frees _texId ... |
| `vfunc68__17igDisplayListAttrFv` | `releaseContextData__17igDisplayListAttrFv` | function | alchemy/alchemy_1027D0 | avname1 | override of vfunc68__6igAttrFv (same slot, see its row) |
| `vfunc68__14igGeometryAttrFv` | `releaseContextData__14igGeometryAttrFv` | function | alchemy/alchemy_1027D0 | avname1 | override of vfunc68__6igAttrFv (same slot, see its row) |
| `vfunc68__17igGeometrySetAttrFv` | `releaseContextData__17igGeometrySetAttrFv` | function | alchemy/alchemy_1027D0 | avname1 | override of vfunc68__6igAttrFv (same slot, see its row) |
| `vfunc68__11igLightAttrFv` | `releaseContextData__11igLightAttrFv` | function | alchemy/alchemy_1027D0 | avname1 | override of vfunc68__6igAttrFv (same slot, see its row) |
| `vfunc68__16igRenderListAttrFv` | `releaseContextData__16igRenderListAttrFv` | function | alchemy/alchemy_1027D0 | avname1 | override of vfunc68__6igAttrFv (same slot, see its row) |
| `vfunc68__13igTextureAttrFv` | `releaseContextData__13igTextureAttrFv` | function | alchemy/alchemy_1027D0 | avname1 | override of vfunc68__6igAttrFv (same slot, see its row) |
| `vfunc68__17igTextureBindAttrFv` | `releaseContextData__17igTextureBindAttrFv` | function | alchemy/alchemy_1027D0 | avname1 | override of vfunc68__6igAttrFv (same slot, see its row) |
| `vfunc58__6igInfoFPCc` | `findObject__6igInfoFPCc` | function | alchemy/alchemy_1169E0 | avname1 | igInfo slot 0x58 (name): returns the object the info holds under name or NULL; igInfo reads the reference field called ... |
| `vfunc58__19igAnimationDatabaseFPCc` | `findObject__19igAnimationDatabaseFPCc` | function | alchemy/alchemy_1DDC30 | avname1 | override of vfunc58__6igInfoFPCc (same slot, see its row) |
| `vfunc58__11igSceneInfoFPCc` | `findObject__11igSceneInfoFPCc` | function | alchemy/alchemy_1DDC30 | avname1 | override of vfunc58__6igInfoFPCc (same slot, see its row) |
| `vfunc58__12igShaderInfoFPCc` | `findObject__12igShaderInfoFPCc` | function | alchemy/alchemy_1DDC30 | avname1 | override of vfunc58__6igInfoFPCc (same slot, see its row) |
| `vfunc58__13igTextureInfoFPCc` | `findObject__13igTextureInfoFPCc` | function | alchemy/alchemy_1027D0 | avname1 | override of vfunc58__6igInfoFPCc (same slot, see its row) |
| `vfunc6C__12igContextExtFP9igContext` | `attachToContext__12igContextExtFP9igContext` | function | alchemy/alchemy_1169E0 | avname1 | igContextExt slot 0x6C (context): igContext slot 0x60 calls it once with itself after creating the extension, accepting ... |
| `vfunc6C__16igPointSpriteExtFP9igContext` | `attachToContext__16igPointSpriteExtFP9igContext` | function | alchemy/alchemy_1911B0 | avname1 | override of vfunc6C__12igContextExtFP9igContext (same slot, see its row) |
| `vfunc6C__22igPsx2BlendEquationExtFP9igContext` | `attachToContext__22igPsx2BlendEquationExtFP9igContext` | function | alchemy/alchemy_1911B0 | avname1 | override of vfunc6C__12igContextExtFP9igContext (same slot, see its row) |
| `vfunc6C__14igPsx2DecalExtFP9igContext` | `attachToContext__14igPsx2DecalExtFP9igContext` | function | alchemy/alchemy_1911B0 | avname1 | override of vfunc6C__12igContextExtFP9igContext (same slot, see its row) |
| `vfunc6C__16igPsx2DisableExtFP9igContext` | `attachToContext__16igPsx2DisableExtFP9igContext` | function | alchemy/alchemy_1911B0 | avname1 | override of vfunc6C__12igContextExtFP9igContext (same slot, see its row) |
| `vfunc6C__21igPsx2MultiTextureExtFP9igContext` | `attachToContext__21igPsx2MultiTextureExtFP9igContext` | function | alchemy/alchemy_1911B0 | avname1 | override of vfunc6C__12igContextExtFP9igContext (same slot, see its row) |
| `vfunc6C__20igPsx2PointSpriteExtFP9igContext` | `attachToContext__20igPsx2PointSpriteExtFP9igContext` | function | alchemy/alchemy_1911B0 | avname1 | override of vfunc6C__12igContextExtFP9igContext (same slot, see its row) |
| `vfunc6C__16igPsx2ScissorExtFP9igContext` | `attachToContext__16igPsx2ScissorExtFP9igContext` | function | alchemy/alchemy_1911B0 | avname1 | override of vfunc6C__12igContextExtFP9igContext (same slot, see its row) |
| `vfunc6C__18igPsx2UserUCodeExtFP9igContext` | `attachToContext__18igPsx2UserUCodeExtFP9igContext` | function | alchemy/alchemy_1911B0 | avname1 | override of vfunc6C__12igContextExtFP9igContext (same slot, see its row) |
| `script_op_song_set_tempo` | `script_op_song_volume_ramp` | function | game/game_2F5850 | orchestrator | queues sound command kind 0x06, a song volume ramp: op[0..1] the length in frames, op[2] the target level and a keep ... |
| `CamNode.color2` | `borderColor` | field | - | orchestrator | camera_node_draw_border draws the node border in this colour (bigname10) |
| `CamNode.unk18C` | `borderWidth` | field | - | orchestrator | camera_node_draw_border uses it as the border width (bigname10) |
| `D_005097C0` | `g_ai_orders` | data | data_46E620 | orchestrator | the AI order list and attack ranks block, type AIOrders (typename2) |
| `D_00503230` | `g_actor_selection` | data | data_46E620 | orchestrator | the actor selection block, type ActorSelection (typename2) |
| `func_00300F30` | `snd_cmd_song_ramp` | function | game/game_2FC0B0 | bigname10 | sound command kind 0x06 (g_snd_cmd_handlers entry 6, queued by script_op_song_set_tempo): calls the voice song ramp ... |
| `func_00302900` | `snd_cmd_driver_song_ramp` | function | game/game_300F70 | bigname10 | sound command kind 0x12 (entry 18): on status 0x81 sets the driver song time (bits 8-23), target (bits 0-6) and 0x0C ... |
| `func_00303620` | `snd_cmd_voice_song_ramp` | function | game/game_300F70 | bigname10 | sound command kind 0x16 (entry 22): the same on g_snd_voice_song (fields 0x08/0x0A/0x0C, status 0x82/0x83 for ... |
| `func_003A3680` | `board_actor_squares_create` | function | game/game_39B9F0 | bigname10 | builds an igAttrSet (blend 0x40000000 or 0x20000000 by mode, texture of g_layer2d unit 0xC4) holding a 10x10 textured ... |
| `func_003A3C30` | `board_top_view_enter` | function | game/game_39B9F0 | bigname10 | called by script_op_board_cam_next_view on its state 12 -> 13 change, the view from above (pitch 90 degrees); fades the ... |
| `func_003A4260` | `board_top_view_leave` | function | game/game_39B9F0 | bigname10 | called by script_op_board_cam_next_view on 13 -> 14: clears flag 0x483 and sets the board groups and actors back to ... |
| `func_002B41A0` | `camera_node_draw_border` | function | game/game_2B2C00 | bigname10 | with CamNode flags 4 and 0x100000, drops repeated points of 0x17C, offsets each edge by the width at 0x18C along its ... |
| `func_0031F1A0` | `layer2d_draw_number_pop` | function | game/game_31DE60 | bigname10 | draws a value digit by digit (powers of ten from D_00416AE0, leading zeros hidden and the number re-centred) with two ... |
| `script_op_415E10_10` | `script_op_actor_remove_effect` | function | game/game_2E2C60 | bigname10 | creates stage entry 0x300C2, places it on the actor of code op[0] (entry_place_in_frame), hides the actor (actor_show ... |
| `script_op_4243C0_0` | `script_op_board_stage_entry_set` | function | game/game_39B9F0 | bigname10 | step 0 of jtbl_004243C0: creates stage entry 0x1A0000 \| op[1] into g_board 0xC8 (unkC8), then turns its depth writes ... |
| `func_002FD1B0` | `snd_voice_songs_stream` | function | game/game_2FC0B0 | bigname10 | snd_update calls it each frame: for both g_snd_voice_songs (group < 0x80, status 0x80-0x85) sends a filled stream half ... |
| `script_op_4243C0_1` | `script_op_board_stage_entry_switch` | function | game/game_39B9F0 | bigname10 | step 1 of jtbl_004243C0, by op[0]: 1 puts the g_board 0xC8 stage entry at g_current_actor and fades it in and the board ... |
| `script_op_415470_0` | `script_op_stage_entry_load` | function | game/game_2C3500 | bigname10 | entry 0 of the stage opcode table D_00415470: makes a stage entry with id special_id_get(op[0..1]) from ... |
| `script_op_4152E0_1` | `script_op_card_image_load` | function | game/game_2BB7A0 | bigname10 | entry 1 of jtbl_004152E0: picks a card id by code[2] (battle state records, actor info ids, lists), adds the player ... |
| `func_0035F950` | `board_cell_quads_create` | function | game/game_35A5E0 | bigname10 | script_op_board_load stores its result at g_board 0x80: an igAttrSet with one 10x10 four-vertex strip per cell of ... |
| `func_0035FE40` | `board_attack_range_template_create` | function | game/game_35A5E0 | bigname10 | script_op_board_load stores it as attackRangeTemplate (0xBC), the template board_attack_highlight_build copies ... |
| `func_00360360` | `board_move_range_template_create` | function | game/game_35A5E0 | bigname10 | script_op_board_load stores it as moveRangeTemplate (0xC4), the template board_move_highlight_build copies: per-cell ... |
| `func_00360860` | `board_grid_lines_create` | function | game/game_35A5E0 | bigname10 | script_op_board_load stores it at g_board 0x84: per cell a five-vertex line strip (geomattr_create primitive 2) round ... |
| `func_0030B290` | `msg_buf_put_signed_number` | function | game/game_30A050 | bigname10 | appends a signed value to a MsgBuf (write position 0x04, data 0x10) by flags: digit count in bits 0-6, 0x400 hex ... |
| `func_003B99D0` | `anim2d_key_msg_battle_objs_move` | function | game/game_3B8680 | bigname10 | Anim2D key message 2 (next to anim2d_key_msg_window_flags and the other anim2d_key_msg_ handlers): moves the battle ... |
| `func_00343610` | `msg_field_save_entry_details` | function | game/game_341B00 | bigname10 | last g_msg_field_handlers entry: for save entry (object - 4) + 3 * D_0050A25C of g_save_image (the numbering of ... |
| `script_op_4594B0_39` | `script_op_shop_toggle_mark` | function | game/game_385700 | bigname10 | toggles bit 1 of the cursor item of g_shop_card_list, updating the marked count (g_part_counts 0x1C) and total ... |
| `D_004934D8` | `g_shop_marked_total` | data | data_46E620 | bigname10 | the summed g_card_data 0x0E prices of the marked shop items: script_op_shop_toggle_mark adds and subtracts them and ... |
| `script_op_415F10_0` | `script_op_edit_pick_number` | function | game/game_2E7D50 | bigname10 | debug editor (game_2E7D50, with the script_op_edit_ opcodes): pad changes a number 0..99 shown in window 0 ... |
| `script_op_424660_11` | `script_op_side_level_sum_transfer` | function | game/game_3B1960 | bigname10 | animates g_side_level_sum down to 0 over 60 frames while each live actor of the active side below level 9 counts its ... |
| `UnkRanks` | `AIOrders` | type | - | typename2 | include/game/ranks.h; D_005097C0: the AI's 8-byte orders queued by script_op_ai_add_order (g_ai_order_count), three ... |
| `UnkActorBlock` | `ActorSelection` | type | - | typename2 | include/game/actor.h; D_00503230, the 0x18 bytes after g_board_actors: the current actor's index (every script op on ... |
| `UnkColor` | `ColorRGBA` | type | - | typename2 | include/game/color.h; four bytes r, g, b, a: a track's colour at 0x40, the board's saved colours, the 2D layer's colour ... |
| `UnkCamSlots` | `CamNodes` | type | - | typename2 | include/game/stage.h; g_camera_nodes: six CamNode pointers and the current node's number (camera_nodes_init ... |
| `UnkKey` | `Anim2DKey` | type | - | typename2 | game_36EB00 only; a timed key of a 2D animation read from the script stream by anim2d_key_read (format 0-7), sorted by ... |
| `UnkKeyHeader` | `Anim2DKeyHeader` | type | - | typename2 | game_36EB00 only; a 2D animation key's header byte: its value type (5 bits) and data byte count (3 bits) |
| `UnkKeyInfo` | `Anim2DKeyInfo` | type | - | typename2 | game_36EB00 only; what anim2d_key_read_format3 and _format7 read in front of a key's value |
| `UnkKeyArg` | `Anim2DKeyArg` | type | - | typename2 | game_36EB00 only; what anim2d_key_read_format4 and _format6 read in front of a key's value, by key type |
| `func_003CB3E0` | `ai_decide_exchange_move` | function | game/game_3BC880 | bigname11 | AI stage 3 (level 7+): keeps or picks an actor of the side (lowest attackShare rank, first among those without a safe ... |
| `script_op_4594B0_8` | `script_op_attack_pair_place` | function | game/game_37E970 | bigname11 | places actors 31 and 30 for the attacker (0xFC) and target (0xFB) cards: g_card_model_fit position (x, y, 95 - z ... |
| `func_003325D0` | `update__9AnimTrackFv` | function | game/game_32E630 | bigname11 | slot 0x30 of __vt__9AnimTrack (timed_track_update in TimedTrack): advances ticks 0x68 by speed and frame time, end ... |
| `func_00333260` | `clip_set_content` | function | game/game_32E630 | bigname11 | takes an igActorInfo (actor, animation database, combiner, appearance, skeleton, skin) or another node into the clip ... |
| `func_003387F0` | `actor_split_model_groups` | function | game/game_337FF0 | bigname11 | moves each "group<N>" child of the actor igGroup at 0xBC under an igAttrSet in 11-slot table 0xD4 (slot D_00441A30[N]) ... |
| `script_op_4243C0_76` | `script_op_card_effect_classify` | function | game/game_3AC190 | bigname11 | actor 0xFE card effect (CardForm type 6/7 and sub-kind) into register 0 (0x150, 0x152/0x153, 0x160/0x168 + highest mask ... |
| `func_0033B010` | `actor_fade_diffuse` | function | game/game_337FF0 | bigname11 | actor_fade_color with colour 0 of light 1 (anim_value_start kind 0xB, setDiffuse when time is 0); a new light 1 takes ... |
| `func_00301730` | `snd_cmd_bank_load_high` | function | game/game_300F70 | bigname11 | sound command kind 0x09, queued by script_op_sound_play for banks 0x80-0xFF: snd_cmd_bank_load (kind 0x08) on the ... |
| `func_0033C690` | `image_cut_rects` | function | game/game_337FF0 | bigname11 | marks the non-empty 64-pixel blocks of an image (image_rect_is_empty) and merges them into power-of-two rectangles up ... |
| `func_0036D0F0` | `cam_anim_base_matrix` | function | game/game_3654B0 | bigname11 | the matrix camera_state_anim multiplies the clip matrix by: g_cam_anims angles 0xC0-0xC8 (wrapped) and offset 0xB0 ... |
| `script_op_4153F0_7` | `script_op_camera_points_split` | function | game/game_2BFB00 | bigname11 | cuts the 640x448 screen along the line op[3..10] (line2d_intersect with the edges) into two polygons of 3-5 corners and ... |
| `func_0023E8F0` | `ig_ps2_gs_set_ztst_zmsk` | function | alchemy/alchemy_23DC20 | aread14 | stores the current context's ZTST (D_00474360) and ZMSK (D_00474370), then 0x23DD00 copies them into the TEST and ZBUF ... |
| `func_0023F440` | `ig_ps2_gs_set_scissor` | function | alchemy/alchemy_23DC20 | aread14 | writes the SCISSOR_1/SCISSOR_2 register copies (0x100/0x108) and marks them dirty; igPsx2ScissorExt and setDisplayMode ... |
| `func_0025F2C0` | `ig_ps2_vram_find_free_run` | function | alchemy/alchemy_25BE10 | aread14 | walks the GS memory block list for a free run of at least the requested size (exact fit when strict), returns start and ... |
| `func_0025F460` | `ig_ps2_vram_block_place` | function | alchemy/alchemy_25BE10 | aread14 | places a GS memory block: free run from 0x25F2C0, taken with 0x25EEF0; called by 0x25F770 and the slot 0x2A0 paths |
| `func_00260840` | `ig_ps2_timer_shutdown` | function | alchemy/alchemy_25BE10 | aread14 | DisableIntc/RemoveIntcHandler 9 and 10, signals every pending alarm, DeleteSema D_0047D888; run by ig_ps2_timer_stop |
| `func_00260900` | `ig_ps2_timer_init` | function | alchemy/alchemy_25BE10 | aread14 | sets up Timer 0 (alarms, INTC 9) and Timer 1 (free-running clock, INTC 10) and the 20 alarm nodes; run by ... |
| `func_00260B90` | `ig_ps2_timer1_overflow_handler` | function | alchemy/alchemy_25BE10 | aread14 | INTC 10 handler installed by 0x260900: counts Timer 1 overflows into D_0047D778 |
| `func_00260C20` | `ig_ps2_timer0_alarm_handler` | function | alchemy/alchemy_25BE10 | aread14 | INTC 9 handler installed by 0x260900: takes due alarms off D_0047D880, signals their semaphores, re-arms with 0x261070 |
| `func_00260E50` | `ig_ps2_timer_get_ticks` | function | alchemy/alchemy_25BE10 | aread14 | *out = T1_COUNT (0x10000800) \| overflow count D_0047D778 << 16 |
| `func_00260E70` | `ig_ps2_timer_get_nanoseconds` | function | alchemy/alchemy_25BE10 | aread14 | the same clock times 10^9 / 9216000; igPsx2LongTimer's slot 0x8C reads it |
| `func_00260FB0` | `ig_ps2_alarm_insert` | function | alchemy/alchemy_25BE10 | aread14 | inserts an alarm node into the delta list D_0047D880 (word 4 = delay after the previous node); ig_ps2_alarm_set calls it |
| `func_00261070` | `ig_ps2_alarm_arm_timer` | function | alchemy/alchemy_25BE10 | aread14 | splits the first alarm's delay * 576 into 0xFFFF rounds (D_0047D768) and T0_COMP, zeroes T0_COUNT, sets the T0_MODE ... |
| `vec3_init` | `__ct__7igVec3fFv` | function | game/game_2D2310 | typename3 | whole body `jr $ra ; move $v0, $a0`: igVec3f's empty inline constructor emitted out of line, the constructor of the ... |
| `func_00396B30` | `board_actors_frame_update` | function | game/game_38C400 | cdraft17 | per frame: stops effect-mark entries (flag 0x800000) of actors no longer live, then per live actor the cell marker (4 ... |
| `func_003AE940` | `board_cursor_pick_actor` | function | game/game_3AC190 | cdraft17 | sets D_00505222 bit 0 from mode, board flag 4, t, camera mode and pad; then finds the first live board actor 0-26 on ... |
| `vfunc28__8igObjectFv` | `construct__8igObjectFv` | function | alchemy/alchemy_1169E0 | avname2 | igObject slot 0x28: run only on a new object (func_0015EF40, after the field defaults, before 0x20(0)) ... |
| `vfunc28__11igClearAttrFv` | `construct__11igClearAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__11igColorAttrFv` | `construct__11igColorAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__15igCompiledGraphFv` | `construct__15igCompiledGraphFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__10igDirEntryFv` | `construct__10igDirEntryFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__16igDriverDatabaseFv` | `construct__16igDriverDatabaseFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__18igExternalDirEntryFv` | `construct__18igExternalDirEntryFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__20igExternalImageEntryFv` | `construct__20igExternalImageEntryFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__18igMallocMemoryPoolFv` | `construct__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__12igMemoryPoolFv` | `construct__12igMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__16igPsx2ControllerFv` | `construct__16igPsx2ControllerFv` | function | alchemy/alchemy_18D5C0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__11igPsx2ImageFv` | `construct__11igPsx2ImageFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__22igPsx2IopRpcConnectionFv` | `construct__22igPsx2IopRpcConnectionFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__12igPsx2ThreadFv` | `construct__12igPsx2ThreadFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__20igPsx2VertexArray1_1Fv` | `construct__20igPsx2VertexArray1_1Fv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__10igRegistryFv` | `construct__10igRegistryFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__15igStandardQueueFv` | `construct__15igStandardQueueFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__8igThreadFv` | `construct__8igThreadFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__15igThreadManagerFv` | `construct__15igThreadManagerFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc2C__8igObjectFv` | `destruct__8igObjectFv` | function | alchemy/alchemy_1169E0 | avname2 | igObject slot 0x2C: ig_object_release runs it after 0x24 and before the fields are freed, mirroring 0x28 in ... |
| `vfunc2C__6igClutFv` | `destruct__6igClutFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__16igDriverDatabaseFv` | `destruct__16igDriverDatabaseFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__18igExternalDirEntryFv` | `destruct__18igExternalDirEntryFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__17igGeometrySetAttrFv` | `destruct__17igGeometrySetAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__7igImageFv` | `destruct__7igImageFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__11igLightAttrFv` | `destruct__11igLightAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__18igMallocMemoryPoolFv` | `destruct__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__12igMemoryPoolFv` | `destruct__12igMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__12igMetaObjectFv` | `destruct__12igMetaObjectFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__16igObjectDirEntryFv` | `destruct__16igObjectDirEntryFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__15igParticleArrayFv` | `destruct__15igParticleArrayFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__16igPsx2ControllerFv` | `destruct__16igPsx2ControllerFv` | function | alchemy/alchemy_18D5C0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__11igPsx2ImageFv` | `destruct__11igPsx2ImageFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__22igPsx2IopRpcConnectionFv` | `destruct__22igPsx2IopRpcConnectionFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__19igPsx2ParticleArrayFv` | `destruct__19igPsx2ParticleArrayFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__15igPsx2SemaphoreFv` | `destruct__15igPsx2SemaphoreFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__20igPsx2VertexArray1_1Fv` | `destruct__20igPsx2VertexArray1_1Fv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__18igPsx2VertexArray2Fv` | `destruct__18igPsx2VertexArray2Fv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__7igQueueFv` | `destruct__7igQueueFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__16igRenderListAttrFv` | `destruct__16igRenderListAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__10igResourceFv` | `destruct__10igResourceFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__11igSemaphoreFv` | `destruct__11igSemaphoreFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__15igStandardQueueFv` | `destruct__15igStandardQueueFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__13igTextureAttrFv` | `destruct__13igTextureAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__17igTextureCubeAttrFv` | `destruct__17igTextureCubeAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__11igTgaLoaderFv` | `destruct__11igTgaLoaderFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__8igThreadFv` | `destruct__8igThreadFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__27igVertexBlendMatrixListAttrFv` | `destruct__27igVertexBlendMatrixListAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc20__8igObjectFi` | `setUp__8igObjectFi` | function | alchemy/alchemy_1169E0 | avname2 | igObject slot 0x20 (arg): last step of an object's set-up, 0 for a new object (func_0015EF40) and 1 for one just read ... |
| `vfunc20__18igAttrStackManagerFi` | `setUp__18igAttrStackManagerFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__17igCommonTraversalFi` | `setUp__17igCommonTraversalFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__18igCompileTraversalFi` | `setUp__18igCompileTraversalFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__23igEnvironmentMapShader2Fi` | `setUp__23igEnvironmentMapShader2Fi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__20igIntersectTraversalFi` | `setUp__20igIntersectTraversalFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__10igLightSetFi` | `setUp__10igLightSetFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__15igLightStateSetFi` | `setUp__15igLightStateSetFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__6igNodeFi` | `setUp__6igNodeFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__20igPlanarShadowShaderFi` | `setUp__20igPlanarShadowShaderFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__26igPsx2EnvironmentMapShaderFi` | `setUp__26igPsx2EnvironmentMapShaderFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__11igPsx2MediaFi` | `setUp__11igPsx2MediaFi` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__19igPsx2VisualContextFi` | `setUp__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__8igShaderFi` | `setUp__8igShaderFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__9igShader2Fi` | `setUp__9igShader2Fi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__8igSorterFi` | `setUp__8igSorterFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__11igTransformFi` | `setUp__11igTransformFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__11igTraversalFi` | `setUp__11igTraversalFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc20__15igVisualContextFi` | `setUp__15igVisualContextFi` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc24__8igObjectFv` | `tearDown__8igObjectFv` | function | alchemy/alchemy_1169E0 | avname2 | igObject slot 0x24: first hook ig_object_release runs (after 0x44, before 0x2C), mirroring 0x20; igVisualContext and ... |
| `vfunc24__20__internalObjectListFv` | `tearDown__20__internalObjectListFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__19igAnimationCombinerFv` | `tearDown__19igAnimationCombinerFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__18igAttrStackManagerFv` | `tearDown__18igAttrStackManagerFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__17igCommonTraversalFv` | `tearDown__17igCommonTraversalFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__18igCompileTraversalFv` | `tearDown__18igCompileTraversalFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__15igCompiledGraphFv` | `tearDown__15igCompiledGraphFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__23igEnvironmentMapShader2Fv` | `tearDown__23igEnvironmentMapShader2Fv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__7igGroupFv` | `tearDown__7igGroupFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__20igIntersectTraversalFv` | `tearDown__20igIntersectTraversalFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__6igNodeFv` | `tearDown__6igNodeFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__20igPlanarShadowShaderFv` | `tearDown__20igPlanarShadowShaderFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__14igPluginHelperFv` | `tearDown__14igPluginHelperFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__23igPsx2ControllerManagerFv` | `tearDown__23igPsx2ControllerManagerFv` | function | alchemy/alchemy_18D5C0 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__26igPsx2EnvironmentMapShaderFv` | `tearDown__26igPsx2EnvironmentMapShaderFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__19igPsx2VisualContextFv` | `tearDown__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc24__15igVisualContextFv` | `tearDown__15igVisualContextFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc24__8igObjectFv (same slot, see its row) |
| `vfunc20__20igFrustCullTraversalFi` | `setUp__20igFrustCullTraversalFi` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc20__8igObjectFi (same slot, see its row) |
| `vfunc28__10igPsx2FileFv` | `construct__10igPsx2FileFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__17igStringMetaFieldFv` | `construct__17igStringMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__19igCompoundMetaFieldFv` | `construct__19igCompoundMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__20igObjectRefMetaFieldFv` | `construct__20igObjectRefMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__21igDependencyMetaFieldFv` | `construct__21igDependencyMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__21igTextureFunctionAttrFv` | `construct__21igTextureFunctionAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__25igTrackedElementMetaFieldFv` | `construct__25igTrackedElementMetaFieldFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc28__27igMemoryDescriptorMetaFieldFv` | `construct__27igMemoryDescriptorMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc28__8igObjectFv (same slot, see its row) |
| `vfunc2C__11igDirectoryFv` | `destruct__11igDirectoryFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__14igFileImagePngFv` | `destruct__14igFileImagePngFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__15igStringRefListFv` | `destruct__15igStringRefListFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__17igStringMetaFieldFv` | `destruct__17igStringMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__19igBlendFunctionAttrFv` | `destruct__19igBlendFunctionAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__20igObjectRefMetaFieldFv` | `destruct__20igObjectRefMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc2C__21igTextureFunctionAttrFv` | `destruct__21igTextureFunctionAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc2C__8igObjectFv (same slot, see its row) |
| `vfunc40__8igObjectFv` | `readFilePostProcess__8igObjectFv` | function | alchemy/alchemy_1169E0 | avname2 | igObject slot 0x40: run on each object of a read IGB file by its post-process (igIGBFile 0x70 -> func_0014BCF0 -> ... |
| `vfunc40__19igAnimationCombinerFv` | `readFilePostProcess__19igAnimationCombinerFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__6igAttrFv` | `readFilePostProcess__6igAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__19igBlendMatricesAttrFv` | `readFilePostProcess__19igBlendMatricesAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__24igBlendMatrixPaletteAttrFv` | `readFilePostProcess__24igBlendMatrixPaletteAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__11igClearAttrFv` | `readFilePostProcess__11igClearAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__11igColorAttrFv` | `readFilePostProcess__11igColorAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__10igDataPumpFv` | `readFilePostProcess__10igDataPumpFv` | function | alchemy/alchemy_238790 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__10igGeometryFv` | `readFilePostProcess__10igGeometryFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__17igGeometryAttr1_5Fv` | `readFilePostProcess__17igGeometryAttr1_5Fv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__7igGroupFv` | `readFilePostProcess__7igGroupFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__7igImageFv` | `readFilePostProcess__7igImageFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__12igMetaObjectFv` | `readFilePostProcess__12igMetaObjectFv` | function | alchemy/alchemy_1169E0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__15igMorphInstanceFv` | `readFilePostProcess__15igMorphInstanceFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__6igNodeFv` | `readFilePostProcess__6igNodeFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__15igParticleArrayFv` | `readFilePostProcess__15igParticleArrayFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__18igPsx2VertexStreamFv` | `readFilePostProcess__18igPsx2VertexStreamFv` | function | alchemy/alchemy_1911B0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__12igShaderDataFv` | `readFilePostProcess__12igShaderDataFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__18igTexGenMatrixAttrFv` | `readFilePostProcess__18igTexGenMatrixAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__13igTextureAttrFv` | `readFilePostProcess__13igTextureAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__17igTextureBindAttrFv` | `readFilePostProcess__17igTextureBindAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__24igTextureCoordSourceAttrFv` | `readFilePostProcess__24igTextureCoordSourceAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__19igTextureMatrixAttrFv` | `readFilePostProcess__19igTextureMatrixAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__24igTextureMatrixStateAttrFv` | `readFilePostProcess__24igTextureMatrixStateAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__18igTextureStateAttrFv` | `readFilePostProcess__18igTextureStateAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__19igTextureUnloadAttrFv` | `readFilePostProcess__19igTextureUnloadAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__22igTransformSequence1_5Fv` | `readFilePostProcess__22igTransformSequence1_5Fv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__23igVertexBlendMatrixAttrFv` | `readFilePostProcess__23igVertexBlendMatrixAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__18igIniShaderFactoryFv` | `readFilePostProcess__18igIniShaderFactoryFv` | function | alchemy/alchemy_1DDC30 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__19igBlendFunctionAttrFv` | `readFilePostProcess__19igBlendFunctionAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `vfunc40__21igTextureFunctionAttrFv` | `readFilePostProcess__21igTextureFunctionAttrFv` | function | alchemy/alchemy_1027D0 | avname2 | override of vfunc40__8igObjectFv (same slot, see its row) |
| `script_op_4594B0_7` | `script_op_actor_grow_slide_in` | function | game/game_37E970 | cdraft18 | actor of code 0x1F/0x1E (op[0]): xform_scale_to 0.1 at once then to 2.5/0.3/1.0 over op[1..2], xform_move_to z +95/-95 ... |
| `UnkBits8` | `Flags8` | type | - | typename5 | include/game/actor.h; a byte of eight one-bit flags, bit0-bit7 (the actor's bits at 0x10/0x11/0x134/0x155, the battle's ... |
| `UnkEffect` | `Effect` | type | - | typename5 | game_3239B0 only (and its constructor __ct__9UnkEffectFi at 0x323E30); a 0x403C-byte particle effect of g_effect_list ... |
| `vfunc08__8igObjectFi` | `allocateFields__8igObjectFi` | function | alchemy/alchemy_1169E0 | avname3 | igObject slot 0x08: func_0015F790 runs it with 1 right after the meta fields' construct pass (field slot 0x74) on a new ... |
| `vfunc08__11igPsx2MediaFi` | `allocateFields__11igPsx2MediaFi` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc08__8igObjectFi (same slot, see its row) |
| `vfunc08__17igArenaMemoryPoolFi` | `allocateFields__17igArenaMemoryPoolFi` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc08__8igObjectFi (same slot, see its row) |
| `vfunc08__19igPsx2VisualContextFi` | `allocateFields__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname3 | override of vfunc08__8igObjectFi (same slot, see its row) |
| `vfunc08__15igVisualContextFi` | `allocateFields__15igVisualContextFi` | function | alchemy/alchemy_1911B0 | avname3 | override of vfunc08__8igObjectFi (same slot, see its row) |
| `vfunc0C__8igObjectFv` | `deallocateFields__8igObjectFv` | function | alchemy/alchemy_1169E0 | avname3 | igObject slot 0x0C: run first by func_0015F9B0, before the meta fields' destruct pass (field slot 0x78), mirroring 0x08 ... |
| `vfunc0C__11igPsx2MediaFv` | `deallocateFields__11igPsx2MediaFv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc0C__8igObjectFv (same slot, see its row) |
| `vfunc0C__9igIGBFileFv` | `deallocateFields__9igIGBFileFv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc0C__8igObjectFv (same slot, see its row) |
| `vfunc0C__17igArenaMemoryPoolFv` | `deallocateFields__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc0C__8igObjectFv (same slot, see its row) |
| `vfunc0C__16igNamedPoolTableFv` | `deallocateFields__16igNamedPoolTableFv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc0C__8igObjectFv (same slot, see its row) |
| `vfunc30__8igObjectFb` | `resetFields__8igObjectFb` | function | alchemy/alchemy_1169E0 | avname3 | igObject slot 0x30: run with true after the fields are reset to their defaults (func_0015F840, func_0015F8E0 on a new ... |
| `vfunc30__6igAttrFb` | `resetFields__6igAttrFb` | function | alchemy/alchemy_1027D0 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__15igParticleArrayFb` | `resetFields__15igParticleArrayFb` | function | alchemy/alchemy_1911B0 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__6igNodeFb` | `resetFields__6igNodeFb` | function | alchemy/alchemy_1DDC30 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__10igAttrPoolFb` | `resetFields__10igAttrPoolFb` | function | alchemy/alchemy_1027D0 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__14igEventTrackerFb` | `resetFields__14igEventTrackerFb` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__17igArenaMemoryPoolFb` | `resetFields__17igArenaMemoryPoolFb` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__11igPsx2MediaFb` | `resetFields__11igPsx2MediaFb` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__16igVertexArray1_1Fb` | `resetFields__16igVertexArray1_1Fb` | function | alchemy/alchemy_1911B0 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__20igIntersectTraversalFb` | `resetFields__20igIntersectTraversalFb` | function | alchemy/alchemy_1DDC30 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__9igIGBFileFb` | `resetFields__9igIGBFileFb` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__16igNamedPoolTableFb` | `resetFields__16igNamedPoolTableFb` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__12ParticleInfoFb` | `resetFields__12ParticleInfoFb` | function | game/game_3D4F40 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__13ParticleTimerFb` | `resetFields__13ParticleTimerFb` | function | game/game_3D4F40 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc30__13ParticleArrayFb` | `resetFields__13ParticleArrayFb` | function | game/game_3D4F40 | avname3 | override of vfunc30__8igObjectFb (same slot, see its row) |
| `vfunc34__8igObjectFv` | `writeObjectPreProcess__8igObjectFv` | function | alchemy/alchemy_1169E0 | avname3 | igObject slot 0x34: func_0015FBB0 runs it on each persistent object just before writing its header and fields to an IGB ... |
| `vfunc34__15igStringRefListFv` | `writeObjectPreProcess__15igStringRefListFv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc34__8igObjectFv (same slot, see its row) |
| `vfunc34__10igDataPumpFv` | `writeObjectPreProcess__10igDataPumpFv` | function | alchemy/alchemy_238790 | avname3 | override of vfunc34__8igObjectFv (same slot, see its row) |
| `vfunc34__12igObjectListFv` | `writeObjectPreProcess__12igObjectListFv` | function | alchemy/alchemy_1027D0 | avname3 | override of vfunc34__8igObjectFv (same slot, see its row) |
| `vfunc34__25igNonRefCountedObjectListFv` | `writeObjectPreProcess__25igNonRefCountedObjectListFv` | function | alchemy/alchemy_1027D0 | avname3 | override of vfunc34__8igObjectFv (same slot, see its row) |
| `vfunc38__8igObjectFv` | `writeFilePreProcess__8igObjectFv` | function | alchemy/alchemy_1169E0 | avname3 | igObject slot 0x38: run on an object as it is added to an IGB file when the directory's `_autoWriteFilePreProcessState` ... |
| `vfunc38__18igPsx2VertexStreamFv` | `writeFilePreProcess__18igPsx2VertexStreamFv` | function | alchemy/alchemy_1911B0 | avname3 | override of vfunc38__8igObjectFv (same slot, see its row) |
| `vfunc3C__8igObjectFv` | `readObjectPostProcess__8igObjectFv` | function | alchemy/alchemy_1169E0 | avname3 | igObject slot 0x3C: run at the end of func_0015FD50 and func_00160060, once an object's fields are read from an IGB ... |
| `vfunc3C__7igImageFv` | `readObjectPostProcess__7igImageFv` | function | alchemy/alchemy_1911B0 | avname3 | override of vfunc3C__8igObjectFv (same slot, see its row) |
| `vfunc3C__20igMultiTextureShaderFv` | `readObjectPostProcess__20igMultiTextureShaderFv` | function | alchemy/alchemy_1DDC30 | avname3 | override of vfunc3C__8igObjectFv (same slot, see its row) |
| `vfunc3C__11igMetaFieldFv` | `readObjectPostProcess__11igMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc3C__8igObjectFv (same slot, see its row) |
| `vfunc44__8igObjectFv` | `clean__8igObjectFv` | function | alchemy/alchemy_1169E0 | avname3 | igObject slot 0x44: the only slot igIntListNoClean, igCharListNoClean and igUnsignedIntListNoClean (the binary's class ... |
| `vfunc44__24igUnsignedIntListNoCleanFv` | `clean__24igUnsignedIntListNoCleanFv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__17igCharListNoCleanFv` | `clean__17igCharListNoCleanFv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__16igIntListNoCleanFv` | `clean__16igIntListNoCleanFv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__18igIniShaderFactoryFv` | `clean__18igIniShaderFactoryFv` | function | alchemy/alchemy_1DDC30 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__15igTDataStack<l>Fv` | `clean__15igTDataStack<l>Fv` | function | alchemy/alchemy_238790 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__27igTDataStack<11igMatrix44f>Fv` | `clean__27igTDataStack<11igMatrix44f>Fv` | function | alchemy/alchemy_238790 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__24igTDataStack<P8igObject>Fv` | `clean__24igTDataStack<P8igObject>Fv` | function | alchemy/alchemy_18D5C0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__23igTDataList<P8igObject>Fv` | `clean__23igTDataList<P8igObject>Fv` | function | alchemy/alchemy_1027D0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__21igTDataList<7igVec3f>Fv` | `clean__21igTDataList<7igVec3f>Fv` | function | alchemy/alchemy_1027D0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__26igTDataList<11igStringRef>Fv` | `clean__26igTDataList<11igStringRef>Fv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__14igTDataList<c>Fv` | `clean__14igTDataList<c>Fv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__14igTDataList<i>Fv` | `clean__14igTDataList<i>Fv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__14igTDataList<l>Fv` | `clean__14igTDataList<l>Fv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__15igTDataList<Ui>Fv` | `clean__15igTDataList<Ui>Fv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__15igTDataList<Us>Fv` | `clean__15igTDataList<Us>Fv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__14igTDataList<s>Fv` | `clean__14igTDataList<s>Fv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__15igTDataList<Uc>Fv` | `clean__15igTDataList<Uc>Fv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__14igTDataList<f>Fv` | `clean__14igTDataList<f>Fv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__14igTDataList<d>Fv` | `clean__14igTDataList<d>Fv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__15igTDataList<Pv>Fv` | `clean__15igTDataList<Pv>Fv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__21igTDataList<7igVec2f>Fv` | `clean__21igTDataList<7igVec2f>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__21igTDataList<7igVec4f>Fv` | `clean__21igTDataList<7igVec4f>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__22igTDataList<8igVec4uc>Fv` | `clean__22igTDataList<8igVec4uc>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__28igTDataList<13igQuaternionf>Fv` | `clean__28igTDataList<13igQuaternionf>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__26igTDataList<11igMatrix44f>Fv` | `clean__26igTDataList<11igMatrix44f>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__37igTDataList<PFP8igVolumeP8igVolume_i>Fv` | `clean__37igTDataList<PFP8igVolumeP8igVolume_i>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__37igTDataList<PFP8igVolumeP8igVolume_v>Fv` | `clean__37igTDataList<PFP8igVolumeP8igVolume_v>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__57igTDataList<PFP8igVolumeP8igVolume_19igVolumeContainment>Fv` | `clean__57igTDataList<PFP8igVolumeP8igVolume_19igVolumeContainment>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__34igTDataList<PFP8igVolumeP5igRay_b>Fv` | `clean__34igTDataList<PFP8igVolumeP5igRay_b>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__34igTDataList<PFP8igVolumeP5igRay_v>Fv` | `clean__34igTDataList<PFP8igVolumeP5igRay_v>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__34igTDataList<PFP8igVolumeP5igRay_i>Fv` | `clean__34igTDataList<PFP8igVolumeP5igRay_i>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__37igTDataList<PFP8igVolumePC7igVec3f_v>Fv` | `clean__37igTDataList<PFP8igVolumePC7igVec3f_v>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__37igTDataList<PFP8igVolumePC7igVec3f_i>Fv` | `clean__37igTDataList<PFP8igVolumePC7igVec3f_i>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__42igTDataList<PFP8igVolumePC11igMatrix44f_v>Fv` | `clean__42igTDataList<PFP8igVolumePC11igMatrix44f_v>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__27igTDataList<PFP8igVolume_v>Fv` | `clean__27igTDataList<PFP8igVolume_v>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__27igTDataList<PFP8igVolume_b>Fv` | `clean__27igTDataList<PFP8igVolume_b>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__36igTDataList<PFP8igVolumeP7igVec3f_v>Fv` | `clean__36igTDataList<PFP8igVolumeP7igVec3f_v>Fv` | function | alchemy/alchemy_1C9820 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__20__internalObjectListFv` | `clean__20__internalObjectListFv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__39igTDataList<PFP11igTraversalP6igNode_i>Fv` | `clean__39igTDataList<PFP11igTraversalP6igNode_i>Fv` | function | alchemy/alchemy_1DDC30 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfunc44__16igNamedPoolTableFv` | `clean__16igNamedPoolTableFv` | function | alchemy/alchemy_1169E0 | avname3 | override of vfunc44__8igObjectFv (same slot, see its row) |
| `vfuncC0__17igAliasMemoryPoolFv` | `allocElement__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xC0 (pure): every pool's override allocates one element, slot 0xC4 with _elementSize ... |
| `vfuncC0__17igArenaMemoryPoolFv` | `allocElement__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncC0 (pure; vfuncC0__17igAliasMemoryPoolFv) (same slot, see its row) |
| `vfuncC0__18igMallocMemoryPoolFv` | `allocElement__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncC0 (pure; vfuncC0__17igAliasMemoryPoolFv) (same slot, see its row) |
| `vfuncC0__17igStackMemoryPoolFv` | `allocElement__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncC0 (pure; vfuncC0__17igAliasMemoryPoolFv) (same slot, see its row) |
| `vfuncC4__17igAliasMemoryPoolFUi` | `allocDefault__17igAliasMemoryPoolFUi` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xC4 (pure): allocates size bytes at the pool's own _alignment (igArenaMemoryPool: slot 0x184 with ... |
| `vfuncC4__17igArenaMemoryPoolFUi` | `allocDefault__17igArenaMemoryPoolFUi` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncC4 (pure; vfuncC4__17igAliasMemoryPoolFUi) (same slot, see its row) |
| `vfuncC4__18igMallocMemoryPoolFUi` | `allocDefault__18igMallocMemoryPoolFUi` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncC4 (pure; vfuncC4__17igAliasMemoryPoolFUi) (same slot, see its row) |
| `vfuncC4__17igStackMemoryPoolFUi` | `allocDefault__17igStackMemoryPoolFUi` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncC4 (pure; vfuncC4__17igAliasMemoryPoolFUi) (same slot, see its row) |
| `vfuncCC__17igAliasMemoryPoolFUiUi` | `allocZeroed__17igAliasMemoryPoolFUiUi` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xCC (pure): allocates count * size bytes through 0xC4 and zeroes them (igMallocMemoryPool ... |
| `vfuncCC__17igArenaMemoryPoolFUiUi` | `allocZeroed__17igArenaMemoryPoolFUiUi` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncCC (pure; vfuncCC__17igAliasMemoryPoolFUiUi) (same slot, see its row) |
| `vfuncCC__18igMallocMemoryPoolFUiUi` | `allocZeroed__18igMallocMemoryPoolFUiUi` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncCC (pure; vfuncCC__17igAliasMemoryPoolFUiUi) (same slot, see its row) |
| `vfuncCC__17igStackMemoryPoolFUiUi` | `allocZeroed__17igStackMemoryPoolFUiUi` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncCC (pure; vfuncCC__17igAliasMemoryPoolFUiUi) (same slot, see its row) |
| `vfuncD0__17igAliasMemoryPoolFUiUiUs` | `allocZeroed__17igAliasMemoryPoolFUiUiUs` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xD0 (pure): allocates count * size bytes at the given alignment through 0xC8 alloc and zeroes them ... |
| `vfuncD0__17igArenaMemoryPoolFUiUiUs` | `allocZeroed__17igArenaMemoryPoolFUiUiUs` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncD0 (pure; vfuncD0__17igAliasMemoryPoolFUiUiUs) (same slot, see its row) |
| `vfuncD0__18igMallocMemoryPoolFUiUiUs` | `allocZeroed__18igMallocMemoryPoolFUiUiUs` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncD0 (pure; vfuncD0__17igAliasMemoryPoolFUiUiUs) (same slot, see its row) |
| `vfuncD0__17igStackMemoryPoolFUiUiUs` | `allocZeroed__17igStackMemoryPoolFUiUiUs` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncD0 (pure; vfuncD0__17igAliasMemoryPoolFUiUiUs) (same slot, see its row) |
| `vfuncD4__17igAliasMemoryPoolFPvUi` | `reallocBlock__17igAliasMemoryPoolFPvUi` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xD4 (pure): resizes block to size bytes at the pool's _alignment (igArenaMemoryPool: slot 0x184 with ... |
| `vfuncD4__17igArenaMemoryPoolFPvUi` | `reallocBlock__17igArenaMemoryPoolFPvUi` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncD4 (pure; vfuncD4__17igAliasMemoryPoolFPvUi) (same slot, see its row) |
| `vfuncD4__18igMallocMemoryPoolFPvUi` | `reallocBlock__18igMallocMemoryPoolFPvUi` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncD4 (pure; vfuncD4__17igAliasMemoryPoolFPvUi) (same slot, see its row) |
| `vfuncD4__17igStackMemoryPoolFPvUi` | `reallocBlock__17igStackMemoryPoolFPvUi` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncD4 (pure; vfuncD4__17igAliasMemoryPoolFPvUi) (same slot, see its row) |
| `vfuncD8__17igAliasMemoryPoolFPvUiUs` | `reallocBlock__17igAliasMemoryPoolFPvUiUs` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xD8 (pure): resizes block to size bytes at the given alignment (igArenaMemoryPool: slot 0x184), the ... |
| `vfuncD8__17igArenaMemoryPoolFPvUiUs` | `reallocBlock__17igArenaMemoryPoolFPvUiUs` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncD8 (pure; vfuncD8__17igAliasMemoryPoolFPvUiUs) (same slot, see its row) |
| `vfuncD8__18igMallocMemoryPoolFPvUiUs` | `reallocBlock__18igMallocMemoryPoolFPvUiUs` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncD8 (pure; vfuncD8__17igAliasMemoryPoolFPvUiUs) (same slot, see its row) |
| `vfuncD8__17igStackMemoryPoolFPvUiUs` | `reallocBlock__17igStackMemoryPoolFPvUiUs` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncD8 (pure; vfuncD8__17igAliasMemoryPoolFPvUiUs) (same slot, see its row) |
| `vfuncDC__12igMemoryPoolFPCc` | `duplicateString__12igMemoryPoolFPCc` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xDC: copies string into strlen + 1 bytes from slot 0xC4 and returns the copy; 0xE0 is the same ... |
| `vfuncE0__12igMemoryPoolFPCcUs` | `duplicateString__12igMemoryPoolFPCcUs` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xE0: copies string into strlen + 1 bytes from 0xC8 alloc at the given alignment, the aligned form of ... |
| `vfuncF4__17igAliasMemoryPoolFPv` | `freeBlock__17igAliasMemoryPoolFPv` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xF4 (pure): gives a block back to the pool (igMallocMemoryPool reads the block header before it ... |
| `vfuncF4__17igArenaMemoryPoolFPv` | `freeBlock__17igArenaMemoryPoolFPv` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncF4 (pure; vfuncF4__17igAliasMemoryPoolFPv) (same slot, see its row) |
| `vfuncF4__18igMallocMemoryPoolFPv` | `freeBlock__18igMallocMemoryPoolFPv` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncF4 (pure; vfuncF4__17igAliasMemoryPoolFPv) (same slot, see its row) |
| `vfuncF4__17igStackMemoryPoolFPv` | `freeBlock__17igStackMemoryPoolFPv` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncF4 (pure; vfuncF4__17igAliasMemoryPoolFPv) (same slot, see its row) |
| `vfuncFC__12igMemoryPoolFUiPCcPCcPCcii` | `allocElementTracked__12igMemoryPoolFUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xFC: 0xC0 allocElement, then a type 1 igEventRecord for the new block handed to the pool's event ... |
| `vfunc100__12igMemoryPoolFUiUiPCcPCcPCcii` | `allocDefaultTracked__12igMemoryPoolFUiUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0x100: 0xC4 allocDefault(size) with a type 1 event record for the event tracker (slot 0xF8) |
| `vfunc104__12igMemoryPoolFUiUsUiPCcPCcPCcii` | `allocTracked__12igMemoryPoolFUiUsUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0x104: 0xC8 alloc(size, align) with a type 1 event record for the event tracker (slot 0xF8) |
| `vfunc108__12igMemoryPoolFUiUiUiPCcPCcPCcii` | `allocZeroedTracked__12igMemoryPoolFUiUiUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0x108: 0xCC allocZeroed with a type 1 event record for the event tracker (slot 0xF8) |
| `vfunc10C__12igMemoryPoolFUiUiUsUiPCcPCcPCcii` | `allocZeroedTracked__12igMemoryPoolFUiUiUsUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0x10C: 0xD0 allocZeroed (aligned) with a type 1 event record for the event tracker (slot 0xF8) |
| `vfunc110__12igMemoryPoolFPvUiUiPCcPCcPCcii` | `reallocBlockTracked__12igMemoryPoolFPvUiUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0x110: 0xD4 reallocBlock with a type 3 record for the old block and a type 1 record for the new one ... |
| `vfunc114__12igMemoryPoolFPvUiUsUiPCcPCcPCcii` | `reallocBlockTracked__12igMemoryPoolFPvUiUsUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0x114: 0xD8 reallocBlock (aligned) with type 3 and type 1 event records (slot 0xF8) |
| `vfunc118__12igMemoryPoolFPCcUiPCcPCcPCcii` | `duplicateStringTracked__12igMemoryPoolFPCcUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0x118: 0xDC duplicateString with a type 1 event record for the event tracker (slot 0xF8) |
| `vfunc11C__12igMemoryPoolFPCcUsUiPCcPCcPCcii` | `duplicateStringTracked__12igMemoryPoolFPCcUsUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0x11C: 0xE0 duplicateString (aligned) with a type 1 event record for the event tracker (slot 0xF8) |
| `vfunc130__12igMemoryPoolFPvUiPCcPCcPCcii` | `freeBlockTracked__12igMemoryPoolFPvUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0x130: a type 3 (free) event record for the event tracker (slot 0xF8), then 0xF4 freeBlock; slot ... |
| `vfunc68__12igContextExtFP9igContext` | `canAttachToContext__12igContextExtFP9igContext` | function | alchemy/alchemy_1169E0 | avname3 | igContextExt slot 0x68: igContext::vfunc60 asks it of a newly made extension with the context and drops the extension ... |
| `vfuncE4__17igAliasMemoryPoolFUsPUiPPv` | `allocBlocks__17igAliasMemoryPoolFUsPUiPPv` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xE4 (pure): allocates count blocks of the given sizes as one allocation and stores them in blocks ... |
| `vfuncE4__17igArenaMemoryPoolFUsPUiPPv` | `allocBlocks__17igArenaMemoryPoolFUsPUiPPv` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncE4 (pure; vfuncE4__17igAliasMemoryPoolFUsPUiPPv) (same slot, see its row) |
| `vfuncE4__18igMallocMemoryPoolFUsPUiPPv` | `allocBlocks__18igMallocMemoryPoolFUsPUiPPv` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncE4 (pure; vfuncE4__17igAliasMemoryPoolFUsPUiPPv) (same slot, see its row) |
| `vfuncE4__17igStackMemoryPoolFUsPUiPPv` | `allocBlocks__17igStackMemoryPoolFUsPUiPPv` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncE4 (pure; vfuncE4__17igAliasMemoryPoolFUsPUiPPv) (same slot, see its row) |
| `vfuncE8__17igArenaMemoryPoolFUsPUiPPvPUs` | `allocBlocks__17igArenaMemoryPoolFUsPUiPPvPUs` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xE8 (pure): 0xE4 allocBlocks with an alignment per block; event-record twin 0x124 |
| `vfuncE8__18igMallocMemoryPoolFUsPUiPPvPUs` | `allocBlocks__18igMallocMemoryPoolFUsPUiPPvPUs` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncE8 (pure; vfuncE8__17igArenaMemoryPoolFUsPUiPPvPUs) (same slot, see its row) |
| `vfuncE8__17igAliasMemoryPoolFUsPUiPPvPUs` | `allocBlocks__17igAliasMemoryPoolFUsPUiPPvPUs` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncE8 (pure; vfuncE8__17igArenaMemoryPoolFUsPUiPPvPUs) (same slot, see its row) |
| `vfuncE8__17igStackMemoryPoolFUsPUiPPvPUs` | `allocBlocks__17igStackMemoryPoolFUsPUiPPvPUs` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncE8 (pure; vfuncE8__17igArenaMemoryPoolFUsPUiPPvPUs) (same slot, see its row) |
| `vfuncEC__17igAliasMemoryPoolFUiPPv` | `freeBlocks__17igAliasMemoryPoolFUiPPv` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0xEC (pure): frees a block list that 0xE4 allocated in one piece (igArenaMemoryPool finds the shared ... |
| `vfuncEC__17igArenaMemoryPoolFUiPPv` | `freeBlocks__17igArenaMemoryPoolFUiPPv` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncEC (pure; vfuncEC__17igAliasMemoryPoolFUiPPv) (same slot, see its row) |
| `vfuncEC__18igMallocMemoryPoolFUiPPv` | `freeBlocks__18igMallocMemoryPoolFUiPPv` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncEC (pure; vfuncEC__17igAliasMemoryPoolFUiPPv) (same slot, see its row) |
| `vfuncEC__17igStackMemoryPoolFUiPPv` | `freeBlocks__17igStackMemoryPoolFUiPPv` | function | alchemy/alchemy_1169E0 | avname3 | override of igMemoryPool::vfuncEC (pure; vfuncEC__17igAliasMemoryPoolFUiPPv) (same slot, see its row) |
| `vfunc120__12igMemoryPoolFUsPUiPPvUiPCcPCcPCcii` | `allocBlocksTracked__12igMemoryPoolFUsPUiPPvUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0x120: 0xE4 allocBlocks with one type 1 event record for the whole list (slot 0xF8) |
| `vfunc124__12igMemoryPoolFUsPUiPPvPUsUiPCcPCcPCcii` | `allocBlocksTracked__12igMemoryPoolFUsPUiPPvPUsUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0x124: 0xE8 allocBlocks (aligned) with one type 1 event record for the whole list (slot 0xF8) |
| `vfunc128__12igMemoryPoolFUiPPvUiPCcPCcPCcii` | `freeBlocksTracked__12igMemoryPoolFUiPPvUiPCcPCcPCcii` | function | alchemy/alchemy_1169E0 | avname3 | igMemoryPool slot 0x128: 0xEC freeBlocks with one type 3 event record for the whole list (slot 0xF8) |
| `script_op_424660_12` | `script_op_side_exp_commit` | function | game/game_3B1960 | cdraft19 | step 0 adds each live actor's 0x15C share (script_op_side_level_sum_transfer) to its exp; step 1 plays sound 0x700 and ... |
| `func_002B3B80` | `camera_node_orbit` | function | game/game_2B2C00 | cdraft20 | camera_node_update mode 5: moves the node to its look-at point plus (0, 0, -distance) turned by its angles ... |
| `func_00370EC0` | `__ct__11Anim2DGroupFv` | function | game/game_36EB00 | typename6 | Anim2DGroup's (keymgr.h, 0xC bytes) constructor: anim2d_load passes it with func_00370EF0 and element size 0xC to ... |
| `func_00370EF0` | `__dt__11Anim2DGroupFv` | function | game/game_36EB00 | typename6 | Anim2DGroup's deleting destructor: the destructor of the same new[] (anim2d_load) and of anim2d_release's array delete ... |
| `func_00370F50` | `anim2d_group_init` | function | game/game_36EB00 | typename6 | empties an Anim2DGroup (length 0.0, count 0, frames NULL); only __ct__11Anim2DGroupFv calls it, so no evidence it is a ... |
| `func_00370F60` | `anim2d_group_clear` | function | game/game_36EB00 | typename6 | frees an Anim2DGroup's frame array (func_0014F610) and empties it; only __dt__11Anim2DGroupFv calls it (C name) |
| `UnkLists337` | `IntListPair` | type | - | typename6 | stage.h (StageEntry 0x11C, game_337FF0's actor 0x11C): a 0x20-byte object of two IntLists at 0x00 and 0x08, built by ... |
| `vfuncC8__11igMetaFieldFPvi` | `endianSwap__11igMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | igMetaField 0xC8 byte-swaps count values of the field's size in place (nothing for 1-byte fields); the array, compound ... |
| `vfuncC8__20igBoolArrayMetaFieldFPvi` | `endianSwap__20igBoolArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__20igCharArrayMetaFieldFPvi` | `endianSwap__20igCharArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__19igCompoundMetaFieldFPvi` | `endianSwap__19igCompoundMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__22igDoubleArrayMetaFieldFPvi` | `endianSwap__22igDoubleArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__20igEnumArrayMetaFieldFPvi` | `endianSwap__20igEnumArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__21igFloatArrayMetaFieldFPvi` | `endianSwap__21igFloatArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__19igIntArrayMetaFieldFPvi` | `endianSwap__19igIntArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__20igLongArrayMetaFieldFPvi` | `endianSwap__20igLongArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__25igMemoryRefArrayMetaFieldFPvi` | `endianSwap__25igMemoryRefArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__25igObjectRefArrayMetaFieldFPvi` | `endianSwap__25igObjectRefArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__22igRawRefArrayMetaFieldFPvi` | `endianSwap__22igRawRefArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__21igShortArrayMetaFieldFPvi` | `endianSwap__21igShortArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__22igStringArrayMetaFieldFPvi` | `endianSwap__22igStringArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__17igStringMetaFieldFPvi` | `endianSwap__17igStringMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__28igUnsignedCharArrayMetaFieldFPvi` | `endianSwap__28igUnsignedCharArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__27igUnsignedIntArrayMetaFieldFPvi` | `endianSwap__27igUnsignedIntArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__28igUnsignedLongArrayMetaFieldFPvi` | `endianSwap__28igUnsignedLongArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__29igUnsignedShortArrayMetaFieldFPvi` | `endianSwap__29igUnsignedShortArrayMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__20igMatrix44fMetaFieldFPvi` | `endianSwap__20igMatrix44fMetaFieldFPvi` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__16igVec2fMetaFieldFPvi` | `endianSwap__16igVec2fMetaFieldFPvi` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__16igVec3fMetaFieldFPvi` | `endianSwap__16igVec3fMetaFieldFPvi` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__21igVec4fArrayMetaFieldFPvi` | `endianSwap__21igVec4fArrayMetaFieldFPvi` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncC8__16igVec4fMetaFieldFPvi` | `endianSwap__16igVec4fMetaFieldFPvi` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncC8__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncCC__11igMetaFieldFP8igObject` | `endianSwapField__11igMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname4 | igMetaField 0xCC byte-swaps the field inside object in place (its 0xC8 endianSwap at object + _offset, count 1) ... |
| `vfuncCC__19igCompoundMetaFieldFP8igObject` | `endianSwapField__19igCompoundMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncCC__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfuncCC__17igStringMetaFieldFP8igObject` | `endianSwapField__17igStringMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncCC__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc5C__11igMetaFieldFv` | `getTypeSize__11igMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | igMetaField 0x5C returns the byte size of one value of the field's type (0 in the base, 1 bool/char, 8 double and ... |
| `vfunc5C__21igDependencyMetaFieldFv` | `getTypeSize__21igDependencyMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__19igCompoundMetaFieldFv` | `getTypeSize__19igCompoundMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__27igMemoryDescriptorMetaFieldFv` | `getTypeSize__27igMemoryDescriptorMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__20igBoolArrayMetaFieldFv` | `getTypeSize__20igBoolArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__15igBoolMetaFieldFv` | `getTypeSize__15igBoolMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__20igCharArrayMetaFieldFv` | `getTypeSize__20igCharArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__15igCharMetaFieldFv` | `getTypeSize__15igCharMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__22igDoubleArrayMetaFieldFv` | `getTypeSize__22igDoubleArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__17igDoubleMetaFieldFv` | `getTypeSize__17igDoubleMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__20igEnumArrayMetaFieldFv` | `getTypeSize__20igEnumArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__15igEnumMetaFieldFv` | `getTypeSize__15igEnumMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__21igFloatArrayMetaFieldFv` | `getTypeSize__21igFloatArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__16igFloatMetaFieldFv` | `getTypeSize__16igFloatMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__19igIntArrayMetaFieldFv` | `getTypeSize__19igIntArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__14igIntMetaFieldFv` | `getTypeSize__14igIntMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__20igLongArrayMetaFieldFv` | `getTypeSize__20igLongArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__15igLongMetaFieldFv` | `getTypeSize__15igLongMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__25igMemoryRefArrayMetaFieldFv` | `getTypeSize__25igMemoryRefArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__20igMemoryRefMetaFieldFv` | `getTypeSize__20igMemoryRefMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__25igObjectRefArrayMetaFieldFv` | `getTypeSize__25igObjectRefArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__20igObjectRefMetaFieldFv` | `getTypeSize__20igObjectRefMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__22igRawRefArrayMetaFieldFv` | `getTypeSize__22igRawRefArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__17igRawRefMetaFieldFv` | `getTypeSize__17igRawRefMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__14igRefMetaFieldFv` | `getTypeSize__14igRefMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__21igShortArrayMetaFieldFv` | `getTypeSize__21igShortArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__16igShortMetaFieldFv` | `getTypeSize__16igShortMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__22igStringArrayMetaFieldFv` | `getTypeSize__22igStringArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__17igStringMetaFieldFv` | `getTypeSize__17igStringMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__17igStructMetaFieldFv` | `getTypeSize__17igStructMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__28igUnsignedCharArrayMetaFieldFv` | `getTypeSize__28igUnsignedCharArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__23igUnsignedCharMetaFieldFv` | `getTypeSize__23igUnsignedCharMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__27igUnsignedIntArrayMetaFieldFv` | `getTypeSize__27igUnsignedIntArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__22igUnsignedIntMetaFieldFv` | `getTypeSize__22igUnsignedIntMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__28igUnsignedLongArrayMetaFieldFv` | `getTypeSize__28igUnsignedLongArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__23igUnsignedLongMetaFieldFv` | `getTypeSize__23igUnsignedLongMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__29igUnsignedShortArrayMetaFieldFv` | `getTypeSize__29igUnsignedShortArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__24igUnsignedShortMetaFieldFv` | `getTypeSize__24igUnsignedShortMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__23igVirtualCFuncMetaFieldFv` | `getTypeSize__23igVirtualCFuncMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__25igTrackedElementMetaFieldFv` | `getTypeSize__25igTrackedElementMetaFieldFv` | function | alchemy/alchemy_1911B0 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__20igMatrix44fMetaFieldFv` | `getTypeSize__20igMatrix44fMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__16igVec2fMetaFieldFv` | `getTypeSize__16igVec2fMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__16igVec3fMetaFieldFv` | `getTypeSize__16igVec3fMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__21igVec4fArrayMetaFieldFv` | `getTypeSize__21igVec4fArrayMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__16igVec4fMetaFieldFv` | `getTypeSize__16igVec4fMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc5C__17igVec4ucMetaFieldFv` | `getTypeSize__17igVec4ucMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc5C__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__11igMetaFieldFv` | `getTypeAlignment__11igMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | igMetaField 0x64 returns the alignment of the field's type in bytes (bool/char 1, int/enum 4, double 8, float 16 ... |
| `vfunc64__15igBoolMetaFieldFv` | `getTypeAlignment__15igBoolMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__15igCharMetaFieldFv` | `getTypeAlignment__15igCharMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__19igCompoundMetaFieldFv` | `getTypeAlignment__19igCompoundMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__17igDoubleMetaFieldFv` | `getTypeAlignment__17igDoubleMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__15igEnumMetaFieldFv` | `getTypeAlignment__15igEnumMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__16igFloatMetaFieldFv` | `getTypeAlignment__16igFloatMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__14igIntMetaFieldFv` | `getTypeAlignment__14igIntMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__15igLongMetaFieldFv` | `getTypeAlignment__15igLongMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__14igRefMetaFieldFv` | `getTypeAlignment__14igRefMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__16igShortMetaFieldFv` | `getTypeAlignment__16igShortMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__17igStructMetaFieldFv` | `getTypeAlignment__17igStructMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__23igUnsignedCharMetaFieldFv` | `getTypeAlignment__23igUnsignedCharMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__22igUnsignedIntMetaFieldFv` | `getTypeAlignment__22igUnsignedIntMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__23igUnsignedLongMetaFieldFv` | `getTypeAlignment__23igUnsignedLongMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__24igUnsignedShortMetaFieldFv` | `getTypeAlignment__24igUnsignedShortMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__23igVirtualCFuncMetaFieldFv` | `getTypeAlignment__23igVirtualCFuncMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__20igMatrix44fMetaFieldFv` | `getTypeAlignment__20igMatrix44fMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__16igVec2fMetaFieldFv` | `getTypeAlignment__16igVec2fMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__16igVec3fMetaFieldFv` | `getTypeAlignment__16igVec3fMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__16igVec4fMetaFieldFv` | `getTypeAlignment__16igVec4fMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__17igVec4ucMetaFieldFv` | `getTypeAlignment__17igVec4ucMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc64__11igMetaFieldFv (same slot, see its row) |
| `vfunc64__11igMediaFileFPvii` | `read__11igMediaFileFPvii` | function | alchemy/alchemy_1169E0 | avname4 | igFile 0x64 (pure): every override reads size * count bytes into buffer from the current position, returns the items ... |
| `vfunc64__12igMemoryFileFPvii` | `read__12igMemoryFileFPvii` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMediaFileFPvii (same slot, see its row) |
| `vfunc64__10igPsx2FileFPvii` | `read__10igPsx2FileFPvii` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc64__11igMediaFileFPvii (same slot, see its row) |
| `vfunc6C__11igMediaFileFPCvii` | `write__11igMediaFileFPCvii` | function | alchemy/alchemy_1169E0 | avname4 | igFile 0x6C (pure): writes size * count bytes from buffer (fwrite order), igPsx2File to the handle or its text buffer ... |
| `vfunc6C__12igMemoryFileFPCvii` | `write__12igMemoryFileFPCvii` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc6C__11igMediaFileFPCvii (same slot, see its row) |
| `vfunc6C__10igPsx2FileFPCvii` | `write__10igPsx2FileFPCvii` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc6C__11igMediaFileFPCvii (same slot, see its row) |
| `vfunc54__11igMediaFileFQ26igFile8OpenMode` | `open__11igMediaFileFQ26igFile8OpenMode` | function | alchemy/alchemy_1169E0 | avname4 | igFile 0x54 (pure): opens the named file in an OpenMode (igMediaFile on its media, igPsx2File through fio, igMemoryFile ... |
| `vfunc54__12igMemoryFileFQ26igFile8OpenMode` | `open__12igMemoryFileFQ26igFile8OpenMode` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__11igMediaFileFQ26igFile8OpenMode (same slot, see its row) |
| `vfunc54__10igPsx2FileFQ26igFile8OpenMode` | `open__10igPsx2FileFQ26igFile8OpenMode` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__11igMediaFileFQ26igFile8OpenMode (same slot, see its row) |
| `vfunc5C__11igMediaFileFPCcPCc` | `open__11igMediaFileFPCcPCc` | function | alchemy/alchemy_1169E0 | avname4 | igFile 0x5C (pure): fopen-style open, sets the file name, maps the mode string (r, rb, w, wb, r+, a ...) to an OpenMode ... |
| `vfunc5C__12igMemoryFileFPCcPCc` | `open__12igMemoryFileFPCcPCc` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMediaFileFPCcPCc (same slot, see its row) |
| `vfunc5C__10igPsx2FileFPCcPCc` | `open__10igPsx2FileFPCcPCc` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc5C__11igMediaFileFPCcPCc (same slot, see its row) |
| `vfunc78__11igMediaFileFv` | `flush__11igMediaFileFv` | function | alchemy/alchemy_1169E0 | avname4 | igFile 0x78 (pure): fflush; igMediaFile writes a text file's buffer back to the media, igMemoryFile and binary files ... |
| `vfunc78__12igMemoryFileFv` | `flush__12igMemoryFileFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc78__11igMediaFileFv (same slot, see its row) |
| `vfunc78__10igPsx2FileFv` | `flush__10igPsx2FileFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc78__11igMediaFileFv (same slot, see its row) |
| `vfunc7C__11igMediaFileFv` | `getc__11igMediaFileFv` | function | alchemy/alchemy_1169E0 | avname4 | igFile 0x7C (pure): returns the byte at the current position and moves on, -1 at the end or for a closed file ... |
| `vfunc7C__12igMemoryFileFv` | `getc__12igMemoryFileFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc7C__11igMediaFileFv (same slot, see its row) |
| `vfunc7C__10igPsx2FileFv` | `getc__10igPsx2FileFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc7C__11igMediaFileFv (same slot, see its row) |
| `vfunc80__11igMediaFileFi` | `ungetc__11igMediaFileFi` | function | alchemy/alchemy_1169E0 | avname4 | igFile 0x80 (pure): ungetc(c), steps the text position back when the byte there is c and returns c, -1 for binary ... |
| `vfunc80__12igMemoryFileFi` | `ungetc__12igMemoryFileFi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc80__11igMediaFileFi (same slot, see its row) |
| `vfunc80__10igPsx2FileFi` | `ungetc__10igPsx2FileFi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc80__11igMediaFileFi (same slot, see its row) |
| `vfunc90__11igMediaFileFii` | `seek__11igMediaFileFii` | function | alchemy/alchemy_1169E0 | avname4 | igFile 0x90 (pure): fseek(offset, whence) with whence 0 set, 1 current, 2 end; 0 or -1 (igMemoryFile, igMediaFile ... |
| `vfunc90__12igMemoryFileFii` | `seek__12igMemoryFileFii` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc90__11igMediaFileFii (same slot, see its row) |
| `vfunc90__10igPsx2FileFii` | `seek__10igPsx2FileFii` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc90__11igMediaFileFii (same slot, see its row) |
| `vfunc94__11igMediaFileFv` | `tell__11igMediaFileFv` | function | alchemy/alchemy_1169E0 | avname4 | igFile 0x94 (pure): ftell, the current position (igMemoryFile _iSeekPosition, igPsx2File fioLseek(handle, 0, 1) or ... |
| `vfunc94__12igMemoryFileFv` | `tell__12igMemoryFileFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc94__11igMediaFileFv (same slot, see its row) |
| `vfunc94__10igPsx2FileFv` | `tell__10igPsx2FileFv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc94__11igMediaFileFv (same slot, see its row) |
| `vfuncD8__11igMetaFieldFPvPCci` | `valueFromString__11igMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | igMetaField 0xD8 parses string into the value at value and returns the characters read (base: none read, the string's ... |
| `vfuncD8__15igBoolMetaFieldFPvPCci` | `valueFromString__15igBoolMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__15igCharMetaFieldFPvPCci` | `valueFromString__15igCharMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__19igCompoundMetaFieldFPvPCci` | `valueFromString__19igCompoundMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__17igDoubleMetaFieldFPvPCci` | `valueFromString__17igDoubleMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__15igEnumMetaFieldFPvPCci` | `valueFromString__15igEnumMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__16igFloatMetaFieldFPvPCci` | `valueFromString__16igFloatMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__14igIntMetaFieldFPvPCci` | `valueFromString__14igIntMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__15igLongMetaFieldFPvPCci` | `valueFromString__15igLongMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__14igRefMetaFieldFPvPCci` | `valueFromString__14igRefMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__16igShortMetaFieldFPvPCci` | `valueFromString__16igShortMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__17igStringMetaFieldFPvPCci` | `valueFromString__17igStringMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__17igStructMetaFieldFPvPCci` | `valueFromString__17igStructMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__23igUnsignedCharMetaFieldFPvPCci` | `valueFromString__23igUnsignedCharMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__22igUnsignedIntMetaFieldFPvPCci` | `valueFromString__22igUnsignedIntMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__23igUnsignedLongMetaFieldFPvPCci` | `valueFromString__23igUnsignedLongMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__24igUnsignedShortMetaFieldFPvPCci` | `valueFromString__24igUnsignedShortMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__23igVirtualCFuncMetaFieldFPvPCci` | `valueFromString__23igVirtualCFuncMetaFieldFPvPCci` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__20igMatrix44fMetaFieldFPvPCci` | `valueFromString__20igMatrix44fMetaFieldFPvPCci` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__16igVec2fMetaFieldFPvPCci` | `valueFromString__16igVec2fMetaFieldFPvPCci` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__16igVec3fMetaFieldFPvPCci` | `valueFromString__16igVec3fMetaFieldFPvPCci` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__16igVec4fMetaFieldFPvPCci` | `valueFromString__16igVec4fMetaFieldFPvPCci` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncD8__17igVec4ucMetaFieldFPvPCci` | `valueFromString__17igVec4ucMetaFieldFPvPCci` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncD8__11igMetaFieldFPvPCci (same slot, see its row) |
| `vfuncDC__11igMetaFieldFPvi` | `valueToString__11igMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | igMetaField 0xDC returns the value at value as an igStringRef (base: the field's name; int through sprintf, enum the ... |
| `vfuncDC__15igBoolMetaFieldFPvi` | `valueToString__15igBoolMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__15igCharMetaFieldFPvi` | `valueToString__15igCharMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__19igCompoundMetaFieldFPvi` | `valueToString__19igCompoundMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__17igDoubleMetaFieldFPvi` | `valueToString__17igDoubleMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__15igEnumMetaFieldFPvi` | `valueToString__15igEnumMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__16igFloatMetaFieldFPvi` | `valueToString__16igFloatMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__14igIntMetaFieldFPvi` | `valueToString__14igIntMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__15igLongMetaFieldFPvi` | `valueToString__15igLongMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__14igRefMetaFieldFPvi` | `valueToString__14igRefMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__16igShortMetaFieldFPvi` | `valueToString__16igShortMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__17igStringMetaFieldFPvi` | `valueToString__17igStringMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__17igStructMetaFieldFPvi` | `valueToString__17igStructMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__23igUnsignedCharMetaFieldFPvi` | `valueToString__23igUnsignedCharMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__22igUnsignedIntMetaFieldFPvi` | `valueToString__22igUnsignedIntMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__23igUnsignedLongMetaFieldFPvi` | `valueToString__23igUnsignedLongMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__24igUnsignedShortMetaFieldFPvi` | `valueToString__24igUnsignedShortMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__23igVirtualCFuncMetaFieldFPvi` | `valueToString__23igVirtualCFuncMetaFieldFPvi` | function | alchemy/alchemy_1169E0 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__20igMatrix44fMetaFieldFPvi` | `valueToString__20igMatrix44fMetaFieldFPvi` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__16igVec2fMetaFieldFPvi` | `valueToString__16igVec2fMetaFieldFPvi` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__16igVec3fMetaFieldFPvi` | `valueToString__16igVec3fMetaFieldFPvi` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__16igVec4fMetaFieldFPvi` | `valueToString__16igVec4fMetaFieldFPvi` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncDC__17igVec4ucMetaFieldFPvi` | `valueToString__17igVec4ucMetaFieldFPvi` | function | alchemy/alchemy_1C9820 | avname4 | override of vfuncDC__11igMetaFieldFPvi (same slot, see its row) |
| `vfuncD0__11igMetaFieldFP8igObjectPCci` | `fieldFromString__11igMetaFieldFP8igObjectPCci` | function | alchemy/alchemy_1169E0 | avname4 | igMetaField 0xD0 parses string into the field inside object (0xD8 valueFromString at object + _offset) and returns the ... |
| `vfuncD4__11igMetaFieldFP8igObjecti` | `fieldToString__11igMetaFieldFP8igObjecti` | function | alchemy/alchemy_1169E0 | avname4 | igMetaField 0xD4 returns the field inside object as a string (0xDC valueToString at object + _offset) |
| `vfunc84__11igMetaFieldFPCv` | `setDefaultValue__11igMetaFieldFPCv` | function | alchemy/alchemy_1169E0 | avname4 | igMetaField 0x84 sets the field's default value: sizes the _default block (func_0015C490) and copies _size bytes from ... |
| `vfunc54__10igDataListFv` | `getElementSize__10igDataListFv` | function | alchemy/alchemy_1169E0 | avname4 | igDataList 0x54 returns the byte size of one element: -1 in igDataList, sizeof(T) in every igTDataList<T> instance ... |
| `vfunc54__21igTDataList<7igVec3f>Fv` | `getElementSize__21igTDataList<7igVec3f>Fv` | function | alchemy/alchemy_1027D0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__23igTDataList<P8igObject>Fv` | `getElementSize__23igTDataList<P8igObject>Fv` | function | alchemy/alchemy_1027D0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__15igTDataList<Pv>Fv` | `getElementSize__15igTDataList<Pv>Fv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__14igTDataList<d>Fv` | `getElementSize__14igTDataList<d>Fv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__14igTDataList<f>Fv` | `getElementSize__14igTDataList<f>Fv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__15igTDataList<Uc>Fv` | `getElementSize__15igTDataList<Uc>Fv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__14igTDataList<s>Fv` | `getElementSize__14igTDataList<s>Fv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__15igTDataList<Us>Fv` | `getElementSize__15igTDataList<Us>Fv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__15igTDataList<Ui>Fv` | `getElementSize__15igTDataList<Ui>Fv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__14igTDataList<l>Fv` | `getElementSize__14igTDataList<l>Fv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__14igTDataList<i>Fv` | `getElementSize__14igTDataList<i>Fv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__14igTDataList<c>Fv` | `getElementSize__14igTDataList<c>Fv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__26igTDataList<11igStringRef>Fv` | `getElementSize__26igTDataList<11igStringRef>Fv` | function | alchemy/alchemy_1169E0 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__26igTDataList<11igMatrix44f>Fv` | `getElementSize__26igTDataList<11igMatrix44f>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__28igTDataList<13igQuaternionf>Fv` | `getElementSize__28igTDataList<13igQuaternionf>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__22igTDataList<8igVec4uc>Fv` | `getElementSize__22igTDataList<8igVec4uc>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__21igTDataList<7igVec4f>Fv` | `getElementSize__21igTDataList<7igVec4f>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__21igTDataList<7igVec2f>Fv` | `getElementSize__21igTDataList<7igVec2f>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__36igTDataList<PFP8igVolumeP7igVec3f_v>Fv` | `getElementSize__36igTDataList<PFP8igVolumeP7igVec3f_v>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__27igTDataList<PFP8igVolume_b>Fv` | `getElementSize__27igTDataList<PFP8igVolume_b>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__27igTDataList<PFP8igVolume_v>Fv` | `getElementSize__27igTDataList<PFP8igVolume_v>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__42igTDataList<PFP8igVolumePC11igMatrix44f_v>Fv` | `getElementSize__42igTDataList<PFP8igVolumePC11igMatrix44f_v>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__37igTDataList<PFP8igVolumePC7igVec3f_i>Fv` | `getElementSize__37igTDataList<PFP8igVolumePC7igVec3f_i>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__37igTDataList<PFP8igVolumePC7igVec3f_v>Fv` | `getElementSize__37igTDataList<PFP8igVolumePC7igVec3f_v>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__34igTDataList<PFP8igVolumeP5igRay_i>Fv` | `getElementSize__34igTDataList<PFP8igVolumeP5igRay_i>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__34igTDataList<PFP8igVolumeP5igRay_v>Fv` | `getElementSize__34igTDataList<PFP8igVolumeP5igRay_v>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__34igTDataList<PFP8igVolumeP5igRay_b>Fv` | `getElementSize__34igTDataList<PFP8igVolumeP5igRay_b>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__57igTDataList<PFP8igVolumeP8igVolume_19igVolumeContainment>Fv` | `getElementSize__57igTDataList<PFP8igVolumeP8igVolume_19igVolumeContainment>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__37igTDataList<PFP8igVolumeP8igVolume_v>Fv` | `getElementSize__37igTDataList<PFP8igVolumeP8igVolume_v>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__37igTDataList<PFP8igVolumeP8igVolume_i>Fv` | `getElementSize__37igTDataList<PFP8igVolumeP8igVolume_i>Fv` | function | alchemy/alchemy_1C9820 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `vfunc54__39igTDataList<PFP11igTraversalP6igNode_i>Fv` | `getElementSize__39igTDataList<PFP11igTraversalP6igNode_i>Fv` | function | alchemy/alchemy_1DDC30 | avname4 | override of vfunc54__10igDataListFv (same slot, see its row) |
| `script_op_4594B0_51` | `script_op_parts_list_by_element` | function | game/game_385700 | cdraft21 | lists the free part records of the cards whose element is g_actor_set.menu.values[0] into g_part_list in rows of five ... |
| `script_op_4243C0_42` | `script_op_board_timer_add_card` | function | game/game_3A63C0 | cdraft21 | when actor 0xFE card form has type 6, fills the first free board timer record from it (cell, card, record, power), runs ... |
| `vfunc6C__20igPsx2VertexArray1_1FiPC7igVec3f` | `setPosition__20igPsx2VertexArray1_1FiPC7igVec3f` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x6C (pure): copies a vec3 into element index of _vdata[0], the positions; igPsx2PointSpriteExt 0x88 sets ... |
| `vfunc70__20igPsx2VertexArray1_1FiP7igVec3f` | `getPosition__20igPsx2VertexArray1_1FiP7igVec3f` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x70 (pure): copies element index of _vdata[0] (positions) out; the pair of 0x6C; func_001A7940 allocates ... |
| `vfunc74__20igPsx2VertexArray1_1Fi` | `getPositionPointer__20igPsx2VertexArray1_1Fi` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x74 (pure): returns &_vdata[0][index] (positions); the pointer form of 0x70; func_001A7940 allocates ... |
| `vfunc78__20igPsx2VertexArray1_1FiPC7igVec3f` | `setNormal__20igPsx2VertexArray1_1FiPC7igVec3f` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x78 (pure): copies a vec3 into element index of _vdata[1], the normals (skinning 0x1C8800 blends ... |
| `vfunc7C__20igPsx2VertexArray1_1FiP7igVec3f` | `getNormal__20igPsx2VertexArray1_1FiP7igVec3f` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x7C (pure): copies element index of _vdata[1] (normals) out; func_001A7940 allocates _vdata[0] (vec3s) ... |
| `vfunc80__20igPsx2VertexArray1_1Fi` | `getNormalPointer__20igPsx2VertexArray1_1Fi` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x80 (pure): returns &_vdata[1][index] (normals); func_001A7940 allocates _vdata[0] (vec3s) for format ... |
| `vfunc84__16igVertexArray1_1FiPC7igVec3f` | `setBinormal__16igVertexArray1_1FiPC7igVec3f` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x84 (pure): igVertexArray1_1 copies a vec3 into _vdata[17][index] when the format has bit 0x400000 ... |
| `vfunc88__16igVertexArray1_1FiP7igVec3f` | `getBinormal__16igVertexArray1_1FiP7igVec3f` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x88 (pure): copies _vdata[17][index] out under format bit 0x400000; func_001A7940 allocates _vdata[0] ... |
| `vfunc8C__16igVertexArray1_1Fi` | `getBinormalPointer__16igVertexArray1_1Fi` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x8C (pure): returns &_vdata[17][index] under format bit 0x400000, else NULL; func_001A7940 allocates ... |
| `vfunc90__16igVertexArray1_1FiPC7igVec3f` | `setTangent__16igVertexArray1_1FiPC7igVec3f` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x90 (pure): igVertexArray1_1 copies a vec3 into _vdata[18][index] when the format has bit 0x800000 ... |
| `vfunc94__16igVertexArray1_1FiP7igVec3f` | `getTangent__16igVertexArray1_1FiP7igVec3f` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x94 (pure): copies _vdata[18][index] out under format bit 0x800000; func_001A7940 allocates _vdata[0] ... |
| `vfunc98__16igVertexArray1_1Fi` | `getTangentPointer__16igVertexArray1_1Fi` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x98 (pure): returns &_vdata[18][index] under format bit 0x800000, else NULL; func_001A7940 allocates ... |
| `vfunc9C__20igPsx2VertexArray1_1FiUi` | `setColor__20igPsx2VertexArray1_1FiUi` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x9C (pure): stores a packed colour word at _vdata[2][index] (PS2 alpha halved); igPointSpriteExt 0x90 ... |
| `vfuncA0__20igPsx2VertexArray1_1FiPC7igVec4f` | `setColor__20igPsx2VertexArray1_1FiPC7igVec4f` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0xA0 (pure): packs a float igVec4f colour into _vdata[2][index]; overload of 0x9C (same component, float ... |
| `vfuncA4__20igPsx2VertexArray1_1Fi` | `getColor__20igPsx2VertexArray1_1Fi` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0xA4 (pure): returns _vdata[2][index] packed (alpha doubled back); overload of 0xA8; func_001A7940 ... |
| `vfuncA8__20igPsx2VertexArray1_1FiP7igVec4f` | `getColor__20igPsx2VertexArray1_1FiP7igVec4f` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0xA8 (pure): unpacks _vdata[2][index] into a float igVec4f; overload of 0xA4; func_001A7940 allocates ... |
| `vfuncC0__20igPsx2VertexArray1_1FiiPC7igVec2f` | `setTextureCoord__20igPsx2VertexArray1_1FiiPC7igVec2f` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0xC0 (pure): copies a vec2 into element index of _vdata[11 + unit], texture-coordinate set unit ... |
| `vfuncC4__20igPsx2VertexArray1_1FiiP7igVec2f` | `getTextureCoord__20igPsx2VertexArray1_1FiiP7igVec2f` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0xC4 (pure): copies element index of _vdata[11 + unit] out; func_001A7940 allocates _vdata[0] (vec3s) for ... |
| `vfuncC8__20igPsx2VertexArray1_1Fii` | `getTextureCoordPointer__20igPsx2VertexArray1_1Fii` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0xC8 (pure): returns &_vdata[11 + unit][index]; func_001A7940 allocates _vdata[0] (vec3s) for format bit ... |
| `vfuncAC__16igVertexArray1_1Fiif` | `setBlendWeight__16igVertexArray1_1Fiif` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0xAC (pure): igVertexArray1_1 stores _blendWeights[weight + vertex * n], n the weights per vertex of ... |
| `vfuncB0__16igVertexArray1_1Fii` | `getBlendWeight__16igVertexArray1_1Fii` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0xB0 (pure): returns _blendWeights[weight + vertex * n]; the pair of 0xAC |
| `vfunc88__16igPointSpriteExtFiPC7igVec3f` | `setPosition__16igPointSpriteExtFiPC7igVec3f` | function | alchemy/alchemy_1911B0 | avname5 | igPointSpriteExt 0x88: sets sprite index's centre (vec3 at _vdata[16]); igPsx2PointSpriteExt calls the vertex array's ... |
| `vfunc88__20igPsx2PointSpriteExtFiPC7igVec3f` | `setPosition__20igPsx2PointSpriteExtFiPC7igVec3f` | function | alchemy/alchemy_1911B0 | avname5 | override of vfunc88__16igPointSpriteExtFiPC7igVec3f (same slot, see its row) |
| `vfunc8C__16igPointSpriteExtFiP7igVec3f` | `getPosition__16igPointSpriteExtFiP7igVec3f` | function | alchemy/alchemy_1911B0 | avname5 | igPointSpriteExt 0x8C: copies sprite index's centre out; the PS2 one-vertex form calls igVertexArray 0x70 (getPosition) |
| `vfunc8C__20igPsx2PointSpriteExtFiP7igVec3f` | `getPosition__20igPsx2PointSpriteExtFiP7igVec3f` | function | alchemy/alchemy_1911B0 | avname5 | override of vfunc8C__16igPointSpriteExtFiP7igVec3f (same slot, see its row) |
| `vfunc90__16igPointSpriteExtFiUi` | `setColor__16igPointSpriteExtFiUi` | function | alchemy/alchemy_1911B0 | avname5 | igPointSpriteExt 0x90: sets a packed colour on the sprite's six vertices through igVertexArray 0x9C (setColor) ... |
| `vfunc90__20igPsx2PointSpriteExtFiUi` | `setColor__20igPsx2PointSpriteExtFiUi` | function | alchemy/alchemy_1911B0 | avname5 | override of vfunc90__16igPointSpriteExtFiUi (same slot, see its row) |
| `vfunc94__16igPointSpriteExtFiPC7igVec4f` | `setColor__16igPointSpriteExtFiPC7igVec4f` | function | alchemy/alchemy_1911B0 | avname5 | igPointSpriteExt 0x94: sets a float colour on the six vertices through igVertexArray 0xA0 (setColor); overload of 0x90 |
| `vfunc94__20igPsx2PointSpriteExtFiPC7igVec4f` | `setColor__20igPsx2PointSpriteExtFiPC7igVec4f` | function | alchemy/alchemy_1911B0 | avname5 | override of vfunc94__16igPointSpriteExtFiPC7igVec4f (same slot, see its row) |
| `vfunc98__16igPointSpriteExtFi` | `getColor__16igPointSpriteExtFi` | function | alchemy/alchemy_1911B0 | avname5 | igPointSpriteExt 0x98: returns the first vertex's packed colour through igVertexArray 0xA4 (getColor); overload of 0x9C |
| `vfunc98__20igPsx2PointSpriteExtFi` | `getColor__20igPsx2PointSpriteExtFi` | function | alchemy/alchemy_1911B0 | avname5 | override of vfunc98__16igPointSpriteExtFi (same slot, see its row) |
| `vfunc9C__16igPointSpriteExtFiP7igVec4f` | `getColor__16igPointSpriteExtFiP7igVec4f` | function | alchemy/alchemy_1911B0 | avname5 | igPointSpriteExt 0x9C: the first vertex's float colour through igVertexArray 0xA8 (getColor); overload of 0x98 |
| `vfunc9C__20igPsx2PointSpriteExtFiP7igVec4f` | `getColor__20igPsx2PointSpriteExtFiP7igVec4f` | function | alchemy/alchemy_1911B0 | avname5 | override of vfunc9C__16igPointSpriteExtFiP7igVec4f (same slot, see its row) |
| `vfuncA0__16igPointSpriteExtFiiPC7igVec2f` | `setTextureCoord__16igPointSpriteExtFiiPC7igVec2f` | function | alchemy/alchemy_1911B0 | avname5 | igPointSpriteExt 0xA0: sets corner corner's texture coordinate of sprite index through igVertexArray 0xC0/0xC4 on its ... |
| `vfuncA0__20igPsx2PointSpriteExtFiiPC7igVec2f` | `setTextureCoord__20igPsx2PointSpriteExtFiiPC7igVec2f` | function | alchemy/alchemy_1911B0 | avname5 | override of vfuncA0__16igPointSpriteExtFiiPC7igVec2f (same slot, see its row) |
| `vfuncA4__16igPointSpriteExtFiiP7igVec2f` | `getTextureCoord__16igPointSpriteExtFiiP7igVec2f` | function | alchemy/alchemy_1911B0 | avname5 | igPointSpriteExt 0xA4: copies corner corner's texture coordinate out through igVertexArray 0xC4 (getTextureCoord) |
| `vfuncA4__20igPsx2PointSpriteExtFiiP7igVec2f` | `getTextureCoord__20igPsx2PointSpriteExtFiiP7igVec2f` | function | alchemy/alchemy_1911B0 | avname5 | override of vfuncA4__16igPointSpriteExtFiiP7igVec2f (same slot, see its row) |
| `vfuncA8__16igPointSpriteExtFii` | `getTextureCoordPointer__16igPointSpriteExtFii` | function | alchemy/alchemy_1911B0 | avname5 | igPointSpriteExt 0xA8: returns igVertexArray 0xC8 (getTextureCoordPointer) of the corner's vertex |
| `vfuncA8__20igPsx2PointSpriteExtFii` | `getTextureCoordPointer__20igPsx2PointSpriteExtFii` | function | alchemy/alchemy_1911B0 | avname5 | override of vfuncA8__16igPointSpriteExtFii (same slot, see its row) |
| `vfunc54__15igPsx2SemaphoreFv` | `create__15igPsx2SemaphoreFv` | function | alchemy/alchemy_1169E0 | avname5 | igSemaphore 0x54 (pure): igPsx2Semaphore makes the kernel semaphore (CreateSema) from _maxCount/_initCount, fails when ... |
| `vfunc58__15igPsx2SemaphoreFv` | `destroy__15igPsx2SemaphoreFv` | function | alchemy/alchemy_1169E0 | avname5 | igSemaphore 0x58 (pure): igPsx2Semaphore DeleteSema(_semaID) and sets _semaID -1; igAliasMemoryPool 0x80 calls it ... |
| `vfunc70__15igPsx2SemaphoreFv` | `getCount__15igPsx2SemaphoreFv` | function | alchemy/alchemy_1169E0 | avname5 | igSemaphore 0x70 (pure): igPsx2Semaphore returns the kernel count (ReferSemaStatus), _initCount before the semaphore ... |
| `vfunc5C__16igVertexArray1_1Fv` | `getVertexFormat__16igVertexArray1_1Fv` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x5C (pure): igVertexArray1_1 returns &_vertexFormat (the format word, an igStructMetaField, so by ... |
| `vfunc58__20igPsx2VertexArray1_1FPUiiiP15igVisualContext` | `configure__20igPsx2VertexArray1_1FPUiiiP15igVisualContext` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0x58 (pure): sets the array up once for count vertices of a format (format, count, usage flags, _vdata ... |
| `vfuncE0__16igVertexArray1_1FPUiiiP15igVisualContext` | `reconfigure__16igVertexArray1_1FPUiiiP15igVisualContext` | function | alchemy/alchemy_1911B0 | avname5 | igVertexArray 0xE0 (pure): igVertexArray1_1 builds a new array, configures it (0x58) with the new format and count ... |
| `vfunc60__11igTraversalFv` | `getTimeLong__11igTraversalFv` | function | alchemy/alchemy_1DDC30 | avname5 | igTraversal 0x60: returns the traversal's time, _timeLong when _userTimeState is set, else the global timer's ... |
| `vfunc60__17igCommonTraversalFv` | `getTimeLong__17igCommonTraversalFv` | function | alchemy/alchemy_1DDC30 | avname5 | override of vfunc60__11igTraversalFv (same slot, see its row) |
| `vfunc58__10igSkeletonFv` | `getBoneCount__10igSkeletonFv` | function | alchemy/alchemy_1DDC30 | avname5 | igAnimationHierarchy 0x58 (pure): igSkeleton returns _boneInfoList->_count; 0x6C loops up to it |
| `vfunc60__10igSkeletonFi` | `getBoneName__10igSkeletonFi` | function | alchemy/alchemy_1DDC30 | avname5 | igAnimationHierarchy 0x60 (pure): igSkeleton returns bone index's _name string (D_0042F108 when unnamed) |
| `vfunc64__10igSkeletonFPCc` | `findBone__10igSkeletonFPCc` | function | alchemy/alchemy_1DDC30 | avname5 | igAnimationHierarchy 0x64 (pure): igSkeleton returns the index of the bone whose _name matches without case, -1 when ... |
| `vfunc68__10igSkeletonFi` | `getBoneParent__10igSkeletonFi` | function | alchemy/alchemy_1DDC30 | avname5 | igAnimationHierarchy 0x68 (pure): igSkeleton returns bone index's _parentIdx |
| `vfunc6C__10igSkeletonFiPi` | `getNextChild__10igSkeletonFiPi` | function | alchemy/alchemy_1DDC30 | avname5 | igAnimationHierarchy 0x6C (pure): igSkeleton returns the next bone from *iterator whose _parentIdx is index and moves ... |
| `vfunc70__10igSkeletonFi` | `getChildCount__10igSkeletonFi` | function | alchemy/alchemy_1DDC30 | avname5 | igAnimationHierarchy 0x70 (pure): igSkeleton counts the children of bone index through 0x6C |
| `vfunc74__10igSkeletonFii` | `getChild__10igSkeletonFii` | function | alchemy/alchemy_1DDC30 | avname5 | igAnimationHierarchy 0x74 (pure): igSkeleton returns child n of bone index through 0x6C, -1 past the last |
| `vfunc58__15igPsx2LongTimerFv` | `getResolution__15igPsx2LongTimerFv` | function | alchemy/alchemy_1169E0 | avname5 | igTimer 0x58 (pure): igPsx2LongTimer returns 108 ns, one tick of the EE timer at the bus clock / 16 (147.456 MHz / 16 = ... |
| `vfunc54__11igLongTimerFv` | `getResolutionSeconds__11igLongTimerFv` | function | alchemy/alchemy_1169E0 | avname5 | igTimer 0x54 (pure): igLongTimer returns 0x58 (getResolution) in seconds; long slots in nanoseconds keep the plain name ... |
| `vfunc60__11igLongTimerFv` | `getElapsedTime__11igLongTimerFv` | function | alchemy/alchemy_1169E0 | avname5 | igTimer 0x60 (pure): igLongTimer returns _additionalTime, plus the clock (0x8C) minus _startTime while running ... |
| `vfunc5C__11igLongTimerFv` | `getElapsedSeconds__11igLongTimerFv` | function | alchemy/alchemy_1169E0 | avname5 | igTimer 0x5C (pure): igLongTimer returns 0x60 (getElapsedTime) in seconds; long slots in nanoseconds keep the plain ... |
| `vfunc64__11igLongTimerFv` | `start__11igLongTimerFv` | function | alchemy/alchemy_1169E0 | avname5 | igTimer 0x64 (pure): igLongTimer clears _isStopped and sets _startTime from the clock when stopped |
| `vfunc68__11igLongTimerFv` | `stop__11igLongTimerFv` | function | alchemy/alchemy_1169E0 | avname5 | igTimer 0x68 (pure): igLongTimer banks the time since _startTime into _additionalTime and sets _isStopped when running |
| `vfunc6C__11igLongTimerFv` | `reset__11igLongTimerFv` | function | alchemy/alchemy_1169E0 | avname5 | igTimer 0x6C (pure): igLongTimer sets _additionalTime to _resetTime and restarts _startTime when running, keeping the ... |
| `vfunc70__11igLongTimerFv` | `resetAndStop__11igLongTimerFv` | function | alchemy/alchemy_1169E0 | avname5 | igTimer 0x70 (pure): igLongTimer sets _isStopped and _additionalTime = _resetTime |
| `vfunc74__11igLongTimerFv` | `resetAndStart__11igLongTimerFv` | function | alchemy/alchemy_1169E0 | avname5 | igTimer 0x74 (pure): igLongTimer clears _isStopped, sets _additionalTime = _resetTime and _startTime from the clock |
| `vfunc78__11igLongTimerFd` | `setResetSeconds__11igLongTimerFd` | function | alchemy/alchemy_1169E0 | avname5 | igTimer 0x78 (pure): igLongTimer calls setResetTime with seconds * 1e9; long slots in nanoseconds keep the plain name ... |
| `vfunc80__11igLongTimerFv` | `getResetSeconds__11igLongTimerFv` | function | alchemy/alchemy_1169E0 | avname5 | igTimer 0x80 (pure): igLongTimer returns getResetTime in seconds; long slots in nanoseconds keep the plain name as ... |
| `vfunc8C__15igPsx2LongTimerFv` | `getCurrentTime__15igPsx2LongTimerFv` | function | alchemy/alchemy_1169E0 | avname5 | igTimer 0x8C (pure): igPsx2LongTimer returns the clock in nanoseconds (ig_ps2_timer_get_nanoseconds); start, stop and ... |
| `UnkActorTemp` | `TempActor` | type | - | typename7 | an Actor with its own ActorInfo at 0x240 (0x268 bytes); func_0037C660 constructs it implicitly (actor.h) |
| `UnkSortActor` | `TempActor` | type | - | typename7 | the same stack actor in script_op_459650_33 (actor.h) |
| `UnkActorTemp34A` | `UnkTempActor` | type | - | typename7 | the same 0x268-byte stack actor view as actor.h's UnkTempActor (explicit constructor calls; TempActor's comment) |
| `UnkActorTemp` | `UnkTempActor` | type | - | typename7 | the same stack actor view (script_op_stage_values_load, script_op_part_list_build) |
| `UnkSceneNode` | `igAttrSet` | type | - | typename7 | light.h's view: 0x20 is igAttrSet's _attributes, slot 0x58 igNode's getParent; parents and func_00337F00's reference ... |
| `UnkCardWord` | `BattleCardWord` | type | - | typename7 | the 16-bit word at BattleCard 0x6 (level:4, flag4, unk6_5, id:9, unk6_15); script_op_set_attacker_card takes its address |
| `UnkBattleCardBits` | `BattleCard` | type | - | typename7 | a copy of BattleCard with the 0x6 word as a member |
| `script_op_4157B0_14` | `script_op_actor_place_at_cursor` | function | game/game_2D2310 | cdraft22 | puts an actor (card list entry or actor code op[1], cases 2/3 moving the cursor to it and back) at the centre of the ... |
| `vfunc64__20igPsx2VertexArray1_1FP17igVertexArrayLocki` | `lock__20igPsx2VertexArray1_1FP17igVertexArrayLocki` | function | alchemy/alchemy_1911B0 | avname6 | igVertexArray 0x64 (pure): igPsx2VertexArray1_1 fills the igVertexArrayLock's data and stride (and count when 0) for ... |
| `vfunc68__20igPsx2VertexArray1_1FP17igVertexArrayLocki` | `unlock__20igPsx2VertexArray1_1FP17igVertexArrayLocki` | function | alchemy/alchemy_1911B0 | avname6 | igVertexArray 0x68 (pure): igPsx2VertexArray1_1 releases the lock 0x64 filled; every caller passes the lock it took ... |
| `vfunc7C__15igPsx2SemaphoreFb` | `wait__15igPsx2SemaphoreFb` | function | alchemy/alchemy_1169E0 | avname6 | igSemaphore 0x7C (pure): igPsx2Semaphore calls WaitSema when block is set, else PollSema; igEventTracker's scoped lock ... |
| `vfunc74__15igPsx2SemaphoreFv` | `signal__15igPsx2SemaphoreFv` | function | alchemy/alchemy_1169E0 | avname6 | igSemaphore 0x74 (pure): igPsx2Semaphore calls SignalSema; the release after every 0x7C(true) (ruling avname5) |
| `vfunc58__10igPsx2FileFv` | `close__10igPsx2FileFv` | function | alchemy/alchemy_1169E0 | avname6 | igFile 0x58 (pure): every override closes the file (igMediaFile/igPsx2File flush, close the handle, free the buffer ... |
| `vfunc58__11igMediaFileFv` | `close__11igMediaFileFv` | function | alchemy/alchemy_1169E0 | avname6 | override of vfunc58__10igPsx2FileFv (same slot, see its row) |
| `vfunc58__12igMemoryFileFv` | `close__12igMemoryFileFv` | function | alchemy/alchemy_1169E0 | avname6 | override of vfunc58__10igPsx2FileFv (same slot, see its row) |
| `vfunc60__10igPsx2FileFv` | `fclose__10igPsx2FileFv` | function | alchemy/alchemy_1169E0 | avname6 | igFile 0x60 (pure): every override only calls 0x58; it pairs with 0x5C, the fopen-style open(name, mode): the image ... |
| `vfunc60__11igMediaFileFv` | `fclose__11igMediaFileFv` | function | alchemy/alchemy_1169E0 | avname6 | override of vfunc60__10igPsx2FileFv (same slot, see its row) |
| `vfunc60__12igMemoryFileFv` | `fclose__12igMemoryFileFv` | function | alchemy/alchemy_1169E0 | avname6 | override of vfunc60__10igPsx2FileFv (same slot, see its row) |
| `vfunc70__10igPsx2FileFPCce` | `scanf__10igPsx2FileFPCce` | function | alchemy/alchemy_1169E0 | avname6 | igFile 0x70 (pure): igMediaFile/igPsx2File read the text buffer like fscanf (each conversion through sscanf with %n) ... |
| `vfunc70__11igMediaFileFPCce` | `scanf__11igMediaFileFPCce` | function | alchemy/alchemy_1169E0 | avname6 | override of vfunc70__10igPsx2FileFPCce (same slot, see its row) |
| `vfunc70__12igMemoryFileFPCce` | `scanf__12igMemoryFileFPCce` | function | alchemy/alchemy_1169E0 | avname6 | override of vfunc70__10igPsx2FileFPCce (same slot, see its row) |
| `vfunc74__10igPsx2FileFPCce` | `printf__10igPsx2FileFPCce` | function | alchemy/alchemy_1169E0 | avname6 | igFile 0x74 (pure): igMediaFile/igPsx2File format through vsprintf into a 16 KB buffer and write it into the text ... |
| `vfunc74__11igMediaFileFPCce` | `printf__11igMediaFileFPCce` | function | alchemy/alchemy_1169E0 | avname6 | override of vfunc74__10igPsx2FileFPCce (same slot, see its row) |
| `vfunc74__12igMemoryFileFPCce` | `printf__12igMemoryFileFPCce` | function | alchemy/alchemy_1169E0 | avname6 | override of vfunc74__10igPsx2FileFPCce (same slot, see its row) |
| `vfunc94__17igGeometryAttr1_5F11IG_GFX_DRAWUiUi` | `setPrimitives__17igGeometryAttr1_5F11IG_GFX_DRAWUiUi` | function | alchemy/alchemy_1027D0 | avname6 | igGeometryAttr 0x94 (pure): igGeometryAttr1_5 sets _primType, _numPrims and _offset, and sizes _stripLengths for strips ... |
| `vfunc98__17igGeometryAttr1_5FiUi` | `setPrimLength__17igGeometryAttr1_5FiUi` | function | alchemy/alchemy_1027D0 | avname6 | igGeometryAttr 0x98 (pure): igGeometryAttr1_5 sets the length of primitive index in _stripLengths (igPrimLengthArray ... |
| `vfunc60__17igPrimLengthArrayFUiUi` | `setLength__17igPrimLengthArrayFUiUi` | function | alchemy/alchemy_1911B0 | avname6 | igPrimLengthArray 0x60: stores strip index's length in _lengthData; igGeometryAttr1_5's setPrimLength calls it |
| `vfunc64__17igPrimLengthArrayFUi` | `getLength__17igPrimLengthArrayFUi` | function | alchemy/alchemy_1911B0 | avname6 | igPrimLengthArray 0x64: returns strip index's length from _lengthData; the getter of 0x60 |
| `vfunc54__26igGenericCapabilityManagerFi` | `getCapability__26igGenericCapabilityManagerFi` | function | alchemy/alchemy_1911B0 | avname6 | igCapabilityManager 0x54 (pure): returns a capability's value (igGenericCapabilityManager 1 for all ... |
| `vfunc54__32igVisualContextCapabilityManagerFi` | `getCapability__32igVisualContextCapabilityManagerFi` | function | alchemy/alchemy_1911B0 | avname6 | override of vfunc54__26igGenericCapabilityManagerFi (same slot, see its row) |
| `vfunc8C__19igPsx2VisualContextFi` | `getCapability__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname6 | igVisualContext 0x8C (pure): igPsx2VisualContext returns a capability's value through a 29-case switch (0 640, 1 448 ... |
| `vfunc54__22igTransformSequence1_5FR11igMatrix44fl` | `getMatrix__22igTransformSequence1_5FR11igMatrix44fl` | function | alchemy/alchemy_1DDC30 | avname6 | igTransformSource 0x54 (pure): igTransformSequence1_5 fills m with the matrix at time (offset by _keyframeTimeOffset ... |
| `vfunc94__11igTransformFl` | `updateMatrix__11igTransformFl` | function | alchemy/alchemy_1DDC30 | avname6 | igTransform 0x94: refreshes _m from _transformInput's getMatrix at time when there is a source; the traversal pushes ... |
| `UnkActorTemp353` | `UnkTempActor` | type | - | typename8 | the same 0x268-byte stack actor view as actor.h's UnkTempActor (explicit constructor calls) |
| `UnkLitObject` | `igLightSet` | type | - | typename8 | light.h EntryLightSet.refs: lightset_init instantiates igLightSet, list at 0x1C is _lights |
| `script_op_4594B0_3` | `script_op_players_points_init` | function | game/game_37E970 | cdraft23 | sets both player records' points and gain from unk1E and the unk24_4 nibble and their bounds from the operand (999 with ... |
| `func_00328FD0` | `board_marker_place_entries` | function | game/game_3239B0 | cdraft23 | places (arg 2 set) the board marker entry index, or all four for a negative index, at the cursor cell snapped from ... |
| `vfunc70__17igArenaMemoryPoolFv` | `activate__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | igMemoryPool 0x70 (pure): every pool clears its statistics and sets _isActive (igStackMemoryPool only with its memory ... |
| `vfunc70__17igAliasMemoryPoolFv` | `activate__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc70__17igArenaMemoryPoolFv (same slot, see its row) |
| `vfunc70__18igMallocMemoryPoolFv` | `activate__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc70__17igArenaMemoryPoolFv (same slot, see its row) |
| `vfunc70__17igStackMemoryPoolFv` | `activate__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc70__17igArenaMemoryPoolFv (same slot, see its row) |
| `vfunc74__17igArenaMemoryPoolFv` | `reset__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | igMemoryPool 0x74 (pure): igAliasMemoryPool clears its statistics, igStackMemoryPool empties the stack ... |
| `vfunc74__17igAliasMemoryPoolFv` | `reset__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc74__17igArenaMemoryPoolFv (same slot, see its row) |
| `vfunc74__17igStackMemoryPoolFv` | `reset__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc74__17igArenaMemoryPoolFv (same slot, see its row) |
| `vfunc74__18igMallocMemoryPoolFv` | `reset__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc74__17igArenaMemoryPoolFv (same slot, see its row) |
| `vfunc78__17igArenaMemoryPoolFv` | `deactivate__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | igMemoryPool 0x78 (pure): every pool clears _isActive (alias, stack and arena reset through 0x74 first); the ark core's ... |
| `vfunc78__17igAliasMemoryPoolFv` | `deactivate__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc78__17igArenaMemoryPoolFv (same slot, see its row) |
| `vfunc78__17igStackMemoryPoolFv` | `deactivate__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc78__17igArenaMemoryPoolFv (same slot, see its row) |
| `vfunc78__18igMallocMemoryPoolFv` | `deactivate__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc78__17igArenaMemoryPoolFv (same slot, see its row) |
| `vfunc84__17igArenaMemoryPoolFUl` | `setSize__17igArenaMemoryPoolFUl` | function | alchemy/alchemy_1169E0 | avname7 | igMemoryPool 0x84 (pure): igMallocMemoryPool stores _size and succeeds; alias, stack and arena pools fail; the game's ... |
| `vfunc84__17igAliasMemoryPoolFUl` | `setSize__17igAliasMemoryPoolFUl` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc84__17igArenaMemoryPoolFUl (same slot, see its row) |
| `vfunc84__18igMallocMemoryPoolFUl` | `setSize__18igMallocMemoryPoolFUl` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc84__17igArenaMemoryPoolFUl (same slot, see its row) |
| `vfunc84__17igStackMemoryPoolFUl` | `setSize__17igStackMemoryPoolFUl` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc84__17igArenaMemoryPoolFUl (same slot, see its row) |
| `vfunc88__17igArenaMemoryPoolFv` | `getSize__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | igMemoryPool 0x88 (pure): igMallocMemoryPool returns _size, igStackMemoryPool _totalSize, igArenaMemoryPool the arena ... |
| `vfunc88__17igAliasMemoryPoolFv` | `getSize__17igAliasMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc88__17igArenaMemoryPoolFv (same slot, see its row) |
| `vfunc88__18igMallocMemoryPoolFv` | `getSize__18igMallocMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc88__17igArenaMemoryPoolFv (same slot, see its row) |
| `vfunc88__17igStackMemoryPoolFv` | `getSize__17igStackMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc88__17igArenaMemoryPoolFv (same slot, see its row) |
| `vfuncC0__11igMetaFieldFPvPvP11igDirectoryb` | `valueToMemory__11igMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | igMetaField 0xC0: writes one value from data into memory for an IGB file (byte-swapped when swap is set; strings as a ... |
| `vfuncC0__19igCompoundMetaFieldFPvPvP11igDirectoryb` | `valueToMemory__19igCompoundMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC0__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC0__25igMemoryRefArrayMetaFieldFPvPvP11igDirectoryb` | `valueToMemory__25igMemoryRefArrayMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC0__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC0__25igObjectRefArrayMetaFieldFPvPvP11igDirectoryb` | `valueToMemory__25igObjectRefArrayMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC0__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC0__22igRawRefArrayMetaFieldFPvPvP11igDirectoryb` | `valueToMemory__22igRawRefArrayMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC0__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC0__14igRefMetaFieldFPvPvP11igDirectoryb` | `valueToMemory__14igRefMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC0__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC0__22igStringArrayMetaFieldFPvPvP11igDirectoryb` | `valueToMemory__22igStringArrayMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC0__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC0__17igStringMetaFieldFPvPvP11igDirectoryb` | `valueToMemory__17igStringMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC0__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC4__11igMetaFieldFPvPvP11igDirectoryb` | `valueFromMemory__11igMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | igMetaField 0xC4: reads one value from memory into data (byte-swapped when swap is set; a memory reference from its ... |
| `vfuncC4__19igCompoundMetaFieldFPvPvP11igDirectoryb` | `valueFromMemory__19igCompoundMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC4__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC4__25igMemoryRefArrayMetaFieldFPvPvP11igDirectoryb` | `valueFromMemory__25igMemoryRefArrayMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC4__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC4__20igMemoryRefMetaFieldFPvPvP11igDirectoryb` | `valueFromMemory__20igMemoryRefMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC4__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC4__25igObjectRefArrayMetaFieldFPvPvP11igDirectoryb` | `valueFromMemory__25igObjectRefArrayMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC4__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC4__20igObjectRefMetaFieldFPvPvP11igDirectoryb` | `valueFromMemory__20igObjectRefMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC4__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC4__22igRawRefArrayMetaFieldFPvPvP11igDirectoryb` | `valueFromMemory__22igRawRefArrayMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC4__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC4__14igRefMetaFieldFPvPvP11igDirectoryb` | `valueFromMemory__14igRefMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC4__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC4__22igStringArrayMetaFieldFPvPvP11igDirectoryb` | `valueFromMemory__22igStringArrayMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC4__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfuncC4__17igStringMetaFieldFPvPvP11igDirectoryb` | `valueFromMemory__17igStringMetaFieldFPvPvP11igDirectoryb` | function | alchemy/alchemy_1169E0 | avname7 | override of vfuncC4__11igMetaFieldFPvPvP11igDirectoryb (same slot, see its row) |
| `vfunc54__11igMetaFieldFv` | `getTypeField__11igMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | igMetaField 0x54: every field class returns its one registered instance in the meta-field type list D_00470AE8 ... |
| `vfunc54__14igIntMetaFieldFv` | `getTypeField__14igIntMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__19igCompoundMetaFieldFv` | `getTypeField__19igCompoundMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__23igVirtualCFuncMetaFieldFv` | `getTypeField__23igVirtualCFuncMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__24igUnsignedShortMetaFieldFv` | `getTypeField__24igUnsignedShortMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__29igUnsignedShortArrayMetaFieldFv` | `getTypeField__29igUnsignedShortArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__23igUnsignedLongMetaFieldFv` | `getTypeField__23igUnsignedLongMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__28igUnsignedLongArrayMetaFieldFv` | `getTypeField__28igUnsignedLongArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__22igUnsignedIntMetaFieldFv` | `getTypeField__22igUnsignedIntMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__27igUnsignedIntArrayMetaFieldFv` | `getTypeField__27igUnsignedIntArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__23igUnsignedCharMetaFieldFv` | `getTypeField__23igUnsignedCharMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__28igUnsignedCharArrayMetaFieldFv` | `getTypeField__28igUnsignedCharArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__17igStructMetaFieldFv` | `getTypeField__17igStructMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__17igStringMetaFieldFv` | `getTypeField__17igStringMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__22igStringArrayMetaFieldFv` | `getTypeField__22igStringArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__16igShortMetaFieldFv` | `getTypeField__16igShortMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__21igShortArrayMetaFieldFv` | `getTypeField__21igShortArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__14igRefMetaFieldFv` | `getTypeField__14igRefMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__17igRawRefMetaFieldFv` | `getTypeField__17igRawRefMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__22igRawRefArrayMetaFieldFv` | `getTypeField__22igRawRefArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__20igObjectRefMetaFieldFv` | `getTypeField__20igObjectRefMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__25igObjectRefArrayMetaFieldFv` | `getTypeField__25igObjectRefArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__20igMemoryRefMetaFieldFv` | `getTypeField__20igMemoryRefMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__25igMemoryRefArrayMetaFieldFv` | `getTypeField__25igMemoryRefArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__15igLongMetaFieldFv` | `getTypeField__15igLongMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__20igLongArrayMetaFieldFv` | `getTypeField__20igLongArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__19igIntArrayMetaFieldFv` | `getTypeField__19igIntArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__16igFloatMetaFieldFv` | `getTypeField__16igFloatMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__21igFloatArrayMetaFieldFv` | `getTypeField__21igFloatArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__15igEnumMetaFieldFv` | `getTypeField__15igEnumMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__20igEnumArrayMetaFieldFv` | `getTypeField__20igEnumArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__17igDoubleMetaFieldFv` | `getTypeField__17igDoubleMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__22igDoubleArrayMetaFieldFv` | `getTypeField__22igDoubleArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__15igCharMetaFieldFv` | `getTypeField__15igCharMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__20igCharArrayMetaFieldFv` | `getTypeField__20igCharArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__15igBoolMetaFieldFv` | `getTypeField__15igBoolMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__20igBoolArrayMetaFieldFv` | `getTypeField__20igBoolArrayMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__27igMemoryDescriptorMetaFieldFv` | `getTypeField__27igMemoryDescriptorMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__21igDependencyMetaFieldFv` | `getTypeField__21igDependencyMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__25igTrackedElementMetaFieldFv` | `getTypeField__25igTrackedElementMetaFieldFv` | function | alchemy/alchemy_1911B0 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__17igVec4ucMetaFieldFv` | `getTypeField__17igVec4ucMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__16igVec4fMetaFieldFv` | `getTypeField__16igVec4fMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__21igVec4fArrayMetaFieldFv` | `getTypeField__21igVec4fArrayMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__16igVec3fMetaFieldFv` | `getTypeField__16igVec3fMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__16igVec2fMetaFieldFv` | `getTypeField__16igVec2fMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc54__20igMatrix44fMetaFieldFv` | `getTypeField__20igMatrix44fMetaFieldFv` | function | alchemy/alchemy_1C9820 | avname7 | override of vfunc54__11igMetaFieldFv (same slot, see its row) |
| `vfunc60__9igContextFPCc` | `getExtension__9igContextFPCc` | function | alchemy/alchemy_1169E0 | avname7 | igContext 0x60: returns the context's instance of the extension class named name, found in _pExtInstances or created ... |
| `vfuncE4__19igPsx2VisualContextFP13igVertexArray` | `setVertexArray__19igPsx2VisualContextFP13igVertexArray` | function | alchemy/alchemy_1911B0 | avname7 | igVisualContext 0xE4 (pure): igPsx2VisualContext binds _pVertexArray (counting a redundant bind); the setter of ... |
| `vfuncE8__19igPsx2VisualContextFP12igIndexArray` | `setIndexArray__19igPsx2VisualContextFP12igIndexArray` | function | alchemy/alchemy_1911B0 | avname7 | igVisualContext 0xE8 (pure): igPsx2VisualContext binds _pIndexArray (counting a redundant bind); the setter of ... |
| `vfuncF4__19igPsx2VisualContextFP17igPrimLengthArray` | `setStripLengthArray__19igPsx2VisualContextFP17igPrimLengthArray` | function | alchemy/alchemy_1911B0 | avname7 | igVisualContext 0xF4 (pure): igPsx2VisualContext binds _pStripLengthArray (counting a redundant bind), the binary's ... |
| `vfuncCC__16igVertexArray1_1Fif` | `setPointSpriteSize__16igVertexArray1_1Fif` | function | alchemy/alchemy_1911B0 | avname7 | igVertexArray 0xCC (pure): igVertexArray1_1 stores a one-float point-sprite size (format bits 20-21 = 1 ... |
| `vfuncD4__16igVertexArray1_1Fi7igVec2f` | `setPointSpriteSize__16igVertexArray1_1Fi7igVec2f` | function | alchemy/alchemy_1911B0 | avname7 | igVertexArray 0xD4 (pure): the two-float form of 0xCC (format bits 20-21 = 2), stored halved in _vdata[15]; overload of ... |
| `vfuncD0__16igVertexArray1_1Fi` | `getPointSpriteSize__16igVertexArray1_1Fi` | function | alchemy/alchemy_1911B0 | avname7 | igVertexArray 0xD0 (pure): igVertexArray1_1 returns the one-float size of 0xCC, doubled back; overload of 0xD8 |
| `vfuncD8__16igVertexArray1_1FiP7igVec2f` | `getPointSpriteSize__16igVertexArray1_1FiP7igVec2f` | function | alchemy/alchemy_1911B0 | avname7 | igVertexArray 0xD8 (pure): copies the two-float size of 0xD4 out, doubled back; overload of 0xD0 |
| `vfunc54__7igImageFP7igImageb` | `copy__7igImageFP7igImageb` | function | alchemy/alchemy_1911B0 | avname7 | igImage 0x54: copies other's size, depth, order, format, name, row bytes and channel bits into the image, and the ... |
| `vfunc54__14igFileImagePngFP7igImageb` | `copy__14igFileImagePngFP7igImageb` | function | alchemy/alchemy_1911B0 | avname7 | override of vfunc54__7igImageFP7igImageb (same slot, see its row) |
| `vfunc54__11igPsx2ImageFP7igImageb` | `copy__11igPsx2ImageFP7igImageb` | function | alchemy/alchemy_1911B0 | avname7 | override of vfunc54__7igImageFP7igImageb (same slot, see its row) |
| `func_003C8560` | `ai_decide_tied_actors` | function | game/game_3BC880 | bigname12 | the last AI decision stage of script_op_ai_turn: serves only AISettings kinds 20 (partner in arg), 8 (group leader) and ... |
| `func_00378830` | `battle_side_move_cursor_wrap` | function | game/game_378090 | bigname12 | script_op_416240_2's cursor mover for mask 0x20: d-pad moves that always wrap round the list or row, one-column lists ... |
| `func_00378C20` | `battle_side_move_cursor_paged` | function | game/game_378090 | bigname12 | script_op_416240_2's cursor mover for mask 0x800: pages of unk04 items, page number cursor / unk04 into byte 1 and the ... |
| `func_00353ED0` | `script_op_part_list_page` | function | game/game_353BD0 | bigname12 | entry 95 of the 0x417200 table: writes the 30 g_part_list entries of the cursor's page as card glyph pairs (blank for ... |
| `script_op_4594B0_2` | `script_op_duelists_setup` | function | game/game_37E970 | bigname12 | sets both duelist records' kind (0x38) and fields from the g_player_char_data records op[0] and op[1], clears side 1's ... |
| `script_op_4594B0_63` | `script_op_element_choice_apply` | function | game/game_385700 | bigname12 | applies the chosen g_shop_card_list entry (cards 0x11C-0x123): grants the parts of its message-group-9 card list ... |
| `func_003CBEB0` | `ai_rate_actor_danger` | function | game/game_3BC880 | bigname12 | sums danger signs for an actor: HP below half (1), weaker and smaller side (1 each), 4 per foe nearer than the nearest ... |
| `func_002AB330` | `pad_select` | function | game/game_2A7270 | bigname12 | sets g_pad (and returns it) to pad slot 0, slot 1, the current or other player's slot or a merged slot by the mode in ... |
| `func_003C6690` | `ai_plan_same_card_attacks` | function | game/game_3BC880 | bigname12 | the vars.unk149 0 planner: queues two attacks on one target by two actors of the same card from different cells, the ... |
| `func_003555E0` | `script_op_slot_row_first_half` | function | game/game_353BD0 | bigname12 | entry 102 of the 0x417200 table: the card numbers of item slots 0-4 of the slot cursor row D_004934E6, the column ... |
| `func_00355970` | `script_op_slot_row_second_half` | function | game/game_353BD0 | bigname12 | entry 103: the same for slots 5-9 of the row |
| `func_00339E10` | `entry_chain_set_color` | function | game/game_337FF0 | bigname12 | scales the given RGBA by the entry's colour bytes 0x106-0x109 and sets (or animates over frames) its track colour ... |
| `UnkMsgKey` | `MsgGroupInfo` | type | - | typename9 | the key game_2E7D50 and game_2F9AF0 pass to msg_group_load, which game_30A050 defines with message.h MsgGroupInfo |
| `BoardTimerCard` | `BoardTimer` | type | - | typename9 | the same 8-byte board timer record; board.h BoardTimer now has its u16 bit-field layout |
| `ScriptStateCopy` | `ScriptThread` | type | - | typename9 | script_thread_run view of the thread head; ScriptThread now holds the stack, instruction and register blocks |
| `UnkAngleTable` | `AngleTable` | type | - | typename9 | six f32 angles in degrees copied whole to the stack (D_004158C0 in game_2D9980, g_target_turn_angles in game_3AC190) |
| `UnkVarBlock` | `ScriptVarBlock` | type | - | typename9 | one 11-word block of script variables (g_script_var_blocks holds four) |
| `script_op_415250_19` | `script_op_anim2d_set_play_marks` | function | game/game_2BB7A0 | bigname13 | sub-ops store a frame as the item's seek target 0xC8 (0, 3, 4), loop start 0xC0 (1) or stop time 0xC4 (2) ... |
| `script_op_4243C0_54` | `script_op_actors_attach_to_entry_nodes` | function | game/game_3A63C0 | bigname13 | for each operand slot of g_board entrySlots (0xFF ends), casts a ray down at each live actor against the entry's ... |
| `script_op_4243C0_56` | `script_op_actors_detach_nodes` | function | game/game_3A63C0 | bigname13 | clears actor 0x1B8/0x1C0 and flag 0x400 of every live actor attached by script_op_actors_attach_to_entry_nodes, moves ... |
| `func_003563C0` | `script_op_ring_text_ids_two_before` | function | game/game_353BD0 | bigname13 | entry 106 of the 0x417200 table: script_op_ring_text's ring tables and menus[0]->chosen, two entries before the base ... |
| `func_0030AE40` | `msg_buf_put_number_capped` | function | game/game_30A050 | bigname13 | writes a number in the digit glyphs 0x80-0x89 with msg_buf_put_number's width and padding flags, all 0x89 (nines) when ... |
| `func_0032EB50` | `track_init` | function | game/game_32E630 | bigname13 | stores __vt__5Track at 0xA4 and sets up the base Track fields (reference array, ref0C from its node argument ... |
| `func_00331340` | `timed_track_init` | function | game/game_32E630 | bigname13 | calls track_init, stores __vt__10TimedTrack and makes the igTimeTransform; the C-linkage TimedTrack helpers are ... |
| `func_00331C80` | `anim_track_init` | function | game/game_32E630 | bigname13 | calls track_init and stores __vt__9AnimTrack; the C-linkage AnimTrack helpers are anim_track_* |
| `script_op_415540_6` | `script_op_board_slot_track_setup` | function | game/game_2CB350 | bigname13 | calls Track::setup (slot 0x24) and setSpeed on the track of the stage entry of g_board entrySlots[op[0]] and on its ... |
| `script_op_415750_6` | `script_op_actor_raise_over_cell` | function | game/game_2D2310 | bigname13 | moves the current actor's y (xform_move_y_to) to its cell centre's y plus 8, 2 or 4 (op[0]) after pointing the camera ... |
| `script_op_415750_7` | `script_op_actor_lower_to_cell` | function | game/game_2D2310 | bigname13 | moves the current actor's y back to 0.4 + 1.25 * its cell height (the cell surface) over 0x14 frames, clearing flags ... |
| `script_op_4174A0_29` | `script_op_pick_least_owned_cards` | function | game/game_37E970 | bigname13 | sub-op 0 takes three of the eight card ids of message group 9 entry 0xB with the fewest present parts ... |
| `script_op_4594B0_40` | `script_op_shop_buy_marked` | function | game/game_385700 | cdraft24 | for each marked g_shop_card_list entry gives the card its first free part record (and with flag 0x463 an item record) ... |
| `vfunc68__11igMetaFieldFP8igObject` | `resetByValue__11igMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | igMetaField 0x68: reset method 0, kResetByValue of the binary's ResetType enum (D_003EE1E0/D_003EE1F0, values 0-3 ... |
| `vfunc68__19igCompoundMetaFieldFP8igObject` | `resetByValue__19igCompoundMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc68__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc68__20igMemoryRefMetaFieldFP8igObject` | `resetByValue__20igMemoryRefMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc68__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc68__25igObjectRefArrayMetaFieldFP8igObject` | `resetByValue__25igObjectRefArrayMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc68__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc68__20igObjectRefMetaFieldFP8igObject` | `resetByValue__20igObjectRefMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc68__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc68__17igStringMetaFieldFP8igObject` | `resetByValue__17igStringMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc68__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc68__23igVirtualCFuncMetaFieldFP8igObject` | `resetByValue__23igVirtualCFuncMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc68__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc70__11igMetaFieldFP8igObject` | `resetByReference__11igMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | igMetaField 0x70: reset method 2, kResetByReference of the ResetType enum; func_0015C5E0 calls it for _resetMethod 2 ... |
| `vfunc70__19igCompoundMetaFieldFP8igObject` | `resetByReference__19igCompoundMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc70__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc70__25igObjectRefArrayMetaFieldFP8igObject` | `resetByReference__25igObjectRefArrayMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc70__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc70__20igObjectRefMetaFieldFP8igObject` | `resetByReference__20igObjectRefMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc70__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc70__23igVirtualCFuncMetaFieldFP8igObject` | `resetByReference__23igVirtualCFuncMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc70__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc6C__11igMetaFieldFv` | `resetByNoReset__11igMetaFieldFv` | function | alchemy/alchemy_1169E0 | avname8 | igMetaField 0x6C: reset method 3, kResetByNoReset of the ResetType enum; func_0015C5E0 calls it for _resetMethod 3; the ... |
| `vfunc88__11igMetaFieldFP8igObjectPv` | `copyByValue__11igMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | igMetaField 0x88: copy method 0 (func_0015C970); the base copies the field's bytes, igObjectRefMetaField deep-copies ... |
| `vfunc88__19igCompoundMetaFieldFP8igObjectPv` | `copyByValue__19igCompoundMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc88__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc88__20igMemoryRefMetaFieldFP8igObjectPv` | `copyByValue__20igMemoryRefMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc88__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc88__25igObjectRefArrayMetaFieldFP8igObjectPv` | `copyByValue__25igObjectRefArrayMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc88__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc88__20igObjectRefMetaFieldFP8igObjectPv` | `copyByValue__20igObjectRefMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc88__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc88__17igStringMetaFieldFP8igObjectPv` | `copyByValue__17igStringMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc88__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc8C__11igMetaFieldFP8igObjectPv` | `copyByReference__11igMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | igMetaField 0x8C: copy method 1 (func_0015C970); igObjectRefMetaField and igObjectRefArrayMetaField make the field ... |
| `vfunc8C__19igCompoundMetaFieldFP8igObjectPv` | `copyByReference__19igCompoundMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc8C__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc8C__25igObjectRefArrayMetaFieldFP8igObjectPv` | `copyByReference__25igObjectRefArrayMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc8C__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc8C__20igObjectRefMetaFieldFP8igObjectPv` | `copyByReference__20igObjectRefMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc8C__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc90__11igMetaFieldFP8igObjectPv` | `copyByValueShallow__11igMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | igMetaField 0x90: copy method 2 (func_0015C970); igObjectRefMetaField shallow-copies the referenced object ... |
| `vfunc90__20igMemoryRefMetaFieldFP8igObjectPv` | `copyByValueShallow__20igMemoryRefMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc90__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc90__25igObjectRefArrayMetaFieldFP8igObjectPv` | `copyByValueShallow__25igObjectRefArrayMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc90__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc90__20igObjectRefMetaFieldFP8igObjectPv` | `copyByValueShallow__20igObjectRefMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc90__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc90__17igStringMetaFieldFP8igObjectPv` | `copyByValueShallow__17igStringMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc90__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc94__11igMetaFieldFP8igObjectPv` | `copyByReset__11igMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | igMetaField 0x94: copy method 3 (func_0015C970); every body resets the target field instead of copying (the base ... |
| `vfunc94__19igCompoundMetaFieldFP8igObjectPv` | `copyByReset__19igCompoundMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc94__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc94__25igObjectRefArrayMetaFieldFP8igObjectPv` | `copyByReset__25igObjectRefArrayMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc94__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc94__20igObjectRefMetaFieldFP8igObjectPv` | `copyByReset__20igObjectRefMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc94__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfuncAC__11igMetaFieldFP8igObjectP8igObject` | `isAlikeExactly__11igMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | igMetaField 0xAC: compare method 0 (func_0015CF50); the base compares the bytes, igObjectRefMetaField compares the ... |
| `vfuncAC__19igCompoundMetaFieldFP8igObjectP8igObject` | `isAlikeExactly__19igCompoundMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncAC__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncAC__20igMemoryRefMetaFieldFP8igObjectP8igObject` | `isAlikeExactly__20igMemoryRefMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncAC__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncAC__25igObjectRefArrayMetaFieldFP8igObjectP8igObject` | `isAlikeExactly__25igObjectRefArrayMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncAC__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncAC__20igObjectRefMetaFieldFP8igObjectP8igObject` | `isAlikeExactly__20igObjectRefMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncAC__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncAC__17igStringMetaFieldFP8igObjectP8igObject` | `isAlikeExactly__17igStringMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncAC__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncB0__11igMetaFieldFP8igObjectP8igObject` | `isAlikeDeep__11igMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | igMetaField 0xB0: compare method 1 (func_0015CF50); igObjectRefMetaField compares the referenced objects with the deep ... |
| `vfuncB0__19igCompoundMetaFieldFP8igObjectP8igObject` | `isAlikeDeep__19igCompoundMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncB0__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncB0__20igMemoryRefMetaFieldFP8igObjectP8igObject` | `isAlikeDeep__20igMemoryRefMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncB0__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncB0__25igObjectRefArrayMetaFieldFP8igObjectP8igObject` | `isAlikeDeep__25igObjectRefArrayMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncB0__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncB0__20igObjectRefMetaFieldFP8igObjectP8igObject` | `isAlikeDeep__20igObjectRefMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncB0__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncB0__17igStringMetaFieldFP8igObjectP8igObject` | `isAlikeDeep__17igStringMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncB0__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncB4__11igMetaFieldFP8igObjectP8igObject` | `isAlikeShallow__11igMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | igMetaField 0xB4: compare method 2 (func_0015CF50); igObjectRefMetaField compares the referenced objects with the ... |
| `vfuncB4__19igCompoundMetaFieldFP8igObjectP8igObject` | `isAlikeShallow__19igCompoundMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncB4__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncB4__20igMemoryRefMetaFieldFP8igObjectP8igObject` | `isAlikeShallow__20igMemoryRefMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncB4__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncB4__25igObjectRefArrayMetaFieldFP8igObjectP8igObject` | `isAlikeShallow__25igObjectRefArrayMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncB4__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncB4__20igObjectRefMetaFieldFP8igObjectP8igObject` | `isAlikeShallow__20igObjectRefMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncB4__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncB4__17igStringMetaFieldFP8igObjectP8igObject` | `isAlikeShallow__17igStringMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfuncB4__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfunc74__11igMetaFieldFP8igObject` | `constructField__11igMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | igMetaField 0x74: builds the field in a new object when the field is marked _construct (igObjectRefMetaField and ... |
| `vfunc74__19igCompoundMetaFieldFP8igObject` | `constructField__19igCompoundMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc74__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc74__20igMemoryRefMetaFieldFP8igObject` | `constructField__20igMemoryRefMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc74__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc74__25igObjectRefArrayMetaFieldFP8igObject` | `constructField__25igObjectRefArrayMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc74__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc74__20igObjectRefMetaFieldFP8igObject` | `constructField__20igObjectRefMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc74__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc74__17igStringMetaFieldFP8igObject` | `constructField__17igStringMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc74__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc78__11igMetaFieldFP8igObject` | `destructField__11igMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | igMetaField 0x78: every override acts only when the field is marked _destruct (references released, the memory block ... |
| `vfunc78__19igCompoundMetaFieldFP8igObject` | `destructField__19igCompoundMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc78__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc78__20igMemoryRefMetaFieldFP8igObject` | `destructField__20igMemoryRefMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc78__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc78__25igObjectRefArrayMetaFieldFP8igObject` | `destructField__25igObjectRefArrayMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc78__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc78__20igObjectRefMetaFieldFP8igObject` | `destructField__20igObjectRefMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc78__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc78__22igStringArrayMetaFieldFP8igObject` | `destructField__22igStringArrayMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc78__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc78__17igStringMetaFieldFP8igObject` | `destructField__17igStringMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname8 | override of vfunc78__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc74__6igAttrFP19igCapabilityManager` | `getUnitCount__6igAttrFP19igCapabilityManager` | function | alchemy/alchemy_1027D0 | avname8 | igAttr 0x74: how many units the attribute's class has; igAttr answers 1, the texture attributes (with _unitID, igAttr's ... |
| `vfunc74__19igBlendFunctionAttrFP19igCapabilityManager` | `getUnitCount__19igBlendFunctionAttrFP19igCapabilityManager` | function | alchemy/alchemy_1027D0 | avname8 | override of vfunc74__6igAttrFP19igCapabilityManager (same slot, see its row) |
| `vfunc74__17igTextureBindAttrFP19igCapabilityManager` | `getUnitCount__17igTextureBindAttrFP19igCapabilityManager` | function | alchemy/alchemy_1027D0 | avname8 | override of vfunc74__6igAttrFP19igCapabilityManager (same slot, see its row) |
| `vfunc74__24igTextureCoordSourceAttrFP19igCapabilityManager` | `getUnitCount__24igTextureCoordSourceAttrFP19igCapabilityManager` | function | alchemy/alchemy_1027D0 | avname8 | override of vfunc74__6igAttrFP19igCapabilityManager (same slot, see its row) |
| `vfunc74__21igTextureFunctionAttrFP19igCapabilityManager` | `getUnitCount__21igTextureFunctionAttrFP19igCapabilityManager` | function | alchemy/alchemy_1027D0 | avname8 | override of vfunc74__6igAttrFP19igCapabilityManager (same slot, see its row) |
| `vfunc74__19igTextureMatrixAttrFP19igCapabilityManager` | `getUnitCount__19igTextureMatrixAttrFP19igCapabilityManager` | function | alchemy/alchemy_1027D0 | avname8 | override of vfunc74__6igAttrFP19igCapabilityManager (same slot, see its row) |
| `vfunc74__24igTextureMatrixStateAttrFP19igCapabilityManager` | `getUnitCount__24igTextureMatrixStateAttrFP19igCapabilityManager` | function | alchemy/alchemy_1027D0 | avname8 | override of vfunc74__6igAttrFP19igCapabilityManager (same slot, see its row) |
| `vfunc74__18igTextureStateAttrFP19igCapabilityManager` | `getUnitCount__18igTextureStateAttrFP19igCapabilityManager` | function | alchemy/alchemy_1027D0 | avname8 | override of vfunc74__6igAttrFP19igCapabilityManager (same slot, see its row) |
| `vfunc74__19igTextureUnloadAttrFP19igCapabilityManager` | `getUnitCount__19igTextureUnloadAttrFP19igCapabilityManager` | function | alchemy/alchemy_1027D0 | avname8 | override of vfunc74__6igAttrFP19igCapabilityManager (same slot, see its row) |
| `vfunc74__23igVertexBlendMatrixAttrFP19igCapabilityManager` | `getUnitCount__23igVertexBlendMatrixAttrFP19igCapabilityManager` | function | alchemy/alchemy_1027D0 | avname8 | override of vfunc74__6igAttrFP19igCapabilityManager (same slot, see its row) |
| `vfunc7C__11igMetaFieldFP8igObject` | `clearReferences__11igMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | igMetaField 0x7C: func_0015F6C0 runs it on each field the class adds when an object is made (func_0015EF40 ... |
| `vfunc7C__19igCompoundMetaFieldFP8igObject` | `clearReferences__19igCompoundMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc7C__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc7C__14igRefMetaFieldFP8igObject` | `clearReferences__14igRefMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc7C__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc80__11igMetaFieldFP8igObject` | `releaseReferences__11igMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | igMetaField 0x80: func_0015FA50 runs it on each field the class adds when an object is freed (ig_object_release, after ... |
| `vfunc80__19igCompoundMetaFieldFP8igObject` | `releaseReferences__19igCompoundMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc80__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc80__25igObjectRefArrayMetaFieldFP8igObject` | `releaseReferences__25igObjectRefArrayMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc80__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc80__20igObjectRefMetaFieldFP8igObject` | `releaseReferences__20igObjectRefMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc80__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfunc80__14igRefMetaFieldFP8igObject` | `releaseReferences__14igRefMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc80__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfuncBC__11igMetaFieldFP8igObject` | `getMemorySize__11igMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | igMetaField 0xBC: the bytes the field's memory form takes in an IGB file (valueToMemory 0xC0 writes it): the base ... |
| `vfuncBC__19igCompoundMetaFieldFP8igObject` | `getMemorySize__19igCompoundMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncBC__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfuncBC__17igStringMetaFieldFP8igObject` | `getMemorySize__17igStringMetaFieldFP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncBC__11igMetaFieldFP8igObject (same slot, see its row) |
| `vfuncB4__16igVertexArray1_1Fv` | `normalizeBlendWeights__16igVertexArray1_1Fv` | function | alchemy/alchemy_1911B0 | avname9 | igVertexArray 0xB4: sets each vertex's last blend weight to 1 minus the sum of the others (at least 0), so the weights ... |
| `vfunc318__19igPsx2VisualContextFi` | `pushMatrix__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname9 | igVisualContext 0x318: pushes matrix stack index (0 projection, 1 model view, 2 texture, 10-13 blend), duplicating its ... |
| `vfunc31C__19igPsx2VisualContextFi` | `popMatrix__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname9 | igVisualContext 0x31C: pops matrix stack index and sends the new top to the PS2 layer (func_002515F0); the pair of ... |
| `vfunc320__19igPsx2VisualContextFiPC11igMatrix44f` | `setMatrix__19igPsx2VisualContextFiPC11igMatrix44f` | function | alchemy/alchemy_1911B0 | avname9 | igVisualContext 0x320: replaces the top of matrix stack index with matrix (pushing when empty) and sends it to the PS2 ... |
| `vfunc324__19igPsx2VisualContextFiP11igMatrix44f` | `pushPreMultiplyMatrix__19igPsx2VisualContextFiP11igMatrix44f` | function | alchemy/alchemy_1911B0 | avname9 | igVisualContext 0x324: pushes matrix stack index with its top pre-multiplied by matrix (igMatrixStack::pushPreMultiply) ... |
| `vfunc328__19igPsx2VisualContextFiP11igMatrix44f` | `pushPostMultiplyMatrix__19igPsx2VisualContextFiP11igMatrix44f` | function | alchemy/alchemy_1911B0 | avname9 | igVisualContext 0x328: pushes matrix stack index with its top post-multiplied by matrix ... |
| `vfunc32C__19igPsx2VisualContextFiPC11igMatrix44f` | `preMultiplyMatrix__19igPsx2VisualContextFiPC11igMatrix44f` | function | alchemy/alchemy_1911B0 | avname9 | igVisualContext 0x32C: pre-multiplies the top of matrix stack index by matrix in place (igMatrixStack::preMultiplyTop) ... |
| `vfunc330__19igPsx2VisualContextFiPC11igMatrix44f` | `postMultiplyMatrix__19igPsx2VisualContextFiPC11igMatrix44f` | function | alchemy/alchemy_1911B0 | avname9 | igVisualContext 0x330: post-multiplies the top of matrix stack index by matrix in place, then loads it through 0x320 ... |
| `vfunc334__19igPsx2VisualContextFiR11igMatrix44f` | `getMatrix__19igPsx2VisualContextFiR11igMatrix44f` | function | alchemy/alchemy_1911B0 | avname9 | igVisualContext 0x334: copies the top of matrix stack index into matrix; the getter of 0x320 setMatrix |
| `func_00120B30` | `getMetaEnum_ResetType` | function | alchemy/alchemy_1169E0 | avname9 | returns the igMetaEnum of ResetType (the name string D_00426FC0, values D_003EE1E0/D_003EE1F0), as the getMetaEnum_* ... |
| `vfunc9C__11igMetaFieldFP8igObjectiPCc` | `printField__11igMetaFieldFP8igObjectiPCc` | function | alchemy/alchemy_1169E0 | avname9 | igMetaField 0x9C: prints the object's field as one line, indent then the field name and value ("%s%s = %s\n" through ... |
| `vfunc9C__19igCompoundMetaFieldFP8igObjectiPCc` | `printField__19igCompoundMetaFieldFP8igObjectiPCc` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc9C__11igMetaFieldFP8igObjectiPCc (same slot, see its row) |
| `vfunc9C__20igMemoryRefMetaFieldFP8igObjectiPCc` | `printField__20igMemoryRefMetaFieldFP8igObjectiPCc` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc9C__11igMetaFieldFP8igObjectiPCc (same slot, see its row) |
| `vfunc9C__20igObjectRefMetaFieldFP8igObjectiPCc` | `printField__20igObjectRefMetaFieldFP8igObjectiPCc` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc9C__11igMetaFieldFP8igObjectiPCc (same slot, see its row) |
| `vfunc9C__17igRawRefMetaFieldFP8igObjectiPCc` | `printField__17igRawRefMetaFieldFP8igObjectiPCc` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc9C__11igMetaFieldFP8igObjectiPCc (same slot, see its row) |
| `vfunc5C__17igCallStackTracerFv` | `hasSymbols__17igCallStackTracerFv` | function | alchemy/alchemy_1169E0 | avname9 | igCallStackTracer 0x5C: true when the core context has a symbol table holding symbols (igSymbolTable 0x54 ... |
| `vfunc5C__21igPsx2CallStackTracerFv` | `hasSymbols__21igPsx2CallStackTracerFv` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc5C__17igCallStackTracerFv (same slot, see its row) |
| `vfunc54__13igSymbolTableFv` | `getSymbolCount__13igSymbolTableFv` | function | alchemy/alchemy_1169E0 | avname9 | igSymbolTable 0x54: _symbols->_count / 4, four words per symbol; the pair of 0x58 setSymbolCount |
| `vfunc58__13igSymbolTableFi` | `setSymbolCount__13igSymbolTableFi` | function | alchemy/alchemy_1169E0 | avname9 | igSymbolTable 0x58: sets the number of symbols to count (count * 4 words), growing the word list when needed; the pair ... |
| `vfunc5C__13igSymbolTableFiPciPUiPUiPci` | `getSymbol__13igSymbolTableFiPciPUiPUiPci` | function | alchemy/alchemy_1169E0 | avname9 | igSymbolTable 0x5C: copies symbol index out (name, start address, size, source file name), zeroing the outputs and ... |
| `vfunc60__13igSymbolTableFUi` | `findSymbolIndex__13igSymbolTableFUi` | function | alchemy/alchemy_1169E0 | avname9 | igSymbolTable 0x60: the index of the symbol whose range holds address (a hash probe from slot 0x70's start), -1 when ... |
| `vfunc64__13igSymbolTableFUiPciPUiPUiPciPi` | `findSymbol__13igSymbolTableFUiPciPUiPUiPciPi` | function | alchemy/alchemy_1169E0 | avname9 | igSymbolTable 0x64: finds the symbol holding address (0x60 findSymbolIndex) and copies it out through 0x5C getSymbol ... |
| `vfunc13C__17igAliasMemoryPoolFPv` | `getBlockSize__17igAliasMemoryPoolFPv` | function | alchemy/alchemy_1169E0 | avname9 | igMemoryPool 0x13C: a block's size, from its header (igMallocMemoryPool, igArenaMemoryPool), the bytes to the end of ... |
| `vfunc13C__17igArenaMemoryPoolFPv` | `getBlockSize__17igArenaMemoryPoolFPv` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc13C__17igAliasMemoryPoolFPv (same slot, see its row) |
| `vfunc13C__18igMallocMemoryPoolFPv` | `getBlockSize__18igMallocMemoryPoolFPv` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc13C__17igAliasMemoryPoolFPv (same slot, see its row) |
| `vfunc13C__17igStackMemoryPoolFPv` | `getBlockSize__17igStackMemoryPoolFPv` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc13C__17igAliasMemoryPoolFPv (same slot, see its row) |
| `vfunc140__17igAliasMemoryPoolFPv` | `containsBlock__17igAliasMemoryPoolFPv` | function | alchemy/alchemy_1169E0 | avname9 | igMemoryPool 0x140: true when block belongs to this pool (igStackMemoryPool: inside _rawMemory, igMallocMemoryPool: its ... |
| `vfunc140__17igArenaMemoryPoolFPv` | `containsBlock__17igArenaMemoryPoolFPv` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc140__17igAliasMemoryPoolFPv (same slot, see its row) |
| `vfunc140__18igMallocMemoryPoolFPv` | `containsBlock__18igMallocMemoryPoolFPv` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc140__17igAliasMemoryPoolFPv (same slot, see its row) |
| `vfunc140__17igStackMemoryPoolFPv` | `containsBlock__17igStackMemoryPoolFPv` | function | alchemy/alchemy_1169E0 | avname9 | override of vfunc140__17igAliasMemoryPoolFPv (same slot, see its row) |
| `vfunc70__7igImageF21IG_GFX_TEXTURE_FORMAT` | `setFormat__7igImageF21IG_GFX_TEXTURE_FORMAT` | function | alchemy/alchemy_1911B0 | avname9 | igImage 0x70: stores format into _pfmt (the binary's IG_GFX_TEXTURE_FORMAT field) and, unless the format is ... |
| `vfunc5C__12igIndexArrayFiUii` | `lock16__12igIndexArrayFiUii` | function | alchemy/alchemy_1911B0 | avname9 | igIndexArray 0x5C: returns a pointer to 16-bit index index (IG_GFX_INDEX_SIZE_16_BIT), released by 0x64 unlock ... |
| `vfunc60__12igIndexArrayFiUii` | `lock32__12igIndexArrayFiUii` | function | alchemy/alchemy_1911B0 | avname9 | igIndexArray 0x60: returns a pointer to 32-bit index index (IG_GFX_INDEX_SIZE_32_BIT), released by 0x64 unlock; the ... |
| `vfunc64__12igIndexArrayFPviUii` | `unlock__12igIndexArrayFPviUii` | function | alchemy/alchemy_1911B0 | avname9 | igIndexArray 0x64: unlock of the pointer 0x5C lock16 or 0x60 lock32 returned (func_002211F0), empty in the base ... |
| `vfunc6C__12igIndexArrayFUiUs` | `setIndex16__12igIndexArrayFUiUs` | function | alchemy/alchemy_1911B0 | avname9 | igIndexArray 0x6C: stores a 16-bit index at index; 0x74 setIndex calls it for IG_GFX_INDEX_SIZE_16_BIT |
| `vfunc70__12igIndexArrayFUiUi` | `setIndex32__12igIndexArrayFUiUi` | function | alchemy/alchemy_1911B0 | avname9 | igIndexArray 0x70: stores a 32-bit index at index; 0x74 setIndex calls it for IG_GFX_INDEX_SIZE_32_BIT (same signature ... |
| `vfunc74__12igIndexArrayFUiUi` | `setIndex__12igIndexArrayFUiUi` | function | alchemy/alchemy_1911B0 | avname9 | igIndexArray 0x74: stores index index at the array's _dataSize through 0x70 setIndex32 or 0x6C setIndex16 |
| `vfunc78__12igIndexArrayFUi` | `getIndex16__12igIndexArrayFUi` | function | alchemy/alchemy_1911B0 | avname9 | igIndexArray 0x78: returns 16-bit index index; 0x80 getIndex calls it for IG_GFX_INDEX_SIZE_16_BIT |
| `vfunc7C__12igIndexArrayFUi` | `getIndex32__12igIndexArrayFUi` | function | alchemy/alchemy_1911B0 | avname9 | igIndexArray 0x7C: returns 32-bit index index; 0x80 getIndex calls it for IG_GFX_INDEX_SIZE_32_BIT |
| `vfunc80__12igIndexArrayFUi` | `getIndex__12igIndexArrayFUi` | function | alchemy/alchemy_1911B0 | avname9 | igIndexArray 0x80: returns index index at the array's _dataSize through 0x7C getIndex32 or 0x78 getIndex16; the ... |
| `vfuncA0__11igMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv` | `visitReferences__11igMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv` | function | alchemy/alchemy_1169E0 | avname9 | igMetaField 0xA0: visits the objects the field refers to with function and userData (igObjectRefMetaField runs ... |
| `vfuncA0__19igCompoundMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv` | `visitReferences__19igCompoundMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncA0__11igMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv (same slot, see its row) |
| `vfuncA0__25igMemoryRefArrayMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv` | `visitReferences__25igMemoryRefArrayMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncA0__11igMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv (same slot, see its row) |
| `vfuncA0__20igMemoryRefMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv` | `visitReferences__20igMemoryRefMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncA0__11igMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv (same slot, see its row) |
| `vfuncA0__25igObjectRefArrayMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv` | `visitReferences__25igObjectRefArrayMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncA0__11igMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv (same slot, see its row) |
| `vfuncA0__20igObjectRefMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv` | `visitReferences__20igObjectRefMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncA0__11igMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv (same slot, see its row) |
| `vfuncA4__11igMetaFieldFP8igObjectP11igDirectory` | `addToDirectory__11igMetaFieldFP8igObjectP11igDirectory` | function | alchemy/alchemy_1169E0 | avname9 | igMetaField 0xA4: adds the field's data to directory and returns its entry index, -1 when not persistent ... |
| `vfuncA4__19igCompoundMetaFieldFP8igObjectP11igDirectory` | `addToDirectory__19igCompoundMetaFieldFP8igObjectP11igDirectory` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncA4__11igMetaFieldFP8igObjectP11igDirectory (same slot, see its row) |
| `vfuncA4__20igMemoryRefMetaFieldFP8igObjectP11igDirectory` | `addToDirectory__20igMemoryRefMetaFieldFP8igObjectP11igDirectory` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncA4__11igMetaFieldFP8igObjectP11igDirectory (same slot, see its row) |
| `vfuncA4__17igRawRefMetaFieldFP8igObjectP11igDirectory` | `addToDirectory__17igRawRefMetaFieldFP8igObjectP11igDirectory` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncA4__11igMetaFieldFP8igObjectP11igDirectory (same slot, see its row) |
| `vfuncA8__11igMetaFieldFP8igObjectP8igObject` | `compare__11igMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | igMetaField 0xA8: compares the field in two objects, 0 when alike (the base 1 when the exact per-field test ... |
| `vfuncA8__19igCompoundMetaFieldFP8igObjectP8igObject` | `compare__19igCompoundMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncA8__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncA8__20igObjectRefMetaFieldFP8igObjectP8igObject` | `compare__20igObjectRefMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncA8__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncA8__14igRefMetaFieldFP8igObjectP8igObject` | `compare__14igRefMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncA8__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `vfuncA8__17igStringMetaFieldFP8igObjectP8igObject` | `compare__17igStringMetaFieldFP8igObjectP8igObject` | function | alchemy/alchemy_1169E0 | avname9 | override of vfuncA8__11igMetaFieldFP8igObjectP8igObject (same slot, see its row) |
| `D_50AB80` | `_end` | data | data_46E620 | tools9 | crt0's end of .bss: _start (sdk.s) clears .bss from D_0046E800 up to it and passes it to InitHeap (syscall 0x3D) as the ... |
| `vfunc64__9igIGBFileFv` | `getCurrentPlace__9igIGBFileFv` | function | alchemy/alchemy_1169E0 | avname10 | igIGBFile 0x64: returns the current place in the file's buffer, _chunk + _chunkPlace when the file is open for reading ... |
| `vfunc60__9igIGBFileFPc` | `setCurrentPlace__9igIGBFileFPc` | function | alchemy/alchemy_1169E0 | avname10 | igIGBFile 0x60: moves the current buffer place to place: when reading it moves _chunkPlace and _bufferPlace by the same ... |
| `vfunc60__10igDirEntryFP9igIGBFile` | `getSharedEntry__10igDirEntryFP9igIGBFile` | function | alchemy/alchemy_1169E0 | avname10 | igDirEntry 0x60: returns the entry that stands for this one in the file: the base returns itself, igMemoryDirEntry and ... |
| `vfunc60__16igMemoryDirEntryFP9igIGBFile` | `getSharedEntry__16igMemoryDirEntryFP9igIGBFile` | function | alchemy/alchemy_1169E0 | avname10 | override of vfunc60__10igDirEntryFP9igIGBFile (same slot, see its row) |
| `vfunc60__16igObjectDirEntryFP9igIGBFile` | `getSharedEntry__16igObjectDirEntryFP9igIGBFile` | function | alchemy/alchemy_1169E0 | avname10 | override of vfunc60__10igDirEntryFP9igIGBFile (same slot, see its row) |
| `vfunc54__8igFolderFPCc` | `getFilePath__8igFolderFPCc` | function | alchemy/alchemy_1169E0 | avname10 | igFolder 0x54: returns a new igStringObj holding _folderName and name joined by "%s/%s"; the database and registry ... |
| `vfunc58__11igMetaFieldFP8igObjectPv` | `fieldFromValue__11igMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname10 | igMetaField 0x58: sets the field inside object from the value at value: the base copies _size bytes to object + ... |
| `vfunc58__20igObjectRefMetaFieldFP8igObjectPv` | `fieldFromValue__20igObjectRefMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname10 | override of vfunc58__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc58__17igStringMetaFieldFP8igObjectPv` | `fieldFromValue__17igStringMetaFieldFP8igObjectPv` | function | alchemy/alchemy_1169E0 | avname10 | override of vfunc58__11igMetaFieldFP8igObjectPv (same slot, see its row) |
| `vfunc310__19igPsx2VisualContextFii` | `setMatrixStackDepth__19igPsx2VisualContextFii` | function | alchemy/alchemy_1911B0 | avname10 | igVisualContext 0x310: grows matrix stack matrix (0 projection, 1 model view, 2 texture, 10-13 blend, with their ... |
| `vfunc314__19igPsx2VisualContextFi` | `getMatrixStackDepth__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname10 | igVisualContext 0x314: returns the capacity of matrix stack matrix (0, 1, 2, 10-13), 0 for any other index; the pair of ... |
| `vfunc110__19igPsx2VisualContextFiUiUi` | `drawPrimitives__19igPsx2VisualContextFiUiUi` | function | alchemy/alchemy_1911B0 | avname10 | igVisualContext 0x110: draws count primitives of type prim (0 points, 1 lines, 2 line strip, 3 triangles, 4 triangle ... |
| `vfunc118__15igVisualContextFiUiUi` | `drawUnindexedPrimitives__15igVisualContextFiUiUi` | function | alchemy/alchemy_1911B0 | avname10 | igVisualContext 0x118: unbinds the current index array (setIndexArray NULL), draws through 0x110 drawPrimitives and ... |
| `vfunc78__17igCommonTraversalFl` | `pushTimeLong__17igCommonTraversalFl` | function | alchemy/alchemy_1DDC30 | avname10 | igCommonTraversal 0x78: pushes time onto _timeStack, whose top 0x60 getTimeLong then returns; vfunc58 and game_3D4F40 ... |
| `vfunc7C__17igCommonTraversalFv` | `popTimeLong__17igCommonTraversalFv` | function | alchemy/alchemy_1DDC30 | avname10 | igCommonTraversal 0x7C: pops the top of _timeStack pushed by 0x78 pushTimeLong |
| `vfunc1C8__19igPsx2VisualContextFib` | `setTexEnable__19igPsx2VisualContextFib` | function | alchemy/alchemy_1911B0 | avname10 | igVisualContext 0x1C8: turns texturing on or off for texture unit unitID (clamped to 15) and stores it in the binary's ... |
| `vfunc1CC__19igPsx2VisualContextFi` | `getTexEnable__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname10 | igVisualContext 0x1CC: returns _texEnable for texture unit unitID (clamped to 15), set by 0x1C8 setTexEnable |
| `vfunc7C__17igTextureBindAttrFP13igTextureAttr` | `setTexture__17igTextureBindAttrFP13igTextureAttr` | function | alchemy/alchemy_1027D0 | avname10 | igTextureBindAttr 0x7C: stores texture in the attribute's _texture (a counted reference); the setter of the binary's ... |
| `vfunc78__15igColorMaskAttrFbbbb` | `setMask__15igColorMaskAttrFbbbb` | function | alchemy/alchemy_1027D0 | avname10 | igColorMaskAttr 0x78: stores the four channel write masks _red, _green, _blue and _alpha from its four arguments in ... |
| `script_op_4157B0_10` | `script_op_actors_move_onto_board` | function | game/game_2D2310 | bigname14 | entry 10 of jtbl_004157B0: for the actors op[0] picks (0xFF all, 0x40+ by owner), not frozen, whose height is 1 or more ... |
| `script_op_459650_34` | `script_op_part_list_sort` | function | game/game_38B320 | bigname14 | sorts g_part_list (u16 parts, card = part / 5, count D_004934D6) with sort_alloc/sort_add/sort_run/sort_read_u16 by ... |
| `script_op_459650_33` | `script_op_shop_card_list_sort` | function | game/game_38B320 | bigname14 | gamefree14's reading: sorts the g_shop_card_list items by side op[0]'s sort mode into D_004933B0 (sort_read_u8); the ... |
| `func_00351EA0` | `script_op_element_choice_list_rows` | function | game/game_34A070 | bigname14 | draws four rows of g_shop_card_list for ids from 0x11C (glyph (id - 0x11C) % 56 + 0x10) with the bit-1 mark ... |
| `func_00353BD0` | `script_op_selected_choice_element` | function | game/game_353BD0 | bigname14 | writes the cursor entry's g_shop_card_list id - 0x11C, the element script_op_element_choice_apply would set |
| `func_00337180` | `entry_tint_init` | function | game/game_32E630 | bigname14 | only caller entry_apply_tint, once while entry 0x110 is unset: builds the light set 0x10C, sets light 0 (the node whose ... |
| `script_op_4157B0_21` | `script_op_battle_cards_from_items` | function | game/game_2D2310 | bigname14 | clears side g_battle_player's 16 g_battle_state.cards, sets the first to card 0x115 and adds one present card (id ... |
| `func_0033A450` | `entry_chain_set_rgb` | function | game/game_337FF0 | bigname14 | entry_chain_set_color's body for three channels: scales the colour by the entry's 0x106-0x108 into track bytes ... |
| `func_0035EA20` | `board_set_rgb` | function | game/game_35A5E0 | bigname14 | calls entry_chain_set_rgb on the board's stage entry and every entry it made, as board_set_color does with ... |
| `script_op_415540_28` | `script_op_board_set_rgb` | function | game/game_2CB350 | bigname14 | board_set_rgb(g_board, {op[0], op[1], op[2], 0x80}, op[3..4], op[5..6]); pos += 7 |
| `script_op_415300_39` | `script_op_camera_shake` | function | game/game_2BFB00 | bigname14 | sets g_camera shakeFrom/shakeTo (0x190/0x19C, s16 hundredths per axis of op[0] bits 0-2) and shakeTimer 0x1A8 ... |
| `func_00395040` | `battle_strength_share` | function | game/game_38C400 | bigname14 | returns side 0 score * 100 / (score 0 + score 1), a score being the members' HP scaled by the leader's HP ratio plus ... |
| `D_004877E0` | `g_cd_read_retry_delay` | data | data_46E620 | cdraft26 | file_loads_update: set to 60 when sceCdRead fails or the finished read reports an error, counted down one a frame ... |
| `D_004877E8` | `g_cd_read_result` | data | data_46E620 | cdraft26 | file_loads_update: 0 after sceCdRead starts the read, -1 when it fails; state 2 polls sceCdSync only when it is >= 0 |
| `func_002DBD90` | `board_cell_nearest_free` | function | game/game_2D9980 | bigname15 | marks bit 0 of the cells under the 32 present board actors; when the given cell is marked, replaces it with the nearest ... |
| `script_op_4174A0_8` | `script_op_stage_entry_menu` | function | game/game_378090 | bigname15 | pad menu over the five entries cursor + stage * 5 - 5 of the stage page, skipping an entry whose flag is clear (0x341 + ... |
| `script_op_4243C0_74` | `script_op_move_stage_id_along_line` | function | game/game_3AC190 | bigname15 | moves the entries of id special_id_get(op[0..1]) op[2]/op[3] of the way from g_current_actor cell edge to the far edge ... |
| `func_002FD830` | `snd_load_queue_update` | function | game/game_2FC0B0 | bigname15 | steps the first used g_snd.loads slot (snd_load_queue_add) every third frame: state 1 sends a chunk of at most 0x10000 ... |
| `script_op_415F10_13` | `script_op_edit_tile_side_bonus` | function | game/game_2E7D50 | bigname15 | debug editor: steps tile vars.unk14E (pad 0x800/0x400, mod 64) and the column (0x20/0x80), changes ... |
| `script_op_415F10_14` | `script_op_edit_tile_side_value` | function | game/game_2E7D50 | bigname15 | debug editor: changes g_tile_side_value[board_cell_tile_at(board marker cell)][column] by one within 0..100 (pad ... |
| `func_00328AE0` | `board_marker_move_to_actor` | function | game/game_3239B0 | bigname15 | cell_snap of g_board_actors[id] (selectedActor when not 0xFFFF); when that cell differs from the marker's, stores cell ... |
| `script_op_416240_2` | `script_op_side_list_input` | function | game/game_2F9AF0 | bigname15 | per-frame pad step of side record op[0]'s list: the d-pad moves the cursor through one of the three ... |
| `script_op_424660_25` | `script_op_actor_cell_rule_apply` | function | game/game_3B1960 | bigname15 | turns the selected actor into its actor_cell_rule_result card at level 1 (actor_set_card, bonuses, full HP, effects ... |
| `script_op_424660_32` | `script_op_group_combo_apply` | function | game/game_3B1960 | bigname15 | the current actor becomes the found group's card D_005051A8 at level 1, the card records of all the group's members are ... |
| `func_00349300` | `battle_screen_actor_effect_text` | function | game/game_341B00 | bigname15 | battle screen op 23: box widths from msg_line_width of the current actor's (0xFE) monster name (message group 2 at ... |
| `vfunc148__12igMemoryPoolFPCc` | `printStatistics__12igMemoryPoolFPCc` | function | alchemy/alchemy_1169E0 | avname11 | igMemoryPool 0x148: prints the pool's statistics (the "%s:" title line when title is non-empty, then total allocation ... |
| `vfunc148__17igAliasMemoryPoolFPCc` | `printStatistics__17igAliasMemoryPoolFPCc` | function | alchemy/alchemy_1169E0 | avname11 | override of vfunc148__12igMemoryPoolFPCc (same slot, see its row) |
| `vfunc148__17igArenaMemoryPoolFPCc` | `printStatistics__17igArenaMemoryPoolFPCc` | function | alchemy/alchemy_1169E0 | avname11 | override of vfunc148__12igMemoryPoolFPCc (same slot, see its row) |
| `vfunc148__18igMallocMemoryPoolFPCc` | `printStatistics__18igMallocMemoryPoolFPCc` | function | alchemy/alchemy_1169E0 | avname11 | override of vfunc148__12igMemoryPoolFPCc (same slot, see its row) |
| `vfunc80__12igMemoryPoolFb` | `setAutoLock__12igMemoryPoolFb` | function | alchemy/alchemy_1169E0 | avname11 | igMemoryPool 0x80: turns the allocation lock on (a new igSemaphore in _allocationLock) or off; igArenaMemoryPool sets ... |
| `vfunc80__17igAliasMemoryPoolFb` | `setAutoLock__17igAliasMemoryPoolFb` | function | alchemy/alchemy_1169E0 | avname11 | override of vfunc80__12igMemoryPoolFb (same slot, see its row) |
| `vfunc80__17igArenaMemoryPoolFb` | `setAutoLock__17igArenaMemoryPoolFb` | function | alchemy/alchemy_1169E0 | avname11 | override of vfunc80__12igMemoryPoolFb (same slot, see its row) |
| `vfunc80__18igMallocMemoryPoolFb` | `setAutoLock__18igMallocMemoryPoolFb` | function | alchemy/alchemy_1169E0 | avname11 | override of vfunc80__12igMemoryPoolFb (same slot, see its row) |
| `vfunc54__11igPsx2MediaFv` | `allocHandle__11igPsx2MediaFv` | function | alchemy/alchemy_1169E0 | avname11 | igMedia 0x54: takes a file handle index off the handle pool's free list (grown by 4 when empty) under the lock ... |
| `vfunc58__11igPsx2MediaFi` | `freeHandle__11igPsx2MediaFi` | function | alchemy/alchemy_1169E0 | avname11 | igMedia 0x58: puts a file handle index back on the free list under the lock; igMediaFile::open after a failed open and ... |
| `vfunc5C__11igPsx2MediaFiRC11igStringRefi` | `open__11igPsx2MediaFiRC11igStringRefi` | function | alchemy/alchemy_1169E0 | avname11 | igMedia 0x5C: opens the file name with mode on handle index (igPsx2Media sends the device path to the IOP file server ... |
| `vfunc60__11igPsx2MediaFPv` | `close__11igPsx2MediaFPv` | function | alchemy/alchemy_1169E0 | avname11 | igMedia 0x60: closes a file handle (igPsx2Media RPC command 3); igMediaFile::close calls it before 0x58 freeHandle |
| `vfunc64__11igPsx2MediaFPvPCvi` | `write__11igPsx2MediaFPvPCvi` | function | alchemy/alchemy_1169E0 | avname11 | igMedia 0x64: writes size bytes from buffer to a file handle and returns the count (igPsx2Media stages unaligned ... |
| `vfunc68__11igPsx2MediaFPvPvi` | `read__11igPsx2MediaFPvPvi` | function | alchemy/alchemy_1169E0 | avname11 | igMedia 0x68: reads size bytes from a file handle into buffer and waits for them, returning the count ... |
| `vfunc6C__11igPsx2MediaFPvPviPvi` | `readAsync__11igPsx2MediaFPvPviPvi` | function | alchemy/alchemy_1169E0 | avname11 | igMedia 0x6C: starts a read of size bytes from a file handle without waiting, calling callback with data when it ... |
| `vfunc70__11igPsx2MediaFPvii` | `seek__11igPsx2MediaFPvii` | function | alchemy/alchemy_1169E0 | avname11 | igMedia 0x70: seeks a file handle by offset from whence (0 set, 1 current, 2 end), 0 or -1; igMediaFile::open, read ... |
| `vfunc74__11igPsx2MediaFPv` | `tell__11igPsx2MediaFPv` | function | alchemy/alchemy_1169E0 | avname11 | igMedia 0x74: a file handle's position (a seek by 0 from the current place); igMediaFile::open reads the size with it ... |
| `vfunc25C__19igPsx2VisualContextFi` | `setBlendSrcMode__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname11 | igVisualContext 0x25C: stores the blend source factor in the binary's reflected field _blendSrcMode[0] and updates the ... |
| `vfunc260__19igPsx2VisualContextFv` | `getBlendSrcMode__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | avname11 | igVisualContext 0x260: returns _blendSrcMode[0] as an IG_GFX_BLENDING_FUNCTION; igBlendFunctionAttr::readFromContext ... |
| `vfunc264__19igPsx2VisualContextFi` | `setBlendDestMode__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname11 | igVisualContext 0x264: stores the blend destination factor in the binary's reflected field _blendDestMode[0] and ... |
| `vfunc268__19igPsx2VisualContextFv` | `getBlendDestMode__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | avname11 | igVisualContext 0x268: returns _blendDestMode[0] as an IG_GFX_BLENDING_FUNCTION; igBlendFunctionAttr::readFromContext ... |
| `vfunc26C__19igPsx2VisualContextFii` | `setBlendFunction__19igPsx2VisualContextFii` | function | alchemy/alchemy_1911B0 | avname11 | igVisualContext 0x26C: stores both blend factors (_blendSrcMode[0] = src, _blendDestMode[0] = dest) and updates the GS ... |
| `vfunc54__19igPsx2ThreadManagerFv` | `getCurrentThread__19igPsx2ThreadManagerFv` | function | alchemy/alchemy_1169E0 | avname11 | igThreadManager 0x54: the calling thread's igThread (igPsx2ThreadManager finds it in _threadList by GetThreadId); the ... |
| `vfunc58__15igThreadManagerFP8igThread` | `addThread__15igThreadManagerFP8igThread` | function | alchemy/alchemy_1169E0 | avname11 | igThreadManager 0x58: appends thread to _threadList with a counted reference, under _sema (igPsx2ThreadManager at ... |
| `vfunc58__19igPsx2ThreadManagerFP8igThread` | `addThread__19igPsx2ThreadManagerFP8igThread` | function | alchemy/alchemy_1169E0 | avname11 | override of vfunc58__15igThreadManagerFP8igThread (same slot, see its row) |
| `vfunc5C__15igThreadManagerFP8igThread` | `removeThread__15igThreadManagerFP8igThread` | function | alchemy/alchemy_1169E0 | avname11 | igThreadManager 0x5C: removes thread from _threadList when it is there, under _sema (igPsx2ThreadManager at raised ... |
| `vfunc5C__19igPsx2ThreadManagerFP8igThread` | `removeThread__19igPsx2ThreadManagerFP8igThread` | function | alchemy/alchemy_1169E0 | avname11 | override of vfunc5C__15igThreadManagerFP8igThread (same slot, see its row) |
| `vfunc68__7igImageFUs` | `setPx__7igImageFUs` | function | alchemy/alchemy_1911B0 | avname11 | igImage 0x68: the whole body stores x in the reflected field _px, the width (namefill2 accessor style; the parameter is ... |
| `vfunc6C__7igImageFUs` | `setPy__7igImageFUs` | function | alchemy/alchemy_1911B0 | avname11 | igImage 0x6C: the whole body stores y in the reflected field _py, the height (namefill2 accessor style) |
| `vfunc84__7igImageFUs` | `setPz__7igImageFUs` | function | alchemy/alchemy_1911B0 | avname11 | igImage 0x84: the whole body stores z in the reflected field _pz, the depth (namefill2 accessor style) |
| `vfunc84__7igGroupFiP6igNode` | `insertChild__7igGroupFiP6igNode` | function | alchemy/alchemy_1DDC30 | avname11 | igGroup 0x84: inserts child into _childList at index after child->addParent(this) accepts the group, then merges the ... |
| `vfunc54__12igIndexArrayFUiUi22IG_GFX_INDEX_DATA_SIZEP15igVisualContext` | `configure__12igIndexArrayFUiUi22IG_GFX_INDEX_DATA_SIZEP15igVisualContext` | function | alchemy/alchemy_1911B0 | avname11 | igIndexArray 0x54: sets _numIndices, _dataSize and _usageFlags and allocates the index data from _memPool once ... |
| `vfunc58__12igIndexArrayFUiUi22IG_GFX_INDEX_DATA_SIZEP15igVisualContext` | `reconfigure__12igIndexArrayFUiUi22IG_GFX_INDEX_DATA_SIZEP15igVisualContext` | function | alchemy/alchemy_1911B0 | avname11 | igIndexArray 0x58: drops the index data, configures again through 0x54 with its arguments and copies the shared indices ... |
| `vfunc54__17igPrimLengthArrayFUiUii` | `configure__17igPrimLengthArrayFUiUii` | function | alchemy/alchemy_1911B0 | avname11 | igPrimLengthArray 0x54: sets _dataSize and _numStrips and sizes _lengthData to 4 bytes a strip (freed for 0), returning ... |
| `script_op_4243C0_77` | `script_op_card_effect_buff_regs` | function | game/game_3AC190 | bigname16 | registers 0-2 = 0x83, 0x11/0x12, 0 by actor 0xFE's effect: for type 7 (the timed effect script_op_card_effect_result ... |
| `func_0037C660` | `battle_items_any_within_value_limit` | function | game/game_378090 | bigname16 | 1 when an item slot holds a card whose value (actor 0x158) is within the battle's value limit (players[].unk0C, or the ... |
| `BattlePlayer.unk0C` | `valueLimit` | field | - | bigname16 | script_op_item_list_toggle refuses a card when the selected cards' summed actor 0x158 values (battle_side_items_value) ... |
| `BattlePlayer.unk0E` | `cardLimit` | field | - | bigname16 | script_op_item_list_toggle selects a card only while fewer than it are selected and jumps when the count reaches it ... |
| `func_00347920` | `battle_screen_put_actor_effect_text` | function | game/game_341B00 | bigname16 | writes the text ids (record index, halfword 0x0C) and numbers of actor rec's card effect into the packet like ... |
| `func_003347A0` | `node_tree_prepare_shaders_blends` | function | game/game_32E630 | bigname16 | walks the scene graph (igGroup children, an igActor's skinned graph): igSimpleShader setUseRenderPackage(true), and ... |
| `func_00337A60` | `node_tree_find_unlit_sets` | function | game/game_32E630 | bigname16 | walks the graph (igGroup children) appending each igAttrSet holding an igLightingStateAttr with _enabled clear to the ... |
| `func_003360C0` | `entry_add_billboard_scales` | function | game/game_32E630 | bigname16 | gives each igBillboard under the node an igTransform child named "billscale" (an existing one, or a new one that takes ... |
| `func_0033A190` | `entry_chain_set_alpha` | function | game/game_337FF0 | bigname16 | the alpha twin of entry_chain_set_color: alpha scaled by entry byte 0x109 / 128 into track byte 0x43, at once or ... |
| `func_003270B0` | `board_cursor_mark_actor` | function | game/game_3239B0 | bigname16 | while the cursor entry is placed (g_board_marker.flags 1), finds the live actor on g_board_marker.cell: sets flags 2 ... |
| `func_00316A20` | `vtx_write_textured_points_2d` | function | game/game_312140 | bigname16 | vtx_write_points_2d with texture coordinates: locks components 3 (uv pairs), 0 (x/y at depth z) and 2 (colours packed ... |
| `func_00377E30` | `actor_play_clip_object` | function | game/game_373860 | bigname16 | makes clip_object(actor 0x108[slot], index) reference 0 of the actor's stage entry (actor_set_ref) and sets up its ... |
| `func_00378090` | `actor_play_next_clip_object` | function | game/game_378090 | bigname16 | per actor frame (actors_update): when the clip slot and index at actor 0x124 differ from the pair playing at 0x11C and ... |
| `func_00362940` | `board_move_path_steep_ends` | function | game/game_35A5E0 | bigname16 | follows the actor's marked move path (cell bytes 0x06/0x08, g_range_patterns[actor 0x152]) back from (x, z), at most 8 ... |
| `func_00303F90` | `snd_positional_pan` | function | game/game_300F70 | bigname16 | returns 0-127 (64 the middle) from the dot product of the listener facing and the normalised flat direction, the side ... |
| `vfunc68__6igFileFPviPFii_ii` | `readAsync__6igFileFPviPFii_ii` | function | alchemy/alchemy_1169E0 | avname12 | igFile 0x68: reads count bytes and hands the result to a completion callback with its argument; igMediaFile's override ... |
| `vfunc68__11igMediaFileFPviPFii_ii` | `readAsync__11igMediaFileFPviPFii_ii` | function | alchemy/alchemy_1169E0 | avname12 | override of vfunc68__6igFileFPviPFii_ii (same slot, see its row) |
| `vfunc74__7igImageFv` | `allocImage__7igImageFv` | function | alchemy/alchemy_1911B0 | avname12 | igImage 0x74: frees the local pixels, completes the description (func_001A19B0) and takes _imageSize bytes at 128 from ... |
| `vfunc7C__7igImageFPCc` | `load__7igImageFPCc` | function | alchemy/alchemy_1911B0 | avname12 | igImage 0x7C: drops the pixels and channel bits, sets the name, reads through 0x94 and completes the format and ... |
| `vfunc7C__14igFileImagePngFPCc` | `load__14igFileImagePngFPCc` | function | alchemy/alchemy_1911B0 | avname12 | override of vfunc7C__7igImageFPCc (same slot, see its row) |
| `vfunc94__7igImageFPCc` | `loadFile__7igImageFPCc` | function | alchemy/alchemy_1911B0 | avname12 | igImage 0x94: the format reader 0x7C load runs on the named file (false in igImage); igPsx2Image picks the TGA loader ... |
| `vfunc94__11igPsx2ImageFPCc` | `loadFile__11igPsx2ImageFPCc` | function | alchemy/alchemy_1911B0 | avname12 | override of vfunc94__7igImageFPCc (same slot, see its row) |
| `vfunc214__19igPsx2VisualContextFiii` | `setTextureWrap__19igPsx2VisualContextFiii` | function | alchemy/alchemy_1911B0 | avname12 | igVisualContext 0x214: sets texture entry words 0x0C/0x10, which func_001C3C50 compares with ... |
| `vfunc218__19igPsx2VisualContextFiPiPi` | `getTextureWrap__19igPsx2VisualContextFiPiPi` | function | alchemy/alchemy_1911B0 | avname12 | igVisualContext 0x218: returns texture entry words 0x0C/0x10, the wrap pair set by 0x214 setTextureWrap |
| `vfunc21C__19igPsx2VisualContextFii` | `setTextureMinFilter__19igPsx2VisualContextFii` | function | alchemy/alchemy_1911B0 | avname12 | igVisualContext 0x21C: sets texture entry word 0x04, which func_001C3C50 packs as the low half of _currentTextureFilter ... |
| `vfunc220__19igPsx2VisualContextFi` | `getTextureMinFilter__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname12 | igVisualContext 0x220: returns texture entry word 0x04, set by 0x21C setTextureMinFilter |
| `vfunc224__19igPsx2VisualContextFii` | `setTextureMagFilter__19igPsx2VisualContextFii` | function | alchemy/alchemy_1911B0 | avname12 | igVisualContext 0x224: sets texture entry word 0x08, which func_001C3C50 packs as the high half of ... |
| `vfunc228__19igPsx2VisualContextFi` | `getTextureMagFilter__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname12 | igVisualContext 0x228: returns texture entry word 0x08, set by 0x224 setTextureMagFilter |
| `vfunc7C__17igGeometryAttr1_5FPC11igMatrix44f` | `applyMatrix__17igGeometryAttr1_5FPC11igMatrix44f` | function | alchemy/alchemy_1027D0 | avname12 | igGeometryAttr 0x7C: igGeometry::applyMatrix (igNode 0x64, ruling avname1) passes its matrix to each geometry attr's ... |
| `vfunc70__17igTransformSourceFPC11igMatrix44f` | `applyMatrix__17igTransformSourceFPC11igMatrix44f` | function | alchemy/alchemy_1DDC30 | avname12 | igTransformSource 0x70: igTransform::applyMatrix (igNode 0x64, ruling avname1) hands its matrix to the driving ... |
| `vfunc70__19igTransformSequenceFPC11igMatrix44f` | `applyMatrix__19igTransformSequenceFPC11igMatrix44f` | function | alchemy/alchemy_1DDC30 | avname12 | override of vfunc70__17igTransformSourceFPC11igMatrix44f (same slot, see its row) |
| `vfunc78__17igGeometryAttr1_5FPUiiiP15igVisualContext` | `configureVertexArray__17igGeometryAttr1_5FPUiiiP15igVisualContext` | function | alchemy/alchemy_1027D0 | avname12 | igGeometryAttr 0x78: igGeometryAttr1_5 creates _vertexArray from the attr's pool when it has none and returns ... |
| `vfunc68__17igCommonTraversalFP15igVisualContext` | `setVisualContext__17igCommonTraversalFP15igVisualContext` | function | alchemy/alchemy_1DDC30 | avname12 | igCommonTraversal 0x68: stores the context in the reflected _vc, then builds the default and capability managers for it ... |
| `vfunc6C__17igCommonTraversalFP8igSorter` | `setSorter__17igCommonTraversalFP8igSorter` | function | alchemy/alchemy_1DDC30 | avname12 | igCommonTraversal 0x6C: the whole body stores the argument in the reflected field _sorter (igObjectRefMetaField) ... |
| `vfunc54__8igSorterFP18igAttrStackManager` | `createOutput__8igSorterFP18igAttrStackManager` | function | alchemy/alchemy_1DDC30 | avname12 | igSorter 0x54: returns _dlist at once when the reflected _outputCreated is set, else sets it and builds _dlist from the ... |
| `UnkCellXZ` | `ActorClip` | type | - | typename11 | REASONED a clip slot and an index in it, the pair actor_play_clip_object takes and keeps at actor 0x11C |
| `UnkTransformView` | `igTransform` | type | - | typename11 | RTTI the view's matrix at 0x20 and source at 0x68 are igTransform's _m and _transformInput; the unit tests ... |
| `UnkSourceView` | `igTransformSource` | type | - | typename11 | RTTI igTransform::_transformInput is an igRef<igTransformSource>; slot 0x54 is getMatrix, 0xFC ... |
| `UnkObjList` | `igActor` | type | - | typename11 | RTTI slots 0x54/0x58 are igNode's getParentCount/getParent (stage_start_clip_list detaches it from each parent), and ... |
| `script_op_459650_32` | `script_op_side_actor_list_sort` | function | game/game_38B320 | bigname17 | CALLS; sort_alloc/sort_add/sort_run/sort_read_u8 over the turn side's 16 placed actors (flags bit 0) keyed by ... |
| `script_op_4157B0_43` | `script_op_select_unplaced_card` | function | game/game_2D9980 | bigname17 | REASONED; takes the turn side's first card slot with g_battle_state.cards[i] present (flags bit 0) and its actor not on ... |
| `func_00357D80` | `script_op_ai_tuning_text` | function | game/game_353BD0 | bigname17 | REASONED; writes registers 0-4 (0x48FDB4-C4: script_op_ai_tuning_menu's actor and the four scores ... |
| `func_00337F00` | `entry_find_unlit_sets` | function | game/game_32E630 | bigname17 | CALLS; node_tree_find_unlit_sets under the object in ref with the entry's flags into a new igNodeList ... |
| `func_00338610` | `entry_set_flags` | function | game/game_337FF0 | bigname17 | REASONED; flags (StageEntry 0xF0) \|= mask & 0x7FFF0000 when on > 0, &= ~mask \| 0x8000FFFF when on 0, unchanged when ... |
| `func_00338EA0` | `entry_show` | function | game/game_337FF0 | bigname17 | REASONED; sets the six part bits at 0xFE to 0x3F (shown) or 0 (hidden, after actor_request_cancel when any was set) for ... |
| `func_0033C4A0` | `image2d_bank_init` | function | game/game_337FF0 | bigname17 | CALLS; image2d_bank_create's constructor of the Image2DBank singleton: base (func_0033FF40), __construct_array of the ... |
| `func_00339770` | `entry_chain_set_own_color` | function | game/game_337FF0 | bigname17 | REASONED; stores color[0..3] in the entry's bytes 0x106-0x109 (the scale entry_chain_set_color and entry_chain_set_rgb ... |
| `script_op_4155F0_15` | `script_op_actor_set_own_color` | function | game/game_2CF6A0 | bigname17 | CALLS; func_00339770 (entry_chain_set_own_color) with op[1..4] on the stage entry of each live actor op[0] names (0xFF ... |
| `script_op_424320_19` | `script_op_lowest_actor_add_exp` | function | game/game_39B9F0 | bigname17 | CALLS; after 60 frames of the step counter, actor_add_exp(actor, 100) on the live non-leader actor with the lowest info ... |
| `script_op_4160F0_0` | `script_op_attack_song_start` | function | game/game_2F5850 | bigname17 | CALLS; snd_queue_command kind 0x02/0x03 (song start, 0x03 with the 0x0400003F volume command) unless ... |
| `script_op_416070_13` | `script_op_voice_cancel` | function | game/game_2F5850 | bigname17 | CALLS; snd_voice_is_playing/snd_voice_stop after turning the queued voice commands (kind 0x0C, script_op_voice_play) ... |
| `func_003C6A80` | `ai_hit_area_cell_score` | function | game/game_3BC880 | bigname17 | REASONED; returns a value for cell (x, z) of the 6 x 6 hit area from g_hit_grid and the walking actor's elements, -1 ... |
| `func_003066B0` | `battle_obj_apply_position` | function | game/game_300F70 | bigname17 | CALLS; xform_move_x_to/xform_move_y_to on the BattleObj transforms 0x78 and 0x40 from its halfwords 0xB0/0xB2, the 0x40 ... |
| `func_002AA9C0` | `pads_store_stick` | function | game/game_2A7270 | bigname17 | REASONED; the stick callback app_init stores: writes the stick floats as 0-255 bytes (dead zone unless Pads flags bit ... |
| `script_op_415470_22` | `script_op_entry_effect` | function | game/game_2C3500 | bigname17 | CALLS; effect_list_remove_id/effect_list_set_entry/effect_list_show/effect_list_set_value by op[0] on each stage slot ... |
| `func_00366B80` | `board_flagged_cells_show` | function | game/game_3654B0 | bigname17 | CALLS; scene_attrset_remove_node on the kind 9 references 0x58 and attackRangeHighlight, then (unless -1) ... |
| `func_00366D30` | `board_border_show` | function | game/game_3654B0 | bigname17 | CALLS; replaces the kind 10 scene reference 0x5C with board_make_border's (scene_attrset_remove_node ... |
| `func_00366E50` | `board_border_hide` | function | game/game_3654B0 | bigname17 | CALLS; scene_attrset_remove_node on the kind 10 reference 0x5C that board_border_show adds, then clears it |
| `script_op_415300_44` | `script_op_camera_set_near_far` | function | game/game_2BFB00 | bigname17 | CALLS; camera_node_set_far (op[2] set) or camera_node_set_near on g_camera with the s16 op[0..1] / 10 |
| `script_op_4153F0_6` | `script_op_camera_move_offset` | function | game/game_2BFB00 | bigname17 | CALLS; camera_node_move_offset(g_camera, two s16 op[0..3], time op[4..5], mode op[6..7]) and nothing else |
| `script_op_416100_10` | `script_op_obj_set_flags` | function | game/game_2F8650 | bigname17 | CALLS; battle_obj_set_flags on object op[0] with op[1..2] << 16 and the signed op[3], then func_003066B0 ... |
| `script_op_416240_1` | `script_op_side_set_color` | function | game/game_2F9AF0 | bigname17 | CALLS; battle_side_set_color(op[0], op[1..2], op[3..4], colour op[5..8]) and nothing else; named like its table's ... |
| `script_op_424610_1` | `script_op_hit_area_add` | function | game/game_3AC190 | bigname17 | CALLS; hit_area_list_add(g_hit_areas, ten operands) and nothing else; named like its table's script_op_hit_area_* ... |
| `script_op_459650_20` | `script_op_jump_if_selected_owner` | function | game/game_38B320 | bigname17 | REASONED; jumps by op[1..2] when op[0] equals the owner of the selected actor's card (info owner), else steps over ... |
| `func_002B74C0` | `objlist_set` | function | game/game_2B2C00 | bigname17 | REASONED; its body is igObjectList::setObject(index, object) out of line (count the new object, release the old); the ... |
| `script_op_415540_8` | `script_op_board_slots_set_flags` | function | game/game_2CB350 | bigname17 | CALLS; func_00338610 (entry_set_flags) with mask op[3..6] and on op[2] on the stage entries of board slots ... |
| `script_op_416100_5` | `script_op_obj_fade_to` | function | game/game_2F8650 | bigname17 | CALLS; battle_obj_fade_to on object op[0] with op[1] and the 16-bit op[2..3], op[4..5] and nothing else |
| `func_0036E010` | `camera_state_follow_saved_marker` | function | game/game_36DCC0 | bigname17 | REASONED; camera states 23/24 ease the target towards D_004FE9C0 as camera_state_follow_marker does towards ... |
| `func_00358010` | `script_op_song_list_text` | function | game/game_353BD0 | bigname17 | CALLS; script_op_song_select_menu calls it on every cursor move and both read the 3-byte song entries of message group ... |
| `script_op_416070_31` | `script_op_song_restart` | function | game/game_2F5850 | bigname17 | REASONED; the body of script_op_song_start (same operands, heard flag, kind 0x00-0x03 starts and volume) without its ... |
| `script_op_459710_1` | `script_op_list_sort_key_cycle` | function | game/game_38B320 | bigname17 | REASONED; steps D_004934ED (the sort key script_op_side_actor_list_sort and script_op_list_sort_key_step use) up or ... |
| `D_004933B0` | `g_menu_list` | data | data_46E620 | typename12 | REASONED; the MenuList (shop.h) the card, actor and shop list opcodes fill and sort (script_op_card_list_sort ... |
| `vfunc1C0__19igPsx2VisualContextFPv` | `setSceneAmbient__19igPsx2VisualContextFPv` | function | alchemy/alchemy_1911B0 | avname13 | STR:"lightmodel.sceneambient"; igVisualContext 0x1C0 stores the colour in the current material word 0x50 and in the PS2 ... |
| `vfunc1C4__19igPsx2VisualContextFR7igVec4f` | `getSceneAmbient__19igPsx2VisualContextFR7igVec4f` | function | alchemy/alchemy_1911B0 | avname13 | REASONED; igVisualContext 0x1C4 copies material word 0x50 back out, the value 0x1C0 setSceneAmbient stores |
| `vfunc70__17igCommonTraversalFv` | `createOutput__17igCommonTraversalFv` | function | alchemy/alchemy_1DDC30 | avname13 | CALLS; igCommonTraversal 0x70 returns _sorter->createOutput(_attrStack), igSorter 0x54 with the traversal own attribute ... |
| `vfunc54__16igNamedPoolTableFi` | `getPool__16igNamedPoolTableFi` | function | alchemy/alchemy_1169E0 | avname13 | REASONED; igNamedPoolTable 0x54 returns record index pool (making it through 0xC4 when the record is on demand), NULL ... |
| `vfunc58__16igNamedPoolTableFPCc` | `getPool__16igNamedPoolTableFPCc` | function | alchemy/alchemy_1169E0 | avname13 | REASONED; igNamedPoolTable 0x58 returns the pool of the record with that name, made through 0xC4 on demand like 0x54 ... |
| `vfunc5C__16igNamedPoolTableFiP12igMemoryPool` | `setPool__16igNamedPoolTableFiP12igMemoryPool` | function | alchemy/alchemy_1169E0 | avname13 | REASONED; igNamedPoolTable 0x5C stores a pool (counted) in record index, dropping the old one through 0xC8; the setter ... |
| `vfunc60__16igNamedPoolTableFi` | `getPoolName__16igNamedPoolTableFi` | function | alchemy/alchemy_1169E0 | avname13 | REASONED; igNamedPoolTable 0x60 returns record index name; overload of 0x64 by pool |
| `vfunc64__16igNamedPoolTableFP12igMemoryPool` | `getPoolName__16igNamedPoolTableFP12igMemoryPool` | function | alchemy/alchemy_1169E0 | avname13 | REASONED; igNamedPoolTable 0x64 returns the name of the record holding a pool; overload of 0x60 by index |
| `vfunc68__16igNamedPoolTableFiPCc` | `setPoolName__16igNamedPoolTableFiPCc` | function | alchemy/alchemy_1169E0 | avname13 | REASONED; igNamedPoolTable 0x68 copies a name into record index and its pool info; the setter of 0x60 |
| `vfunc6C__16igNamedPoolTableFPCc` | `getPoolIndex__16igNamedPoolTableFPCc` | function | alchemy/alchemy_1169E0 | avname13 | REASONED; igNamedPoolTable 0x6C returns the index of the record with that name or -1; overload of 0x74 by pool |
| `vfunc74__16igNamedPoolTableFP12igMemoryPool` | `getPoolIndex__16igNamedPoolTableFP12igMemoryPool` | function | alchemy/alchemy_1169E0 | avname13 | REASONED; igNamedPoolTable 0x74 returns the index of the record holding a pool or -1; overload of 0x6C by name |
| `vfuncC4__16igNamedPoolTableFii` | `createPool__16igNamedPoolTableFii` | function | alchemy/alchemy_1169E0 | avname13 | REASONED; igNamedPoolTable 0xC4 makes record index pool from its igMemoryPoolInfo (arena type and memory source) ... |
| `vfuncC8__16igNamedPoolTableFi` | `releasePool__16igNamedPoolTableFi` | function | alchemy/alchemy_1169E0 | avname13 | REASONED; igNamedPoolTable 0xC8 takes record index pool out of the table and releases it, shutting it down and freeing ... |
| `vfunc2F4__19igPsx2VisualContextFv` | `createRenderList__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | avname13 | META; igVisualContext 0x2F4 returns a new handle from the display list table (negative on failure); func_00112170 ... |
| `vfunc2F8__19igPsx2VisualContextFi` | `deleteRenderList__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname13 | META; igVisualContext 0x2F8 frees render list handle and returns the handle to the free list ... |
| `vfunc2FC__19igPsx2VisualContextFi` | `beginRenderList__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname13 | CALLS; igVisualContext 0x2FC starts recording into render list handle (sets _currentDListHandle); func_00112170 calls ... |
| `vfunc300__19igPsx2VisualContextFv` | `endRenderList__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | avname13 | CALLS; igVisualContext 0x300 ends the recording (clears _currentDListHandle) and returns true when it recorded without ... |
| `vfunc304__19igPsx2VisualContextFi` | `drawRenderList__19igPsx2VisualContextFi` | function | alchemy/alchemy_1911B0 | avname13 | CALLS; igVisualContext 0x304 sends the packets of render list handle; igGeometrySetAttr draws its _renderListHandle ... |
| `vfunc408__15igVisualContextFP14igVertexArray2i` | `setVertexArray2__15igVisualContextFP14igVertexArray2i` | function | alchemy/alchemy_1911B0 | avname13 | META; igVisualContext 0x408 stores an igVertexArray2 in the reflected _vertexArray2 array at index (the base also hands ... |
| `vfunc408__19igPsx2VisualContextFP14igVertexArray2i` | `setVertexArray2__19igPsx2VisualContextFP14igVertexArray2i` | function | alchemy/alchemy_1911B0 | avname13 | override of vfunc408__15igVisualContextFP14igVertexArray2i (same slot, see its row) |
| `vfunc40C__15igVisualContextFi` | `getVertexArray2__15igVisualContextFi` | function | alchemy/alchemy_1911B0 | avname13 | META; igVisualContext 0x40C returns _vertexArray2[index], the getter of 0x408 |
| `vfunc74__17igCommonTraversalFv` | `reset__17igCommonTraversalFv` | function | alchemy/alchemy_1DDC30 | avname13 | REASONED; igCommonTraversal 0x74 readies the traversal for a new pass: opens the sorter output, resets the attribute ... |
| `vfunc74__18igCompileTraversalFv` | `reset__18igCompileTraversalFv` | function | alchemy/alchemy_1DDC30 | avname13 | override of vfunc74__17igCommonTraversalFv (same slot, see its row) |
| `vfunc74__20igFrustCullTraversalFv` | `reset__20igFrustCullTraversalFv` | function | alchemy/alchemy_1DDC30 | avname13 | override of vfunc74__17igCommonTraversalFv (same slot, see its row) |
| `vfunc54__18igAttrStackManagerFv` | `reset__18igAttrStackManagerFv` | function | alchemy/alchemy_1DDC30 | avname13 | REASONED; igAttrStackManager 0x54 empties every attribute stack, the incremental and root update lists and the light ... |
| `vfunc58__8igSorterFv` | `reset__8igSorterFv` | function | alchemy/alchemy_1DDC30 | avname13 | REASONED; igSorter 0x58 readies the sorter for a new frame: closes the compound package, empties the package and ... |
| `vfunc198__17igArenaMemoryPoolFv` | `getArenaStart__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname13 | REASONED; igArenaMemoryPool 0x198 returns the first address of the arena memory: the raw block, else the lowest address ... |
| `vfunc19C__17igArenaMemoryPoolFv` | `getArenaEnd__17igArenaMemoryPoolFv` | function | alchemy/alchemy_1169E0 | avname13 | REASONED; igArenaMemoryPool 0x19C returns the address past the arena memory: the raw block plus _size, else the highest ... |
| `script_op_416070_5` | `script_op_sound_play_if_loaded` | function | game/game_2F5850 | bigname18 | CALLS; snd_sound_play (plain channel) or snd_channel_play_scaled (bit 15, streamed) at volume op[3], only when one of ... |
| `script_op_416070_26` | `script_op_voice_song_select` | function | game/game_2F5850 | bigname18 | CALLS; queues kind 0x18, entry 0x18 of g_snd_cmd_handlers being snd_cmd_select_voice_set, with op[0] & 0x7F, then kind ... |
| `script_op_416070_27` | `script_op_song_volume_ramp_kind` | function | game/game_2F5850 | bigname18 | CALLS; queues kind 0x12 (snd_cmd_driver_song_ramp) for op[3] 0, else 0x16 (snd_cmd_voice_song_ramp), with the length ... |
| `func_003174C0` | `node_visit_tree_exact_children` | function | game/game_312140 | bigname18 | REASONED; calls visit on the group's direct children whose getMeta (vtable 0x50) equals meta, then node_visit_tree ... |
| `script_op_4410D0_8` | `script_op_actor_mark_acted` | function | game/game_2DF9B0 | bigname18 | CALLS; actor_set_acted(actor, 1) on the current (or 0xFE selected) actor, then actor_dim_if_cannot_act on the side's ... |
| `script_op_415750_15` | `script_op_actor_move_pad_choice` | function | game/game_2D2310 | bigname18 | REASONED; on the buttons just pressed (D_00486652) branches by script_jump_switch while g_board_marker.selectedActor is ... |
| `func_00371100` | `anim2d_inst_set_sort_key` | function | game/game_36EB00 | bigname18 | CALLS; stores the value in the key of the instance's g_layer2d unit (kind 0) or image2d entry (kind 1) ... |
| `func_003711D0` | `anim2d_inst_set_color_parent` | function | game/game_36EB00 | bigname18 | REASONED; writes the value into ColorChannel.parent of the four channels of the instance's g_layer2d unit or image2d ... |
| `script_op_4158D8_1` | `script_op_actor_fade_diffuse` | function | game/game_2D9980 | bigname18 | CALLS; actor_fade_diffuse twice on actor op[0]'s entry (op[1..4] at once, op[5..8] over op[9..10]), as ... |
| `script_op_416070_7` | `script_op_sound_stop_all` | function | game/game_2F5850 | bigname18 | CALLS; snd_sound_stop_all and snd_channel_stop_all and nothing else |
| `script_op_416070_12` | `script_op_voice_wait` | function | game/game_2F5850 | bigname18 | CALLS; returns 0x80 while g_snd_queue_count is not 0 or snd_voice_is_playing, else 1 |
| `script_op_416070_14` | `script_op_sound_queue_delay` | function | game/game_2F5850 | bigname18 | CALLS; queues kind 0x0F with op[0..1]; entry 0x0F of g_snd_cmd_handlers is snd_cmd_wait, which counts that value down ... |
| `script_op_416070_15` | `script_op_sound_queue_wait` | function | game/game_2F5850 | bigname18 | REASONED; returns 0x80 while g_snd_queue_count is not 0, else 1 |
| `script_op_416070_16` | `script_op_sound_queue_ramp_wait` | function | game/game_2F5850 | bigname18 | CALLS; queues kind 0x07 alone; entry 7 of g_snd_cmd_handlers is snd_cmd_wait_ramp, which holds the queue while the ... |
| `script_op_416070_19` | `script_op_sound_emitter_add` | function | game/game_2F5850 | bigname18 | CALLS; snd_emitter_add with the operand sound, bank, position and ranges, nothing else |
| `script_op_416070_20` | `script_op_sound_emitter_remove` | function | game/game_2F5850 | bigname18 | CALLS; snd_emitter_remove with the operand sound and bank, nothing else |
| `script_op_416070_23` | `script_op_driver_song_status_wait` | function | game/game_2F5850 | bigname18 | REASONED; returns 0x80 until g_snd_driver_song_status equals one of the 0xFF-terminated operand bytes, then steps over ... |
| `script_op_416070_24` | `script_op_voice_song_status_wait` | function | game/game_2F5850 | bigname18 | REASONED; script_op_driver_song_status_wait's twin on g_snd_voice_song->status |
| `script_op_416070_25` | `script_op_channel_free` | function | game/game_2F5850 | bigname18 | CALLS; snd_channel_stop(channel's id, 0xFFFF: at once) then snd_channel_free on channel op[0] & 0x7F; returns 0x81 |
| `func_00333900` | `clip_set_content_take_pumps` | function | game/game_32E630 | bigname18 | CALLS; datapump_info_move_tree into the info the clip's reference array owns (when given a source info), then ... |
| `func_002AD910` | `refarray_get_owner` | function | game/game_2AB7A0 | bigname18 | REASONED; returns array->owner as an igRef copy and nothing else |
| `script_op_459650_15` | `script_op_jump_if_leader_masked` | function | game/game_38B320 | bigname18 | REASONED; jumps when g_actor_selection.current is 0 with mask bit 0 or 16 with mask bit 16 of g_actor_set (actors 0 and ... |
| `script_op_459650_16` | `script_op_actors_mask_sides` | function | game/game_38B320 | bigname18 | CALLS; actor_mask_sides(&g_actor_set, op[0], 1) and nothing else |
| `script_op_459650_17` | `script_op_actors_unmask_sides` | function | game/game_38B320 | bigname18 | CALLS; actor_mask_sides(&g_actor_set.mask, op[0], 0) and nothing else |
| `script_op_459650_18` | `script_op_actors_mask_cell_id` | function | game/game_38B320 | bigname18 | REASONED; sets mask bit i for each actor in use whose board cell (position / 10) has the id op[0..1] |
| `script_op_459650_19` | `script_op_actors_mask_unblocked_cell` | function | game/game_38B320 | bigname18 | REASONED; sets mask bit i for each actor in use whose board cell (position / 10) has bits.blocked clear |
| `func_002E1800` | `script_op_nop_4410D0_46` | function | game/game_2DF9B0 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 46 of jtbl_004410D0 ... |
| `script_op_459650_21` | `script_op_nop_459650_21` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 21 of jtbl_00459650 ... |
| `script_op_459650_22` | `script_op_nop_459650_22` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 22 of jtbl_00459650 ... |
| `script_op_459650_23` | `script_op_nop_459650_23` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 23 of jtbl_00459650 ... |
| `script_op_459650_24` | `script_op_nop_459650_24` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 24 of jtbl_00459650 ... |
| `script_op_459650_25` | `script_op_nop_459650_25` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 25 of jtbl_00459650 ... |
| `script_op_459650_26` | `script_op_nop_459650_26` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 26 of jtbl_00459650 ... |
| `script_op_459650_27` | `script_op_nop_459650_27` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 27 of jtbl_00459650 ... |
| `script_op_459650_28` | `script_op_nop_459650_28` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 28 of jtbl_00459650 ... |
| `script_op_459650_29` | `script_op_nop_459650_29` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 29 of jtbl_00459650 ... |
| `script_op_459650_30` | `script_op_nop_459650_30` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 30 of jtbl_00459650 ... |
| `script_op_459650_31` | `script_op_nop_459650_31` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 31 of jtbl_00459650 ... |
| `script_op_459650_35` | `script_op_nop_459650_35` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 35 of jtbl_00459650 ... |
| `script_op_459650_36` | `script_op_nop_459650_36` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 36 of jtbl_00459650 ... |
| `script_op_459650_37` | `script_op_nop_459650_37` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 37 of jtbl_00459650 ... |
| `script_op_459650_38` | `script_op_nop_459650_38` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 38 of jtbl_00459650 ... |
| `script_op_459650_39` | `script_op_nop_459650_39` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 39 of jtbl_00459650 ... |
| `script_op_459650_40` | `script_op_nop_459650_40` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 40 of jtbl_00459650 ... |
| `script_op_459650_41` | `script_op_nop_459650_41` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 41 of jtbl_00459650 ... |
| `script_op_459650_42` | `script_op_nop_459650_42` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 42 of jtbl_00459650 ... |
| `script_op_459650_43` | `script_op_nop_459650_43` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 43 of jtbl_00459650 ... |
| `script_op_459650_44` | `script_op_nop_459650_44` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 44 of jtbl_00459650 ... |
| `script_op_459650_45` | `script_op_nop_459650_45` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 45 of jtbl_00459650 ... |
| `script_op_459650_46` | `script_op_nop_459650_46` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 46 of jtbl_00459650 ... |
| `script_op_459650_47` | `script_op_nop_459650_47` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 47 of jtbl_00459650 ... |
| `script_op_459710_0` | `script_op_nop_459710_0` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 0 of jtbl_00459710, called ... |
| `script_op_459710_10` | `script_op_nop_459710_10` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 10 of jtbl_00459710 ... |
| `script_op_459710_11` | `script_op_nop_459710_11` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 11 of jtbl_00459710 ... |
| `script_op_459710_12` | `script_op_nop_459710_12` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 12 of jtbl_00459710 ... |
| `script_op_459710_13` | `script_op_nop_459710_13` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 13 of jtbl_00459710 ... |
| `script_op_459710_14` | `script_op_nop_459710_14` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 14 of jtbl_00459710 ... |
| `script_op_459710_15` | `script_op_nop_459710_15` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 15 of jtbl_00459710 ... |
| `script_op_459710_16` | `script_op_nop_459710_16` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 16 of jtbl_00459710 ... |
| `script_op_459710_17` | `script_op_nop_459710_17` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 17 of jtbl_00459710 ... |
| `script_op_459710_18` | `script_op_nop_459710_18` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 18 of jtbl_00459710 ... |
| `script_op_459710_19` | `script_op_nop_459710_19` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 19 of jtbl_00459710 ... |
| `script_op_459710_2` | `script_op_nop_459710_2` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 2 of jtbl_00459710, called ... |
| `script_op_459710_20` | `script_op_nop_459710_20` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 20 of jtbl_00459710 ... |
| `script_op_459710_21` | `script_op_nop_459710_21` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 21 of jtbl_00459710 ... |
| `script_op_459710_22` | `script_op_nop_459710_22` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 22 of jtbl_00459710 ... |
| `script_op_459710_23` | `script_op_nop_459710_23` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 23 of jtbl_00459710 ... |
| `script_op_459710_24` | `script_op_nop_459710_24` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 24 of jtbl_00459710 ... |
| `script_op_459710_25` | `script_op_nop_459710_25` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 25 of jtbl_00459710 ... |
| `script_op_459710_26` | `script_op_nop_459710_26` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 26 of jtbl_00459710 ... |
| `script_op_459710_27` | `script_op_nop_459710_27` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 27 of jtbl_00459710 ... |
| `script_op_459710_28` | `script_op_nop_459710_28` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 28 of jtbl_00459710 ... |
| `script_op_459710_29` | `script_op_nop_459710_29` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 29 of jtbl_00459710 ... |
| `script_op_459710_3` | `script_op_nop_459710_3` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 3 of jtbl_00459710, called ... |
| `script_op_459710_4` | `script_op_nop_459710_4` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 4 of jtbl_00459710, called ... |
| `script_op_459710_5` | `script_op_nop_459710_5` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 5 of jtbl_00459710, called ... |
| `script_op_459710_6` | `script_op_nop_459710_6` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 6 of jtbl_00459710, called ... |
| `script_op_459710_7` | `script_op_nop_459710_7` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 7 of jtbl_00459710, called ... |
| `script_op_459710_8` | `script_op_nop_459710_8` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 8 of jtbl_00459710, called ... |
| `script_op_459710_9` | `script_op_nop_459710_9` | function | game/game_38B320 | bigname18 | REASONED; whole body (asm) returns 1, g_script_pos untouched (skips no operand bytes); entry 9 of jtbl_00459710, called ... |
| `script_op_424660_13` | `script_op_select_actor_to_level_up` | function | game/game_3B1960 | bigname18 | REASONED; selects the first live actor of the turn side with info exp >= 100, the amount script_op_exp_level_up turns ... |
| `script_op_4410D0_86` | `script_op_jump_if_move_pattern` | function | game/game_2E1850 | bigname18 | REASONED; jumps by op[0..1] when g_board_actors[current].movePattern equals op[2], else skips 3 bytes |
| `script_op_424610_2` | `script_op_hit_area_actor_load_store` | function | game/game_3AC190 | bigname18 | CALLS; hit_area_load_actor (op[0] set) or hit_area_store_actor (clear) on the current hit area of g_hit_areas, nothing ... |
| `script_op_424610_5` | `script_op_hit_area_assign` | function | game/game_3AC190 | bigname18 | CALLS; hit_area_list_assign(g_hit_areas, op[0], op[1], script at op + 2 + op[2..5]) and nothing else |
| `func_002B4C10` | `camera_node_set_border_color` | function | game/game_2B2C00 | bigname18 | REASONED; anim_value_start on CamNode.borderColor (type 2, four bytes), the colour camera_node_draw_border uses; the ... |
| `func_002B4C20` | `camera_node_set_border_width` | function | game/game_2B2C00 | bigname18 | REASONED; anim_value_start on CamNode.borderWidth (type 5), the distance camera_node_draw_border moves each edge out |
| `script_op_4153F0_5` | `script_op_camera_set_border` | function | game/game_2BFB00 | bigname18 | CALLS; camera_node_set_border_color(g_camera, op[0..2] with alpha 0xFF, 0, 0) and ... |
| `script_op_4162D0_16` | `script_op_screen_sprite_toggle` | function | game/game_2FC0B0 | bigname18 | CALLS; func_002AA630(g_scene, 0x280, 0x1C0, 0) makes sprite slot 0 (0x185DC) at 640 x 448, the whole screen, when op[0] ... |
| `script_op_4162D0_17` | `script_op_screen_sprite_fade_alpha` | function | game/game_2FC0B0 | bigname18 | CALLS; sprite_animate_corner_color on the four corners of g_scene 0x185DC with their own RGB and alpha op[0] |
| `script_op_4162D0_19` | `script_op_screen_sprite_scale` | function | game/game_2FC0B0 | bigname18 | CALLS; xform_scale_to on g_scene 0x185DC with x and y op[0..3] / 256 |
| `script_op_4162D0_20` | `script_op_screen_sprite_turn` | function | game/game_2FC0B0 | bigname18 | CALLS; xform_turn_to_angles on g_scene 0x185DC with z op[0..1] / 1000 |
| `func_002AA630` | `scene_sprite_create` | function | game/game_2A7270 | bigname18 | CALLS; deletes slot which (0x185DC or 0x185E0) with func_002AA750, then operator_new, sprite_init and ... |
| `func_002AA750` | `scene_sprite_delete` | function | game/game_2A7270 | bigname18 | CALLS; sprite_delete(sprite, 1) on slot which (0x185DC or 0x185E0) and clears it |
| `script_op_4162D0_22` | `script_op_effect_remove` | function | game/game_2FC0B0 | bigname18 | CALLS; effect_list_remove_slot(g_effect_list, (s8)op[0]) and nothing else (a negative slot removes every effect) |
| `script_op_4162D0_23` | `script_op_screen_light_grey_toggle` | function | game/game_2FC0B0 | bigname18 | REASONED; op[0] set: light_set_color(0, grey 0x40 alpha 0xFF), light_set_list(0, 0x30), light_set_rect(0, 0..640 x ... |
| `UnkWorldPos` | `Vec4` | type | - | typename13 | REASONED; a 16-byte four-float class of the game's own, with out-of-line default and copy constructors (0x2D7820 ... |
| `UnkVertexFormat` | `VertexFormat` | type | - | typename13 | CALLS; the vertex format word igGeometryAttr::configureVertexArray takes as `unsigned int *` ... |
| `vfunc70__16igNamedPoolTableFPCc` | `getHandleIndex__16igNamedPoolTableFPCc` | function | alchemy/alchemy_1169E0 | avname14 | META; igNamedPoolTable 0x70 returns the record index for a handle name (igMemoryPoolInfo._handleName, which slot 0x84 ... |
| `vfuncF8__16igNamedPoolTableFPCcP12igMemoryPool` | `printPoolStatistics__16igNamedPoolTableFPCcP12igMemoryPool` | function | alchemy/alchemy_1169E0 | avname14 | STR:"Pool statistics"; igNamedPoolTable 0xF8 prints the records holding one pool under a title defaulting to that ... |
| `vfuncFC__16igNamedPoolTableFPCc` | `printStatistics__16igNamedPoolTableFPCc` | function | alchemy/alchemy_1169E0 | avname14 | STR:"Memory pool statistics:\n"; igNamedPoolTable 0xFC prints that title (its default), then printPoolStatistics once ... |
| `vfunc54__20igAttrDefaultManagerFP12igMetaObjecti` | `getDefaultAttr__20igAttrDefaultManagerFP12igMetaObjecti` | function | alchemy/alchemy_1027D0 | avname14 | REASONED; igAttrDefaultManager 0x54 makes the default attribute of a class and unit through createDefaultAttr and ... |
| `vfunc58__27igGenericAttrDefaultManagerFP12igMetaObjecti` | `createDefaultAttr__27igGenericAttrDefaultManagerFP12igMetaObjecti` | function | alchemy/alchemy_1027D0 | avname14 | REASONED; igAttrDefaultManager 0x58 (pure) returns a new attribute of the class: igGenericAttrDefaultManager a plain ... |
| `vfunc58__33igVisualContextAttrDefaultManagerFP12igMetaObjecti` | `createDefaultAttr__33igVisualContextAttrDefaultManagerFP12igMetaObjecti` | function | alchemy/alchemy_1027D0 | avname14 | override of vfunc58__27igGenericAttrDefaultManagerFP12igMetaObjecti (same slot, see its row) |
| `vfunc60__14igEventTrackerFP13igEventRecordi` | `addEventRecord__14igEventTrackerFP13igEventRecordi` | function | alchemy/alchemy_1169E0 | avname14 | META; igEventTracker 0x60 encodes an igEventRecord into _eventRecords when its event, marker and notification types ... |
| `vfunc64__14igEventTrackerFiP13igEventRecord` | `getEventRecord__14igEventTrackerFiP13igEventRecord` | function | alchemy/alchemy_1169E0 | avname14 | META; igEventTracker 0x64 decodes the igEventRecord at an offset in _eventRecords, the reverse of addEventRecord; slots ... |
| `vfuncA8__14igEventTrackerFPCc` | `writeFile__14igEventTrackerFPCc` | function | alchemy/alchemy_1169E0 | avname14 | META; igEventTracker 0xA8 writes the tracker to an IGB file of the given name (the core _eventTrackerFileName and ... |
| `vfunc58__17igCallStackTracerFii` | `getCallStack__17igCallStackTracerFii` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igCallStackTracer 0x58 returns the tracer list as a zero-terminated list of return addresses, the form ... |
| `vfunc58__21igPsx2CallStackTracerFii` | `getCallStack__21igPsx2CallStackTracerFii` | function | alchemy/alchemy_1169E0 | avname14 | override of vfunc58__17igCallStackTracerFii (same slot, see its row) |
| `vfunc64__17igCallStackTracerFUiPciPiPciPi` | `findSymbol__17igCallStackTracerFUiPciPiPciPi` | function | alchemy/alchemy_1169E0 | avname14 | CALLS; igCallStackTracer 0x64 looks a code address up through the core symbol table findSymbol and returns the symbol ... |
| `vfunc5C__17igTransformSourceFP13igQuaternionfl` | `getRotation__17igTransformSourceFP13igQuaternionfl` | function | alchemy/alchemy_1DDC30 | avname14 | REASONED; igTransformSource 0x5C gives the rotation quaternion at a time (taken out of getMatrix) ... |
| `vfunc5C__22igTransformSequence1_5FP13igQuaternionfl` | `getRotation__22igTransformSequence1_5FP13igQuaternionfl` | function | alchemy/alchemy_1DDC30 | avname14 | override of vfunc5C__17igTransformSourceFP13igQuaternionfl (same slot, see its row) |
| `vfunc64__17igTransformSourceFP13igQuaternionfP7igVec3fl` | `getRotationAndTranslation__17igTransformSourceFP13igQuaternionfP7igVec3fl` | function | alchemy/alchemy_1DDC30 | avname14 | REASONED; igTransformSource 0x64 gives the rotation quaternion and the translation at a time (taken apart from ... |
| `vfunc64__22igTransformSequence1_5FP13igQuaternionfP7igVec3fl` | `getRotationAndTranslation__22igTransformSequence1_5FP13igQuaternionfP7igVec3fl` | function | alchemy/alchemy_1DDC30 | avname14 | override of vfunc64__17igTransformSourceFP13igQuaternionfP7igVec3fl (same slot, see its row) |
| `vfunc54__11igTraversalFP6igNode` | `beginApply__11igTraversalFP6igNode` | function | alchemy/alchemy_1DDC30 | avname14 | CALLS; igTraversal::apply runs slot 0x54 on the node before the walk (func_0022EA60); the base body is empty ... |
| `vfunc54__17igCommonTraversalFP6igNode` | `beginApply__17igCommonTraversalFP6igNode` | function | alchemy/alchemy_1DDC30 | avname14 | override of vfunc54__11igTraversalFP6igNode (same slot, see its row) |
| `vfunc54__18igCompileTraversalFP6igNode` | `beginApply__18igCompileTraversalFP6igNode` | function | alchemy/alchemy_1DDC30 | avname14 | override of vfunc54__11igTraversalFP6igNode (same slot, see its row) |
| `vfunc54__20igIntersectTraversalFP6igNode` | `beginApply__20igIntersectTraversalFP6igNode` | function | alchemy/alchemy_1DDC30 | avname14 | override of vfunc54__11igTraversalFP6igNode (same slot, see its row) |
| `vfunc58__11igTraversalFP6igNode` | `endApply__11igTraversalFP6igNode` | function | alchemy/alchemy_1DDC30 | avname14 | CALLS; igTraversal::apply runs slot 0x58 on the node after the walk; the base body is empty, igCommonTraversal pops ... |
| `vfunc58__17igCommonTraversalFP6igNode` | `endApply__17igCommonTraversalFP6igNode` | function | alchemy/alchemy_1DDC30 | avname14 | override of vfunc58__11igTraversalFP6igNode (same slot, see its row) |
| `vfunc58__18igCompileTraversalFP6igNode` | `endApply__18igCompileTraversalFP6igNode` | function | alchemy/alchemy_1DDC30 | avname14 | override of vfunc58__11igTraversalFP6igNode (same slot, see its row) |
| `vfunc58__20igFrustCullTraversalFP6igNode` | `endApply__20igFrustCullTraversalFP6igNode` | function | alchemy/alchemy_1DDC30 | avname14 | override of vfunc58__11igTraversalFP6igNode (same slot, see its row) |
| `vfunc58__20igIntersectTraversalFP6igNode` | `endApply__20igIntersectTraversalFP6igNode` | function | alchemy/alchemy_1DDC30 | avname14 | override of vfunc58__11igTraversalFP6igNode (same slot, see its row) |
| `vfunc64__9igContextFP16igDriverDatabase` | `fillDriverDatabase__9igContextFP16igDriverDatabase` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igContext 0x64 adds the context own properties to an igDriverDatabase: empty in igContext ... |
| `vfunc64__19igPsx2VisualContextFP16igDriverDatabase` | `fillDriverDatabase__19igPsx2VisualContextFP16igDriverDatabase` | function | alchemy/alchemy_1911B0 | avname14 | override of vfunc64__9igContextFP16igDriverDatabase (same slot, see its row) |
| `vfunc5C__23igMemoryPoolContextInfoFP10igRegistryPCc` | `readFromRegistry__23igMemoryPoolContextInfoFP10igRegistryPCc` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igMemoryPoolContextInfo 0x5C reads the info from the registry section of that name (the default section for ... |
| `vfunc60__23igMemoryPoolContextInfoFP10igRegistryi` | `readFromRegistry__23igMemoryPoolContextInfoFP10igRegistryi` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igMemoryPoolContextInfo 0x60 reads each pool info named in a registry section given by index; the index form ... |
| `vfunc64__23igMemoryPoolContextInfoFv` | `print__23igMemoryPoolContextInfoFv` | function | alchemy/alchemy_1169E0 | avname14 | STR:"igMemoryPoolContextInfo: %s\n"; igMemoryPoolContextInfo 0x64 prints that line with its name, then each pool info |
| `vfunc5C__16igMemoryPoolInfoFP10igRegistryPCc` | `readFromRegistry__16igMemoryPoolInfoFP10igRegistryPCc` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igMemoryPoolInfo 0x5C reads the pool info from the registry section of that name (with none, the section the ... |
| `vfunc60__16igMemoryPoolInfoFP10igRegistryi` | `readFromRegistry__16igMemoryPoolInfoFP10igRegistryi` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igMemoryPoolInfo 0x60 reads the info fields (_name, _handleName, _size and the rest) from a registry section ... |
| `vfunc64__16igMemoryPoolInfoFv` | `print__16igMemoryPoolInfoFv` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igMemoryPoolInfo 0x64 prints the info, one line per field (name, handle name, aliased-to, size, max size ... |
| `vfunc78__12igPsx2ThreadFv` | `isRunning__12igPsx2ThreadFv` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igThread 0x78 is true while the kernel thread exists and is not dormant (igPsx2Thread: ReferThreadStatus ... |
| `vfunc7C__8igThreadFPv` | `setFunction__8igThreadFPv` | function | alchemy/alchemy_1027D0 | avname14 | META; igThread 0x7C stores _function unless the thread is running (getFunction at 0x80 reads it) |
| `vfunc84__8igThreadFPv` | `setArg__8igThreadFPv` | function | alchemy/alchemy_1027D0 | avname14 | META; igThread 0x84 stores _arg unless the thread is running (getArg at 0x88 reads it) |
| `vfunc8C__8igThreadFPvUi` | `setStack__8igThreadFPvUi` | function | alchemy/alchemy_1169E0 | avname14 | META; igThread 0x8C sets a caller-owned _stack (16-byte aligned) and _stackSize with _userStack set, unless the thread ... |
| `vfunc94__8igThreadFUi` | `setStackSize__8igThreadFUi` | function | alchemy/alchemy_1169E0 | avname14 | META; igThread 0x94 stores _stackSize and allocates a stack of that size, unless the thread is running (getStackSize at ... |
| `vfunc5C__15igPsx2SemaphoreFv` | `isCreated__15igPsx2SemaphoreFv` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igSemaphore 0x5C is true once create (0x54) has made the kernel semaphore and destroy (0x58) has not dropped ... |
| `vfunc54__15igStandardQueueFv` | `create__15igStandardQueueFv` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igQueue 0x54 makes the queue storage (igStandardQueue: the ring buffer of _capacity item pointers), as ... |
| `vfunc58__15igStandardQueueFv` | `destroy__15igStandardQueueFv` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igQueue 0x58 frees the storage create made (igStandardQueue: frees _data and clears it) |
| `vfunc5C__15igStandardQueueFv` | `isCreated__15igStandardQueueFv` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igQueue 0x5C is true while the storage exists (igStandardQueue: _data != 0), as igSemaphore isCreated |
| `vfunc60__15igStandardQueueFPvb` | `insert__15igStandardQueueFPvb` | function | alchemy/alchemy_1169E0 | avname14 | META; igQueue 0x60 puts an item at _insertElement under _insertLock and signals _queueSema, waiting or growing when full |
| `vfunc64__15igStandardQueueFPPvb` | `remove__15igStandardQueueFPPvb` | function | alchemy/alchemy_1169E0 | avname14 | META; igQueue 0x64 takes the item at _removeElement under _removeLock after waiting on (or polling) _queueSema |
| `vfunc68__15igStandardQueueFv` | `getCount__15igStandardQueueFv` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igQueue 0x68 returns the number of items queued (igStandardQueue: _queueSema count), as igSemaphore getCount |
| `vfunc6C__15igStandardQueueFv` | `isFull__15igStandardQueueFv` | function | alchemy/alchemy_1169E0 | avname14 | REASONED; igQueue 0x6C is true when the queued count reaches _capacity; insert grows the buffer or waits while it holds |
| `vfunc17C__19igPsx2VisualContextFf` | `setMaterialShininess__19igPsx2VisualContextFf` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x17C sets the current material's shininess; igMaterialAttr::readFromContext reads 0x1A0 into ... |
| `vfunc180__19igPsx2VisualContextFv` | `getMaterialShininess__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x180 returns the current material's shininess; igMaterialAttr::readFromContext reads 0x1A0 into ... |
| `vfunc18C__19igPsx2VisualContextFRC7igVec4f` | `setMaterialDiffuse__19igPsx2VisualContextFRC7igVec4f` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x18C sets the current material's diffuse colour; igMaterialAttr::readFromContext reads 0x1A0 ... |
| `vfunc190__19igPsx2VisualContextFR7igVec4f` | `getMaterialDiffuse__19igPsx2VisualContextFR7igVec4f` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x190 copies out the current material's diffuse colour; igMaterialAttr::readFromContext reads ... |
| `vfunc194__19igPsx2VisualContextFRC7igVec4f` | `setMaterialEmission__19igPsx2VisualContextFRC7igVec4f` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x194 sets the current material's emission colour; igMaterialAttr::readFromContext reads 0x1A0 ... |
| `vfunc198__19igPsx2VisualContextFR7igVec4f` | `getMaterialEmission__19igPsx2VisualContextFR7igVec4f` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x198 copies out the current material's emission colour; igMaterialAttr::readFromContext reads ... |
| `vfunc19C__19igPsx2VisualContextFRC7igVec4f` | `setMaterialAmbient__19igPsx2VisualContextFRC7igVec4f` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x19C sets the current material's ambient colour; igMaterialAttr::readFromContext reads 0x1A0 ... |
| `vfunc1A0__19igPsx2VisualContextFR7igVec4f` | `getMaterialAmbient__19igPsx2VisualContextFR7igVec4f` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x1A0 copies out the current material's ambient colour; igMaterialAttr::readFromContext reads ... |
| `vfunc1A4__19igPsx2VisualContextFRC7igVec4f` | `setMaterialSpecular__19igPsx2VisualContextFRC7igVec4f` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x1A4 sets the current material's specular colour (and its specular-on bit when not black) ... |
| `vfunc1A8__19igPsx2VisualContextFR7igVec4f` | `getMaterialSpecular__19igPsx2VisualContextFR7igVec4f` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x1A8 copies out the current material's specular colour; igMaterialAttr::readFromContext reads ... |
| `vfunc1B4__19igPsx2VisualContextFRC7igVec4fRC7igVec4fRC7igVec4fRC7igVec4ff` | `setMaterial__19igPsx2VisualContextFRC7igVec4fRC7igVec4fRC7igVec4fRC7igVec4ff` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x1B4 sets the whole current material from igMaterialAttr::apply's _ambient, _diffuse, _specular ... |
| `vfunc184__19igPsx2VisualContextFUi` | `setMaterialMode__19igPsx2VisualContextFUi` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x184 takes igMaterialModeAttr::_mode (an IG_GFX_MATERIAL_COMPONENT) in that attribute's apply |
| `vfunc188__19igPsx2VisualContextFv` | `getMaterialMode__19igPsx2VisualContextFv` | function | alchemy/alchemy_1911B0 | avname14 | META; igVisualContext 0x188 returns the IG_GFX_MATERIAL_COMPONENT that igMaterialModeAttr::readFromContext stores back ... |
| `script_op_416070_3` | `script_op_song_pause_stop` | function | game/game_2F5850 | bigname19 | REASONED; op[0] 0 queues sound command 0x05000002 (pause toggle) unless the loaded song's status is 0x84 (paused), then ... |
| `script_op_416070_11` | `script_op_voice_play_skippable` | function | game/game_2F5850 | bigname19 | REASONED; script_op_voice_play's body (queues voice op[0..1] as kind 0x0C when g_settings bit 1 is set, waits for a ... |
| `func_002FF8B0` | `snd_buffer_alloc_reset` | function | game/game_2FC0B0 | bigname19 | REASONED; snd_buffer_alloc's body (SifAllocIopHeap(0x50000) into g_snd_buffer when none) plus clearing D_0049D6A8's two ... |
| `func_002FF910` | `snd_buffer_free_reset` | function | game/game_2FC0B0 | bigname19 | REASONED; snd_buffer_free's body (frees g_snd_buffer when set) plus clearing D_0049D6A8's two voice floats |
| `script_op_416070_8` | `script_op_snd_buffer_alloc_reset` | function | game/game_2F5850 | bigname19 | CALLS; its whole body is snd_buffer_alloc_reset (func_002FF8B0), returning 0x81 |
| `script_op_416070_9` | `script_op_snd_buffer_free_reset` | function | game/game_2F5850 | bigname19 | CALLS; its whole body is snd_buffer_free_reset (func_002FF910), returning 0x81 |
| `BattleItem.unk0_14` | `outOfUse` | field | - | bigname19 | REASONED; set, the item is out of use: script_op_item_list_toggle will not select it, script_op_battle_item_status ... |
| `script_op_4157B0_30` | `script_op_player_read_leader` | function | game/game_2D9980 | bigname19 | REASONED; registers 0-2 = 1, 0x400 + 8 * the turn player's unk13 + op[1], the side: the (group, id, owner) triple ... |
| `script_op_4157B0_33` | `script_op_actor_read_card_group` | function | game/game_2D9980 | bigname19 | REASONED; registers 0-2 = op[0], an id for actor op[1]'s card in that group (card id, or 0x120/0x180-based ids for ... |
| `script_op_4157B0_49` | `script_op_actor_restore_read_card` | function | game/game_2D9980 | bigname19 | REASONED; calls actor_set_card with the slot's battle card again and fills registers 0-3 = 1, the variant id ... |
| `func_002A9CD0` | `attr_set_cull_to_display_list` | function | game/game_2A7270 | bigname19 | REASONED; game_draw_frame passes the scene's attrSets[i] and its cull traversal attrs[i] (sets 0-9, then 10, each by ... |
| `func_002A8B30` | `view_input_update` | function | game/game_2A7270 | bigname19 | REASONED; works only on g_view_input: its cursor's trackball rotation (trackball_update) becomes the matrix at 0x0C ... |
| `func_00340630` | `destruct__21ssExBlendFunctionAttrFv` | function | game/game_33D360 | bigname19 | CXX; slot 0x2C (destruct) of __vt__21ssExBlendFunctionAttr (ssExBlendFunctionAttr.h vtable list); passes on to ... |
| `func_00340690` | `resetFields__21ssExBlendFunctionAttrFb` | function | game/game_33D360 | bigname19 | CXX; slot 0x30 (resetFields) of __vt__21ssExBlendFunctionAttr; passes on to igObject::resetFields |
| `func_00340680` | `getMeta__21ssExBlendFunctionAttrFv` | function | game/game_33D360 | bigname19 | CXX; slot 0x50 (getMeta) of __vt__21ssExBlendFunctionAttr; returns _Meta__21ssExBlendFunctionAttr |
| `func_00340760` | `apply__21ssExBlendFunctionAttrFP15igVisualContext` | function | game/game_33D360 | bigname19 | CXX; slot 0x58 (igAttr::apply) of __vt__21ssExBlendFunctionAttr; sets the blend function on the context, through the ... |
| `func_003406A0` | `readFromContext__21ssExBlendFunctionAttrFP15igVisualContext` | function | game/game_33D360 | bigname19 | CXX; slot 0x60 (igAttr::readFromContext) of __vt__21ssExBlendFunctionAttr; reads the context's blend source and ... |
| `func_00340C10` | `getMeta__19ssBlendFunctionAttrFv` | function | game/game_33D360 | bigname19 | CXX; slot 0x50 (getMeta) of __vt__19ssBlendFunctionAttr; returns _Meta__19ssBlendFunctionAttr |
| `func_00340A10` | `apply__19ssBlendFunctionAttrFP15igVisualContext` | function | game/game_33D360 | bigname19 | CXX; slot 0x58 (igAttr::apply) of __vt__19ssBlendFunctionAttr; as ssExBlendFunctionAttr's, with the alpha from the ... |
| `func_00340950` | `readFromContext__19ssBlendFunctionAttrFP15igVisualContext` | function | game/game_33D360 | bigname19 | CXX; slot 0x60 (igAttr::readFromContext) of __vt__19ssBlendFunctionAttr; reads the context's blend modes and resets ... |
| `script_op_424660_20` | `script_op_actor_card_mark` | function | game/game_3B1960 | bigname19 | REASONED; sets the card-record bit 4 (flag4) of actor op[0] and its info bit 4, and for a first-side actor (unless flag ... |
| `script_op_424660_35` | `script_op_actor_card_mark_first_side` | function | game/game_3B1960 | bigname19 | REASONED; script_op_424660_20's body for actors below 16 only, the item bit only when flag number 0x445 is 0 |
| `script_op_424660_19` | `script_op_card_marks_clear_all` | function | game/game_3B1960 | bigname19 | REASONED; clears flag4 in the first 16 card records (0x19E, stride 10) and bit 14 in all 50 item records, without ... |
| `func_002AA4B0` | `scene_draw_light_pass` | function | game/game_2A7270 | bigname19 | REASONED; when light is -1 or its bit of lightMask is set: scene_apply_frame_state, scene_load_matrices ... |
| `func_003D5830` | `__dt__11igSceneInfoFv` | function | game/game_3D4F40 | bigname19 | CXX; stores __vt__11igSceneInfo, releases the references at 0x3C, 0x1C, 0x18 and 0x14, then the igInfo and ... |
| `func_003575E0` | `limits_menu_row_value_limit` | function | game/game_353BD0 | bigname19 | REASONED; row 0 of a four-row number menu (shop_put_cursor 0, shop_put_arrows 0): writes players[0].valueLimit in three ... |
| `func_00357730` | `limits_menu_row_points_bound` | function | game/game_353BD0 | bigname19 | REASONED; row 1 of the same menu (shop_put_cursor 1, shop_put_arrows 1): players[0].pointsBound in three digits, 100 to ... |
| `func_00357840` | `limits_menu_row_card_limit` | function | game/game_353BD0 | bigname19 | REASONED; row 2 of the same menu (shop_put_cursor 2, shop_put_arrows 2): players[0].cardLimit in three digits, up to ... |
| `script_op_415E00_1` | `script_op_vibrate_start_wait` | function | game/game_2DF9B0 | bigname19 | REASONED; script_op_vibrate_start's pad_vibrate call with the time also loaded into the script wait timer (timer2) and ... |
| `func_00343AF0` | `script_op_player0_name_box` | function | game/game_341B00 | bigname19 | REASONED; battle-screen op next to script_op_player0_name: while vars.side is 0 a box as wide as player 0's name ... |
| `script_op_416040_10` | `script_op_thread_end_same_owner` | function | game/game_2F5850 | bigname19 | REASONED; when script_thread_find_same(op[0]) finds no thread with thread op[0]'s start, ends (script_thread_end) the ... |
| `func_00338600` | `entry_apply_colors` | function | game/game_337FF0 | bigname19 | CALLS; its whole body is track_apply_colors(entry->track), as entry_apply_tint wraps track_apply_tint |
| `func_002ADD50` | `stage_entries_apply_tint` | function | game/game_2AB7A0 | bigname19 | CALLS; entry_apply_tint on each of the stage's 256 entries that is shown (flag 2), not flagged 0x10000000 and has a ... |
| `func_002ADDE0` | `stage_entries_apply_colors` | function | game/game_2AB7A0 | bigname19 | CALLS; entry_apply_colors (func_00338600) on each of the stage's 256 entries that scene_is_built accepts, not flagged ... |
| `func_002ADE70` | `stage_entries_request_anim` | function | game/game_2AB7A0 | bigname19 | CALLS; actor_request_anim(entry, arg1) on each of the stage's 256 entries that scene_is_built accepts and that has a ... |
| `D_00509844` | `g_ai_weight_none` | data | data_46E620 | cdraft34 | REASONED; percentage (100 after script_op_ai_reset, 0-200 in script_op_ai_tuning_menu) that script_op_ai_pick_actor ... |
| `D_00509846` | `g_ai_weight_attack` | data | data_46E620 | cdraft34 | REASONED; as g_ai_weight_none for the attack pair (decision 0x1000) |
| `D_00509848` | `g_ai_weight_walk` | data | data_46E620 | cdraft34 | REASONED; as g_ai_weight_none for the walk pair (decision 0x2000) |
| `D_0050984A` | `g_ai_weight_effect` | data | data_46E620 | cdraft34 | REASONED; as g_ai_weight_none for the card-effect pair (decision 0x3000) |
