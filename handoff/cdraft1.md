# cdraft1 hand-off (2026-11-20)

Open targets, in order:
1. `actor_mask_rect` (game_3D6B00): 19 `a`-register lines with `(u8)ax` casts in the compares; needs a ruling on those casts first. Blocks `build/cdraft1/d3.txt` (95 diff, WARN), `d5.txt` (19 diff).
2. `func_003D7470` (game_3D6B00, guarded): by-value `vec_dot3` helper awaits a ruling; then the `from - to` subtraction order (game: z, y, x).
3. `func_00343490` (game_341B00, guarded): the game folds three `i--` into one `-3`; `build/cdraft1/c3.txt` (`digits[i - 1]`, `i -= 3`) got 35 lines but is not natural.
4. `func_002A9A00` (game_2A7270, guarded): the address-form wall, shared with `func_002AA810` and `func_002AA630`; solve it once there.
5. `scene_objects_create`, `game_systems_create`: the `new UnkBig` inlines an empty element loop (8 x 0x2C, inner 4 x 4 bytes) after `__ct__8UnkSceneFv`: the same wall as `msg_table_init`'s `__construct_array`.

What worked: `extern "C" {}` prototypes placed before the function (C++ units); try.sh `//== @head` for them; `memcpy` where the game calls it; `for (;;) { if (c) break; }` for top-tested loops; an `extern const` struct copy for `ld`/`sd` initialisers.
Avoid: writing compiler-generated thunks out (`func_002AFB60`: the argument order differs); the ParticleArray vtable probe until the game's inliner settings are known (2.3 calls `__ct__13ParticleArrayFv` out of line).

Rows to read: `docs/hard-functions.md` rows for `func_002A9A00`, `func_00343490`, `actor_mask_rect`, `func_003D7470` (end of the Open table), and the updated rows for `func_002AFB60` and the game_3D4F40 vtable probes.
