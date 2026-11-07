# PS2 layer hand-off (alch26; units `alchemy_23DC20` to `alchemy_261EF0`)

Done: 73 exact (all bodies of 3-16 instructions but the rows), 12 behind `NON_MATCHING`, 3 back to `INCLUDE_ASM`.
Read `docs/matching-log.md` "## alch26", `docs/game-engine.md` 2.9 and the seven alch26 rows in `docs/hard-functions.md`.

## Open question first: the compiler
- The layer is plain C (no vtables, no class members); everything is `extern "C" func_XXXXXXXX`.
- Scored under other builds with `build/alch26/alt.sh BUILD` (compiles the six units into the objdiff paths, scores, then deletes those objects so ninja rebuilds them): 3.0.3-020716 gives 75 exact, the configured 3.0b52 73, 3.0b38 73, 3.0-011126 / 3.0.1-020123 61, 2.x 46.
- 3.0.3 matches `func_0023DC20` and `func_0024D240` (b52 adds a `nop` after a delay-slot store before a label) and loses none.
- Neither gives the original's loops exactly: the original enters loops by `b` to a bottom test and pads short loops with three `nop`s.
- Proposal (needs the orchestrator; config is not ours): per-file `config/cflags.txt` lines for the six units with 3.0.3-020716 and the region flags `-O4,p -sdatathreshold 0 -str readonly -lang c++ -Cpp_exceptions off -RTTI off`. Before that, test a larger sample (batch 3, 17-40 instructions) under both builds.

## Open targets, in order
1. Settle the compiler (above). Then retry the rows, the loops first.
2. Bodies of 17-40 instructions: `python build/alch26/surv.py 40 17` (lists unwritten functions with size, calls, data); `show.py MAX MIN` prints compact bodies.
3. `func_00246520` (the only module init): a bitfield set in byte 0x40 of `*D_0047A5A4` and a 64-bit load returned; not written.
4. `func_002468E0` is hand-written (`bc0f` loop): leave it as assembly.
5. `func_00251D90` is a float determinant-like `madd`/`msub` chain with a stack argument: later.

## Method that worked
- Write `bN.c` with `//@ func_X` blocks and `//@decl alchemy_UNIT` blocks; `python build/alch26/put.py bN.c`; `bash build/alch26/chk.sh` (builds the six objdiff objects, prints misses); `dis.sh UNIT FUNC` for our code; `cc1.sh FILE BUILD` to try one file under another build.
- Misses: `wrap.py FUNC...` wraps them in `NON_MATCHING`; `unwrap.py` puts the plain `INCLUDE_ASM` back.
- Data: declare each `D_` symbol the asm names (arrays of 64-byte records are declared once per field address so relocations name the right symbol).

## Avoid
- Rotated `while` loops: equiv_check WARNs on them (`func_00244D50`, `func_0025DA50`, `func_00260350`); they are back to assembly.
- Don't leave objects built by `alt.sh` in place: it deletes them; if it is interrupted, delete `build/objdiff/src/alchemy/alchemy_2*.c.o` by hand.

## Unit boundaries
- No doubt found yet: `0x47A9D0` (context index) and `0x3F94D8` (dirty word) are used from `alchemy_23DC20`, `alchemy_246400` and `alchemy_251940`, so these may be one file, as `docs/units.md` already says.
