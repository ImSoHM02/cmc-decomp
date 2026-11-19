# muldi1 hand-off (2026-11-20)

Open targets, in order:
1. The `__muldi3(x, 1000000000)` calls in `func_00331780`, `timed_track_update`, `func_003325D0` (game_32E630) and `script_op_4157B0_47`: no source shape found (toolchain 5.8, candidate known difference in 5.11). Next: find in the game compiler where a right-side constant multiply becomes the shift chain and what condition could skip it (mwdump of code selection, or the x86 code), then retest.
2. Then write `func_003325D0` (304 words; not started), `timed_track_update` (draft `build/muldi1/c1.txt`), `func_00331780` (draft in cdraft2) guarded.

Facts: every MWCC PS2 build tried expands a right-side constant multiply, at `-O0` too, including propagated locals and inline parameters. `k = K; k *= x;` keeps the call but with K in `a0` (swapped; not natural). "The first product in the function is called" fits three functions but not `func_003325D0` (its loop product comes first and is expanded) nor matched `func_003322F0` (two products, both expanded).
Avoid: more spelling variants of the product (about 70 tried in `build/muldi1/mt*.c`).

Rows to read: hard-functions rows for `func_00331780` and `timed_track_update`; matching-log "## muldi1".
Scripts: `build/muldi1/mo.sh SRC.c "FLAGS" [COMPILER]` compiles a test file and lists, per function, `__muldi3` calls and shift chains; `t.sh` as cdraft4's.
