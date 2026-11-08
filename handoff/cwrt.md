# Hand-off: chain cwrt (CodeWarrior runtime, `0x100000`-`0x1027D0`)

Last lane: cwrt1. Merge its branch and start from here.

## State
- `src/cw/runtime.c` is a C unit (yaml `[0x80, c, cw/runtime]`), build byte-identical.
- 16 of 45 functions linked from C: `_d_utod`, the five `dpcmp` wrappers, `func_00100A40`, `func_00100C60`,
  `func_00100A90`, `func_00100AC0`, `func_00100B20`, `func_00100BC0`, `func_00102300`,
  `func_00102450`, `func_00102790`, `func_001027A0`.
- Hand-written, stay `INCLUDE_ASM` (or later `asm` functions): `func_00102310` (context
  restore, jumps to `$a2`) and `func_00102380` (context save, calls `func_00100CA0`, never returns).

## Open targets, in order
1. `func_00100990`, `func_001009C0`, `func_001009F0`, `func_00100A20`: row in
   `docs/hard-functions.md` (cw/runtime). They need the frame kept around the last call;
   `-Cpp_exceptions on` gives it (`build/cwrt1/t1.c` compiled by hand). Needs an orchestrator
   decision on file cuts and a `config/cflags.txt` line; `0x102790`/`0x1027A0` tail-call, so
   they are in a file with exceptions off.
2. Medium bodies: `func_00102400` (calls `func_00100B20` three times),
   `func_00102470`, `func_00100530`..`func_00100660`; `__dl__FPv` has an `$fp` frame and a landing
   pad calling `func_001011A0` (an exception spec with exceptions on), so it waits for item 1.
3. Big ones (exception unwinder): `func_00100CA0`, `func_00100E30`, `func_001011A0`,
   `func_001013D0`, `func_001015A0`, `func_00101E20`, `func_00102140`, `func_00102520`.

## What worked
- Default unit flags match plain bodies. The varint decoders need the bytes read into locals
  between the tests (`b1 = p[1];` after the first `if` returns), with one `return` per case.
- `_d_utod`: zero-extend to `unsigned long long`, `(long long)v > 0` test, else halve with the low
  bit kept and add the double to itself.

## Avoid
- Don't write the bytes inline in the expressions (`p[1] << 8`): all loads move to the case.
- An if/else chain with one `return p` at the end gives 9 diffs in the decoders.

Logs and blocks: `build/cwrt1/b1.txt`..`b4.txt`. Log: `docs/matching-log.md` "## cwrt1".
