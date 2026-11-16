# nearmiss2 hand-off

Chain: guarded game drafts at 99.0-99.55% under -al3. Each target's row in docs/hard-functions.md
ends with a `nearmiss2 (-al3)` note; read it before trying anything.

Done: `func_0032B350`, `func_002E06D0`, `func_00371840`, `func_00373530`, `func_00341CB0`,
`func_00322340` exact. What worked: `declsweep.py --split-init` (four of six), an `s32` local for a
byte id, and an `s32` return where the game leaves the new count in `v0`.

Open, closest first:
1. `func_00320250` (1 word) and `func_0031BCC0` (3): ours starts a loop's byte offset with
   `sll sN,zero,2`, the game with `paddub sN,zero,zero`; same as `func_0033C2C0` (reversed there).
   `i = 0` at the declaration and `do`/`while` don't help. Next: a before-register dump.
2. `func_002DFF50` (1): the clamp stores `swc1 $f0` (live zero) where ours stores `sw zero`.
3. `func_00320930` (2, sched): the `D_00486518` argument load comes after `light->unk24`'s.
4. `func_002C2420` (2): `addu` operand order of args 2 and 3 (row 485 has the dump analysis).
5. Colour only, declsweep done: `func_002B0160`, `func_002B7750`, `func_002E09D0`,
   `func_003B2B00`, `func_003B7B50`, `func_00373130`, `func_00349090` (13), `func_003200A0` (8),
   `func_002A73B0`, `func_002BB350`.

Avoid: re-running declsweep on the rows above.

Ruling wanted: `func_00341CB0` returns `s32` (fix2 had kept it `void`); other units' prototypes
still say `void`.

Scripts: build/nearmiss2/ (t.sh, getblk.py, putbody.py, unguard.py, rownote.py, notes.txt).
