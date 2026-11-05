# Gates

A gate compares each function that is not yet an exact match with the original and prints
one line per function. `tools/lane/gates.sh` runs every `tools/*_check.py` that takes
`--no-detail`, and a merge must not add a `WARN`. All gates take `--report PATH`
(default: the newest `build/*/report.json`), `--unit U`, `--function F`, `--no-detail`
and `--selftest`.

The gates share `tools/mipsfn.py`. It reads a function from our objdiff base object
(`build/objdiff/src/...c.o`, built with `NON_MATCHING`) and from the original's expected
object (`build/expected/UNIT.o`), decodes both with rabbitizer (R5900, with MMI, the EE FPU
extras and the COP2 loads and stores) and resolves relocations. Data and function symbols
resolve to addresses through `build/main.elf`, so `D_x+8` and a symbol at `D_x+8` are the
same, and a mangled name in our C (`func_X__Fi`) pairs with the split's `func_X`. Next, a
small abstract interpretation runs over the function's blocks. Registers and stack slots
hold symbolic values (argument, constant, data address, loaded field, call result,
expression), so a `%hi` pairs with its `%lo` through the register even across a branch,
and a spilled value is still known after its reload. A value prints as, for example,
`a0->0x10:w` (the word at offset 0x10 of the first argument) or `ret(func_X)`.

## equiv_check

```
python tools/equiv_check.py [--unit alchemy_110630] [--function func_00110640]
```

For every function under 100% that our object defines, it compares:

- **calls**: targets and count, then order. A call through a pointer is named by where
  the pointer came from (`a0->0x0:w->0x58:w` is slot 0x58 of the first argument's
  vtable). Tail calls (`j`, `jr` leaving the function) count as calls. When the targets
  are the same but appear in another address order, it compares the order the control-flow
  graph imposes, so an if/else laid out the other way round is only a `NOTE`;
- **data symbols** referenced, and constants or data addresses passed in `a0`–`a3` and
  `f12`–`f15`;
- **constants**: ALU immediates, values built with `lui`/`ori`/`addiu` where they are
  used, float constants moved into the FPU, shift amounts;
- **memory accesses** off the stack: load or store, base, offset, width and signedness;
- **compares** (`slt`, `slti`, branch conditions, `c.cond.s`), with operand order kept,
  since `a < b` is not `b < a`;
- **conditions**: for each conditional branch, the calls and stores that run only when it
  is true and only when it is false. An inverted condition swaps the two and is named.

| Line | Meaning |
|---|---|
| `OK unit func 92.9%` | the same facts |
| `NOTE unit func ...: ...` | only differences that do not change behaviour: frame size, instruction count, a load repeated, calls laid out in another order with the same control-flow order, a tail call against a call, compares on values the analysis lost track of |
| `WARN unit func ...: ...` | a likely behaviour difference, each named: `call targets differ`, `call count differs`, `call order differs`, `data symbols differ`, `constants differ`, `constant arguments differ`, `memory accesses differ` (offset or base), `store width differs`, `load signedness differs`, `compares differ`, `condition inverted` |

The summary line counts the functions checked, exact (skipped) and not decompiled
(present in the report but not in our object: still `INCLUDE_ASM`). The exit code is 1 on
any `WARN`. `--no-detail` prints only the `WARN` lines and the summary.

A `WARN` is not always a bug, but it must be explained before a merge: either fix the C,
or show the two are equivalent (and record the case in `docs/matching-notes.md` under
"Known benign hits").

### Blind spots

- **Values:** it checks where calls, accesses and compares go and which constants are
  used, not how a stored or passed value is computed. A store of the wrong field's value,
  swapped arguments or a wrong expression are `behav_check`'s job (value provenance).
- **Loop shape:** an index loop against a pointer loop, or a loop with an entry guard
  against a rotated one, changes the constants (`+1` against `+4`, `sll 2`) and the
  compares. Such an equivalent rewrite gives a `WARN` that needs a reader.
- **Lost values:** a value that merges from several paths (a loop variable, a value set on
  both arms of an if) becomes unknown (`?`). Differences that involve only unknown values
  are a `NOTE`, so a real difference on such a value can hide there.
- **Counts:** a memory access or constant used more or fewer times, with the same set, is
  a `NOTE` (re-reads are allowed), so a store executed twice instead of once is not a
  `WARN`.
- **Literals:** a load from our own read-only data pairs with an original data symbol of
  the same bytes. A float the compiler builds with `lui`/`ori` on one side and loads from a
  data symbol on the other is not paired (MWCC 3.0b38 builds float constants with `lui`, so
  the original's float loads are real data).
- **Switches:** the jump table itself is not compared (its targets are code addresses);
  the case bodies are, through their calls, stores and constants. `data_check` covers
  the table's position.
- **Arguments beyond `a3`/`f15`:** constants there are only a `NOTE`, because `a4`–`a7`
  are also the temporaries `t0`–`t3` under EABI.
- **VU0:** COP2 loads and stores (`lqc2`, `sqc2`) count as memory accesses, but VU0 macro
  instructions and their register values are not followed.

The selftest builds its own cases with the build's compiler (MWCC 3.0b38) and assembler
in a temporary folder: each mistake kind against a reference, and equivalent variants that
must stay `OK` or `NOTE`.
