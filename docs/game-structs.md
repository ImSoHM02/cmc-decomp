# Game structures

Types the game code uses, with the evidence for each layout. The C declarations live in the units and in `include/game/`.

| Type | Size | Fields | Evidence |
|---|---|---|---|
| `igRef<T>`, `igObjectRef` (`include/alchemy/igObject.h`; unify1) | 0x4 | `_ptr` | Alchemy's reference-counted pointer: copy adds one to the count at `_ptr + 4`, destruction subtracts one and calls `func_0015F5D0` when the low 23 bits reach zero (`func_00340CA0`, `func_00341A20`). (game2) One class for Alchemy and the game since unify1. |
| `igArkCore` (`D_00470908`, `include/alchemy/igArkCore.h`; was `UnkArkCore`) | 0x394+ | 0x34 the meta-object list passed to `func_00120590`; 0x390 the vtable's offset in an object | `func_00341920`, `func_00340E90`. (game2) |
| `UnkFader` (`game_2AF500`) | 0x70 | 0x00 eight `{ s32 entry; f32 alpha; }` slots, 0x40 target entry, 0x48 interval, 0x50 duration, 0x58 timer (s64), 0x60 flags (bit 0 on), 0x64 slot count, 0x68 head, 0x6C tail | `func_002AF500`. (game2) |
| `UnkIdTable` (`D_004869B0`) | 0x7200+ | 0x0000 320 records of 0x58 (0x20 flags, 0x28 state), 0x6E00 256 entry pointers (entry 0xF4 id, 0xF8 record index) | `func_002AF500`, `func_002AF930`. (game1, game2) |
