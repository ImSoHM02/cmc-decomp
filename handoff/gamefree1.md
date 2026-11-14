# gamefree1 hand-off

Lane: game functions difference 33 used to block, from matched twins. Full build byte-identical at the last commit.

Exact (bare): func_0033DBE0, func_002B5EE0, func_002B49A0, func_002C6460, func_00325B90, func_003A8D30.
Guarded with rows in docs/hard-functions.md: func_002B4A40, __dt__9UnkRec33DFv, func_0032E9E0,
func_00357A50, func_0033B490, func_0033C210.

Open targets, in order
1. func_002B3F50 (game_2B2C00, 572; twin func_002B2DF0): not started.
2. func_003563C0 (game_353BD0, 1,380; twin func_00355E80): not started.
3. func_002C65B0 (game_2C3500): 53 diff after two tries (u8 and s32 mode, switch); the game keeps
   the mode in s1 across the id copy, ours sinks the id's andi into the branch slots. Its
   `follow` targets func_002AEF30/func_002AEFE0 take `UnkStageEntry *` in game_2AB7A0: cast at the store.
4. func_0033B490: 5 lines, one FP register on the first conversion (row).
5. func_0032E9E0: helper `UnkRefArray_grow` is a ruling question; see its row.

What worked
- An igRef user (by-value igRef, `~igRef()` calls) needs a braced `extern "C" { proto; }` right after it;
  moving an existing prototype there is enough (func_0033DBE0, func_00325B90).
- A placeholder prototype `s32 func_X(void);` in a unit's list makes the definition a C++ overload
  ("not found (base)"): fix the list's prototype.
- Re-extension `dsll32/dsra32 24` before `andi 0xFF`: s32 locals passed to an inline with s8 parameters.
- Nops after `jal; slot` before a label whose head a `beqzl` copied: the open case of difference 33;
  don't spend tries on them (func_002B4A40, the UnkRec33D destructor).

Read: rows for the six guarded functions above; matching-log "## gamefree1".
