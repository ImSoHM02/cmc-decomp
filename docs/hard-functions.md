# Hard functions

Open functions that a lane couldn't match within the attempt cap, the fakematch list, and the original-code stand-ins. The next lane on a function starts from its row.

**Row rules.** These are what kept the last project's file usable; it reached 837 KB because solved rows stayed and rows grew into lane diaries.
- One row per function, or per family of identical twins.
- About 600 characters at most. The full lane history goes in `docs/matching-log.md`, and the row points to it (`log: SL123`).
- Every row has three parts: **tried** (the levers and the forms), **the diff showed** (words left, their kind, what the dump says), **next** (one concrete step).
- When a function becomes exact, move its row to `docs/hard-functions-done.md` in the same commit, with the lever in one line.
- Status words: `open`, `parked` (waiting on a new tool or idea), `retired` (an orchestrator ruling with its reason; it reopens only with new evidence), `stand-in` (linked from the original's code).

## Open

| Unit | Function | Left (words, kind) | Tried | The diff showed | Next | Status |
|---|---|---|---|---|---|---|
| game/game_2AF500 | `func_002AF930` | 28 of 28: loop shape | Nested `for` over ids 0xE000..0xEFFF and 256 entries, `break` and `i == 256` test. | Compiler mechanism 3 and 4 (`docs/compiler-id.md`): 2.3 advances a pointer into `entries[]`, the game keeps `i` and adds `i * 4` to the base, and pads the short loop with a `nop`; the game also keeps an `andi 0xFFFF` on the returned id. C checked by hand: same constants, offsets 0x6E00/0xF4, same result. | None in C; needs the game's compiler. | parked |
| game/game_2B2C00 | `func_002B4B50` | 12 of 13: loop IV | `for (i = 0; i < 6; i++) if (slots[i] == value) return i; return -1;` | Mechanism 3: 2.3 walks a pointer, the game adds a byte offset to the base each pass. C checked by hand. | None in C. | parked |
| game/game_2B2C00 | `func_002B76A0` | 8 of 9: loop layout | `while (p < n) p <<= 1;`, `for` with an empty body, `while (1) { if (p >= n) break; ... }`. | The game's loop is not rotated: test at the top, `bnezl` into the body, `b` back; 2.3 rotates it with a guard (`slti a0, 2`) or makes a `beqz`/`b` loop. Probably mechanism 4 (loop pass). C checked by hand. | None in C. | parked |
| game/game_2A7270 | `func_002A94E0` | 20 of 23: FPU | One expression `x*x + y*y + z*z + w*w`, then four divides. | Mechanism 2 (2.3 emits `mula.s`/`madda.s`/`madda.s`/`madd.s`; the game `mula.s`, `madd.s`, `mul.s`, `adda.s`, `madd.s`) and mechanism 5 (the game has two `nop`s after the last `div.s` before `jr`). C checked by hand. | None in C. | parked |
| game/game_312140 | `func_00318810` | 6 of 16: byte mask | `&= ~mask` with an `s32`, `u8` or `s8` mask, `(u8)~mask`, `mask ^ 0xFF`, a local `u8 mask = ~bits[i]`. | The game loads the mask with `lb`, then `xori 0xFF` and `andi 0xFF`; 2.3 gives `lbu` and `nor` (or `xori` without the `andi`). Its siblings `func_003187D0` and `func_00318850` match with `s32 mask`. Probably mechanism 1 (narrow-unsigned handling). | Compile the same C with the 2.4 build (a probe only) to see if it gives `lb`/`xori`/`andi`; if so, retire it as mechanism 1. | open |
| game/game_2A7270 | `func_002AA750` | 28 of 32: address form | `if (p) dtor(p, 1); p = NULL;` per branch, a local `T **p = &big->field`, and a real C++ `delete` (no null test, so wrong). | The game loads the pointer through a computed field address (`lui 1; ori 0x85DC; addu; lw 0`) but stores NULL with the `lui at, 2` form; 2.3 uses the `at` form for both. C checked by hand: same calls, constants and offsets. | Try an inline helper taking `T *&` (a safe-delete), with dump evidence. | open |
| game/game_2A7270 | `func_002A8120` | 0 alone; 10 in the build | Exact compiled alone (the objdiff base). | In the build, the `asm void func_002A76D0() { nop ... }` stub that mwccgap writes for the INCLUDE_ASM function before it changes how the six float constants are scheduled. Reproduced in a scratch file: an `asm` function before a C function moves its `lui`/`mtc1` order. | A tooling fix (mwccgap or `tools/cc.py`), then link it. | parked |
| game/game_318890 | `func_00319640` | 18 of 23: copies | `alloc(size, align)` with `align` as `u16`, `s32`, `u32`, and `(u16)align` in the call. | The game does `andi v0, a3` first, then `s1 = a2` and `a1 = a2` (the argument straight from `a2`); 2.3 passes `a1` from the saved `s1` copy and narrows straight into `a2`. Same calls and constants (C checked by hand). | Try the size as a second named local, or a C++ member with `this`. | open |
| game/game_337FF0 | `func_0033BB80` | 2 of 25: load order | Callee `arg3` as `u16`, `s32`, `u32`; `!f()`, `f() == 0`, early return. | Only the order of the three argument loads (`a0`, `a3`, `a1` in the game) differs in the first call; the `u16` form matches the second call. A scheduler tie, not one of the six known mechanisms. C checked by hand. | Probe with a local for `unkC0`. | open |
| game/game_33D360 | `func_0033EB10` | 3 of 9: compare register | Two `if` clamps (`>= 64`, `> 63`, `!(v < 64)`), two ternaries. | Identical code except that the game computes `slti` into `$v1` and 2.3 into `$at`; ternaries add a `beqzl`. C checked by hand: clamp to 0..63, byte store at 0x3C. | A compare temp the allocator sees as a value (a boolean local) is the remaining guess; it would need a ruling. | open |
| game/game_33D360 | `func_00340C60` | not tried | | Reads and writes four `.sbss` bytes through `$gp` (`D_0046EA9C`-`D_0046EAA8`); `func_003D4F70` in `game_3C4080` does the same with `D_0046EAA4`/`D_0046EAA8`. The game's flags are `-sdatathreshold 0`, which never emits `$gp` loads, so these two files had another threshold or the bytes another declaration. | Find the threshold that puts 1-byte objects in `.sbss` (`-sdatathreshold 1` to 4) for those two files; owner or orchestrator decision. | parked |
| several | `func_002B4DA0`, `func_002C7AA0`, `func_002E7D50`, `func_002B27F0`, `func_00315B30` | 0 (exact) | Exact C behind `NON_MATCHING`. | They can't link yet: a jump table (`jtbl_00440CF0`), local handler-table templates (`D_004154F0`, `D_00415ED0`) and a string (`D_00440CA0`) live in the assembly data, and `func_00315B30`'s smart pointer makes MWCC emit `__dt__6UnkRefFv` out of line, which the original linker dead-stripped. | Split the units' data into C; dead-strip game objects in `tools/cc.py`. | parked |

## Fakematches (accepted with evidence)

| Unit | Function | Construct | Evidence | Ruling (date) |
|---|---|---|---|---|

## Original-code stand-ins

| Unit | Function | Budget (words) | Why the C can't match | Ruling (date) |
|---|---|---|---|---|
