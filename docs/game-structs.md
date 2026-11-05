# Game structures

Types the game code uses, with the evidence for each layout. The C declarations live in the units and in `include/game/`.

| Type | Size | Fields | Evidence |
|---|---|---|---|
| `igRef<T>`, `igObjectRef` (`include/alchemy/igObject.h`; unify1) | 0x4 | `_ptr` | Alchemy's reference-counted pointer: copy adds one to the count at `_ptr + 4`, destruction subtracts one and calls `func_0015F5D0` when the low 23 bits reach zero (`func_00340CA0`, `func_00341A20`). (game2) One class for Alchemy and the game since unify1. |
| `igArkCore` (`D_00470908`, `include/alchemy/igArkCore.h`; was `UnkArkCore`) | 0x394+ | 0x34 the meta-object list passed to `func_00120590`; 0x390 the vtable's offset in an object | `func_00341920`, `func_00340E90`. (game2) |
| `UnkFader` (`game_2AF500`) | 0x70 | 0x00 eight `{ s32 entry; f32 alpha; }` slots, 0x40 target entry, 0x48 interval, 0x50 duration, 0x58 timer (s64), 0x60 flags (bit 0 on), 0x64 slot count, 0x68 head, 0x6C tail | `func_002AF500`. (game2) |
| `UnkIdTable` (`D_004869B0`) | 0x7200+ | 0x0000 320 records of 0x58 (0x20 flags, 0x28 state), 0x6E00 256 entry pointers (entry 0xF4 id, 0xF8 record index) | `func_002AF500`, `func_002AF930`. (game1, game2) |
| `UnkPacket` (`game_341B00`) | 0x10+ | 0x00 read position, 0x04 write position, bytes from 0x10 | Every packet builder of `game_341B00` (`pkt->data[pkt->writePos++] = b`). (game6) |
| `UnkIntNode`, `UnkIntList` (`game_341B00`) | 0x0C, 0x08 | node: value, previous, next; list: first node, count | `func_00341B00`-`func_00341D70`. (game6) |
| `UnkRecord240` (`D_004FEA30`) | 0x240 | 0x130 card info (`UnkBattleInfo`: id 0x02, owner 0x04, level 0x05, `u16` 0x08), 0x136 byte, 0x138 `u16` | `func_00342AD0`, `func_003427C0`, `func_00349300`. (game6) |
| `UnkBattleMgr` (`D_004FDFD0`, view) | 0x3A88 | 0x000 unit ids by side, 0x150 side objects, 0x15C cursor, 0x16C second cursor, 0x3884 message table | `game_341B00`. (game6) |
| `UnkSlotActor` (`D_004FEA30`, `game_32B1C0`) | 0x240 | 0x00 transform (12 floats, flags at 0x30), 0x34 matrix, 0x74 entry, 0x76 owner, 0x78 flags, 0x80 previous transform, 0x108 four pointers, 0x12C index, 0x130 info, 0x1D4 id tables (1 + 4 x 8), 0x1FC base height (`s16`), 0x200 rise timer, 0x204 handle, 0x210 object, 0x218 eight effects, 0x238 their ids | `func_0032D2F0` (`memset` 0x240, divide by 0x240), `func_0032D420`, `func_0032DE30`, `func_0032E440`. (game5) |
| `UnkSlotInfo` (`D_0048FDE0 + 0x3A0`) | 0x28 | 0x00 `u16` (0xFFFF on reset), 0x04 side, 0x08 value, 0x10 and 0x11 bit flags, 0x12 `s16` | `func_0032D2F0` (`memset` 0x28), `func_0032D420`, `func_0032BFF0`. (game5) |
| `UnkRefArray` (`game_32E630`) | 0xC | 0x00 `igRef` elements, 0x04 count (multiple of 4), 0x08 owner reference | `func_0032E790`, `func_0032E8A0`, `func_0032E6F0`; created with `operator new(0xC)` in `func_00332D50`. (game5) |
| `UnkTrack` (`game_32E630`) | 0xA8 (+0x10 derived) | base `UnkRefArray`, 0x0C-0x20 and 0x30-0x34 references, 0x24 flags, 0x40 colour, 0x44/0x48 cue lists, 0x4C-0x52 lengths and positions, 0x54 buffers, 0x68 time (ns, `s64`), 0x70-0x80 `s64` marks, 0x94 end, 0x98 speed, 0xA4 vtable | vtables `D_0046E2B0`, `D_0046E270`, `D_0046E230`; `func_0032EF00` (deleting destructor), `func_0032F440`, `func_00331990`. (game5) |
| `UnkClip` (`game_32E630`) | 0x50 | 0x00-0x1C eight references, 0x20 flags, 0x24 value, 0x28 wait (`u16`), 0x48 `UnkRefArray *`, 0x4C | `func_00332A90`, `func_00332AD0`, `func_00332E60`. (game5) |
