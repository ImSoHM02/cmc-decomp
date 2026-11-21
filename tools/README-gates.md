# Gates

A gate compares each function that is not yet an exact match with the original and prints
one line per function (data_check: one line per unit). `tools/lane/gates.sh` runs every
`tools/*_check.py` that takes `--no-detail`, and a merge must not add a `WARN` or a `HIT`
that `config/gate_known.txt` does not list (see "Known findings" below).
All gates take `--report PATH` (default: the newest `build/*/report.json`; a relative path
is relative to the current directory), `--unit U`, `--function F`, `--no-detail` and
`--selftest`. A `--report` naming a file that does not exist checks every function our
objects define, exact or not, which is how the baselines below were taken.

| Gate | Asks | Catches what the others pass |
|---|---|---|
| `equiv_check` | same calls, data, constants, accesses, compares? | wrong call, field offset, width, constant |
| `behav_check` | each value from the same place? | swapped arguments, swapped stores, wrong field read, `a - b` for `b - a` |
| `defuse_check` | (register-only near-misses) same definitions read? | `a < b` for `b < a` at 99.9%, swapped operands |
| `data_check` | (C data units) same bytes, sizes, order? | a changed table entry or string literal in `NON_MATCHING` C |

On the deliberately wrong C used to prove them (gates2), equiv_check printed `OK` or `NOTE`
for all three functions; behav_check gave `HIT` on all three, defuse_check `WARN` on the
two register-only ones, data_check `WARN` on both changed data units.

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
`a0->0x10:w` (the word at offset 0x10 of the first argument) or `ret(func_X)`. Branches
the original's assembler left as `R_MIPS_PC16` relocations (to `.L` labels) resolve
through the relocation, so both sides get the same control-flow graph.

**Our local data.** MWCC gives every string literal and static table its own section
(`.rodata`, `.data`), referenced through a section symbol; the original references the
split's `D_` label. With `Context(map_locals=True)` (behav, defuse and data checks) each
of our data sections takes the address the linked build gave it, from `build/main.map`
(paired in order by name and size, leaving out what the build's dead-stripping drops:
`mipsfn.kept_sections()` runs `tools/cc.py`'s own `dead_strip()` on a copy in memory), and
a `D_XXXXXXXX` name main.elf does not define takes its address from the name. Both sides
then name the same bytes with the same address. All four gates run with it on (without
it, equiv_check gave 55 `WARN` over the zlib and libpng references: `data symbols differ:
original D_0043B990; ours .rodata`).

A section the map does not place (its function is still `INCLUDE_ASM` in the linked build,
and the original's data is the split's assembly) or a table of code addresses is paired
the way `tools/cc.py`'s `name_data_refs()` pairs the objdiff objects' data:
`Context.pair_locals(ours, orig)`, which the function gates call before each analysis,
sets each of our `%lo`/`%gp_rel` operands naming one of our data sections against the
original's operand at the same place, and places the section at the original's label when
its bytes are the image's (`build/main.elf`) there and every relocated word in it points
where the image's word does. Without it, an objdiff object built while
`orig/SLUS_209.40` was missing (so `name_data_refs()` renamed nothing) gave `WARN` and
`HIT` on `func_002B27F0` (a string), `func_002E7D50` (a table of function pointers) and
`func_002C7AA0` (a `.data` double). Pairing is per object, in the order the functions are
checked; a section a function's own operands do not reach keeps its section name.

**Spellings of one operation.** `mipsfn` reads these the same on both sides (toolsfix1,
each with selftest cases in equiv_check and behav_check):

- a call to MWCC 2.3's runtime `fptosi` (float in `f12`) is the value `cvt.w.s` gives, as
  the game's inline `cvt.w.s`/`trunc.w.s` + `mfc1` (the EE FPU truncates either way); it is
  not a call, but the caller-saved registers are lost across it;
- a `jr` through a word loaded from a switch table (`jtbl_X`, or our local table of code
  addresses) is the switch, also when the index nests too deep to follow: no call, no
  argument registers compared there;
- `paddub rd, rs, $zero` (and the other MMI adds, `por`, `pxor` with `$zero`) is a move;
- demanded bits (`_demand_facts`): the bits each value contributes are followed back from
  what leaves the function (a store keeps its width's low bits, a stack store too; an
  address, compare, argument or return value keeps all). A byte, halfword or word load of
  which only bits inside its width are read loses its signedness, an `sra` whose sign-filled
  bits nobody reads (or of a zero-extended byte) counts as `srl`, an `andi`/`xori` constant
  covering every demanded bit is not a constant of its own (`xori 0xFF` before `sb` is
  `nor`), and `sll k; srl k` is the mask it makes. behav_check compares a stored value on
  its width's bits. A use inside a value the analysis lost (`?`, too deep or merged) is not
  seen, so `func_00318810` and `func_00370720` keep their known entries.

## Known findings

`config/gate_known.txt` lists findings that were reviewed and accepted: the C is
equivalent, and the gate cannot see it (a loop laid out another way, a byte masked
another way). One line per finding, fields separated by blanks:

```
equiv  game/game_2B2C00:func_002B76A0  1e4d90daad96  2026-11-06  unrotated loop tests 1 < n ...
```

gate (`equiv`, `behav`, `defuse`, `data`), `unit:function` (data_check: the unit alone),
fingerprint, date, and the reason, which is the proof in one line. Every failing line a
gate prints carries its fingerprint, `WARN unit func 75.9% [fp bdb9801c5815]: ...`: twelve
hex digits of a SHA-1 over the finding's failing items (`WARN` or `HIT` texts, not the
`NOTE`s) and, for the function gates, our function's instructions and relocations. The
compiler's numbered anonymous labels (`@131`) count by the bytes they label, not their
number, so a header edit that only renumbers them keeps every fingerprint (toolsfix3).

The fingerprint leaves out what a rename or a fold changes while the finding stays the same
(scheme 2, gatefp1; `mipsfn.canon_text()` and `code_key()`):

- in the texts, each name the linked build places (`build/main.elf`, or the address a split
  name `D_x`/`func_x` spells), alone or as `NAME+0xN`, is written as its address, so
  `D_004FE914`, `g_board_marker+0x4` and a renamed label read the same; register names stay,
  and a name the build does not place is mapped back to its first name through
  `config/renames.tsv` (`canon_names()`, symbol rows);
- in the code, each relocated field (the `%hi`/`%lo` halves, a `jal` target, a data word) is
  cleared, and the relocation counts by its target: the symbol's address plus the full
  addend, a `%hi` read with the `%lo` that follows it for the same symbol and a `%lo` with the
  `%hi` before it, so `%lo(D_x)` and `%lo(obj+0x8130)` agree;
- the instructions count as a sorted list, not in order: fold15 swapped two independent loads
  in `script_op_415750_15` and one `lui`/`lw` pair in `script_op_set_attacker_card`. The
  opcodes, registers, constants and compare shapes stay, and the finding's text still says
  what the code does differently.

The texts' instruction counts (`74 instructions against 67`) are NOTE items and not part of
the fingerprint. A change to the C, to a constant, or to a field the code reads still moves
it. The older fingerprint (scheme 1: names mapped to first names, bytes and relocations in
order) is still accepted, so a proposal written before scheme 2 matches; the line of such an
entry prints `[known OLD (scheme 1; scheme 2 NEW), ...]`, and NEW can replace OLD in the list.
All of the list's entries moved to scheme 2 at gatefp1 (2026-11-20). Then:

| Line | Meaning |
|---|---|
| `KNOWN unit func 75.9% [known FP, config/gate_known.txt:8: reason]` | listed; not a failure (counted as `KNOWN` in the summary) |
| `WARN ... [fp NEW; config/gate_known.txt:8 lists OLD: the code or the finding changed]` | listed with another fingerprint: our code or the finding changed, so it fails until reviewed again |
| `NOTE config/gate_known.txt:8 equiv KEY: the gate passes now; remove the entry` | the function no longer fails that gate |
| `NOTE config/gate_known.txt:8 equiv KEY: not checked in this run ...` | (runs without `--unit` or `--function`) the function is exact or gone |
| `error: config/gate_known.txt:8: ...` | a malformed line; the gate fails |

A lane does not edit the list to pass its gates. It proposes an entry in its report: the
line with the printed fingerprint and the proof (the original's instructions against ours,
in a few lines). The orchestrator accepts it at the merge, or sends the C back. The
handling is `mipsfn.KnownFindings` and `mipsfn.gate_line()`, shared by the four gates;
`equiv_check --selftest` tests it.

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
  `f12`–`f15`. Data symbols compare by the address an access reaches (gatefp2): where a base
  register holds a known data address (a `%hi`/`%lo` pair, `lui`/`addiu`, a copy of it, or
  it plus an `addiu` constant), the access counts the address plus its offset, and a symbol
  the code only puts in a register to access through it is not counted on its own. So the
  game's `addiu v1, %lo(D_x); lhu 6(v1)` and our `lhu %lo(D_x+6)` agree, as do a field the
  game reads off its object's base (`D_00502DB0` plus 0x130) and our label at that address
  (`D_00502EE0`). When both sides then reach the same addresses the difference is the
  `NOTE` `the same data addresses spelled through a base register`; otherwise the `WARN`
  lists the names as before. A base the analysis cannot follow (a pointer loaded from
  memory, a phi in a loop, an indexed walk such as `g_snd[?]+0x32a`) is compared as before.
  This settled six entries of `config/gate_known.txt` (`board_add_terrain_bonus`,
  `hit_area_load_actor`, `script_op_set_attacker_card`, `script_op_set_target_card`,
  `script_op_jump_unless_attack_hit`, `script_op_attack_set_result_flags`); the memory
  accesses already compared those addresses (`mipsfn` shifts a known base by the offset);
- **constants**: ALU immediates, values built with `lui`/`ori`/`addiu` where they are
  used, float constants moved into the FPU, shift amounts;
- **memory accesses** off the stack: load or store, base, offset, width and signedness.
  A constant added to the base moves into the offset, so `lui at, 2; addu at, p, at;
  lw -0x7a24(at)`, `li v1, 0x185dc; addu v1, p, v1; lw 0(v1)` and `lw 0x185dc(p)` are all
  `p+0x185dc`, and such a constant is not counted again under constants;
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
or show the two are equivalent and propose a `config/gate_known.txt` entry (below).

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
  the original's float loads are real data). MWCC puts each literal in its own `.lit4` or
  `.lit8` section, so several sections share a name: a literal's key holds its section
  index and its name is its label (`@2883`, else `.lit4#INDEX`), so each load reads and
  pairs the value it really loads (toolsfix5; before, every load of a `.lit4` read the
  first `.lit4` section, and a function with two literals got `WARN data symbols differ`).
  The same holds for `.data` and `.rodata`, which MWCC 2.3 also splits into one section
  per table or string (gatesfix3): our datum's name is the nearest label at or before the
  address (`@185`, `@207+0x10`); a section whose name no other section has keeps
  `.data+0x10`. A load through a base register (`addiu` then `lw 4(a0)`) gets the same name
  as the reference, so its value pairs too (before, every such load read the first section
  of the name, and `func_003C1CE0` paired only one of its two tables).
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

## behav_check

```
python tools/behav_check.py [--unit game_2A7270] [--function func_002A7270]
```

For every function under 100% that our object defines, it takes the values that leave the
function or decide its path, from `mipsfn` (`Facts.stores`, `cmpvals`, `returns`,
`Call.args` and `Call.regs`):

- every **store** off the stack: the value, paired with the original's store to the same
  address (evaluated, so `p->8` with `p = a0 + 4` is the same address as `a0->0xc`) and
  width; a value stored at another address is paired by value;
- every **call's argument registers**: exactly the ones the callee reads (see "The
  callee-reads map"). Calls to one target pair in order when all of them agree, else by how
  many registers agree, the nearest on a tie, so a call missing on one side no longer shifts
  the rest;
- every **compare** (`slt`, `slti`, branch conditions, `c.cond.s`), with operand order;
- **v0 and f0 at each return**, after the delay slot;
- every **store to a stack local** (register saves have no tracked value and drop out). With
  one layout (the same frame, at least 85% of the slots, the same stack addresses passed to
  the calls) each slot's values are compared with the original's: `stack local sp-0x10:w:
  wrong constant ...`. With another layout, one count per stored value and width: `stack
  stores of width w: ours has more {...}, the original {...}`. It is a `HIT` when both sides
  have the same number of stores of that width and some differ, `SOFT` when a side only has
  more, since that can be a spill. Our local template against the original's label counts by
  its bytes, relocated words included (zero in the original's `.bss`), and a wider load
  stored narrower is the narrow load (`lhu` then `sb` is `lbu` then `sb`);
- the **operations** each side uses: `sub`, `div`, `divu`, `add.s`, `sub.s`, `mul.s`, `div.s`
  (a fused `madd.s` or `mula.s` counts as its parts; `subu x, $zero, y` and the trip count of
  an unrolled pointer loop, `subu` then `slti at, n, 9`, count as nothing, and `add` not at
  all, because index and pointer loops differ there). One only one side uses is a
  `HIT`: `operations differ: only ours uses sub`. This catches `-=` for `+=` in a loop, where
  the values are lost;
- with the same calls in address order, a **store or load off the stack on the other side of
  a call**: `SOFT`, `store to a0:w after fa in ours: the original has it across a call`.

Two values are the same when they evaluate the same on six sets of random inputs: each
leaf (argument, field at an evaluated address, data symbol, call result) gets a value from
a keyed hash, the integer operations are computed (add, sub, logic, shifts, set-on-less,
multiply and divide through HI/LO, the MMI zero-moves), and others (float arithmetic,
conversions) are uninterpreted functions, commutative where they are. So `x * 4` and
`x << 2`, `(x + 1) * 4` and `x * 4 + 4`, `a + b` and `b + a` are the same; `a - b` and
`b - a` are not.

| Line | Meaning |
|---|---|
| `OK unit func 92.9%` | every paired value is the same |
| `SOFT unit func ...` | differences that cannot change behaviour or that it cannot decide: `stack address` (frame layout), `lost track` (a value merged from several paths, `?`, in a register both sides set), a store or compare only one side has (equiv_check's domain), `only an indirect call in the callee could read it`, `ours also sets a5` (a varargs or unknown callee: a temporary or an extra argument), `v0 at return ...; no caller reads it`, `(a void function?)` when no direct caller is known |
| `HIT unit func ...` | `wrong field`, `wrong argument`, `wrong constant`, `wrong data symbol`, `wrong call result` (the leaves only one side has), `expression differs` (same leaves, another value), `only ours sets it` or `only the original sets it` (a register the callee reads, even with a lost value), `v0 at return ... only in the original, and a caller reads it`, `stores X to A, the original to B`, `compare operands reversed` |

Text reads as `store to [D_004864D0->0x0:w]+0x4:w: wrong argument: a1 against the
original's a2`: the store's address, then ours, then the original's.

### Blind spots

- **Lost values** (`?`) only pair when both sides describe them the same. They are now rare:
  see "Values in loops and merges" below. A difference in a merged value of another shape
  (`?alt`, `?loop`) is `SOFT`, and two merges of one shape that differ are a `HIT` (not for
  `f0` at a return).
- **A read register with a lost value, set on both sides,** stays `SOFT` (`lost track`): the
  decoder cannot say the two differ. Set on one side only, it is a `HIT`.
- **A loop's index is one number.** All walks share it, so `a[i] = b[j]` with `i` and `j` the
  same counts, and two loops over one base, read as one. The element size is compared only
  as whether one stride divides the other, so a wrong size that divides (16 against 8) needs
  the field accesses to show it.
- **A walk's offset:** a uniform shift over all accesses of a base, or accesses of a base that
  agree in less than half, read as another split between the walk's start and its offsets
  (`SOFT`), which also hides a really shifted loop. A first trip peeled off can read the other
  way, as a `HIT`: 16 of the 67 corpus `HIT`s outside `wrong data symbol` are two libpng
  functions of that kind.
- **If/else arms swapped** read the same to `?alt`, which is a set. `defuse_check` sees it
  when it can compare the function.
- **A register only an indirect call could read:** set on one side, `SOFT`, so a missing
  argument to a thunk that forwards it through `jalr` is not a `HIT`. Set on both sides and
  different, it is compared as usual.
- **Varargs callees** (and calls with no known callee, `call ?`) keep the rule without the
  map: a register only we write is `SOFT` when the original has no value in it or it is
  `a4`–`a7` above the last one the original sets; otherwise `HIT`, so a temporary we leave
  in `a0`–`a3` before such a call is a false `HIT`.
- **Return values with no direct caller,** or whose address is taken: as before, v0 that the
  function also stores or passes, or that is a call's result, makes a difference `SOFT`.
- **Memory between stores and loads** is not modelled, except that a compare of a field just
  stored is taken as the stored value: a load after a store reads a fresh field value, so a
  store and reload that our code does in another order is not noticed.
- **Order against calls** goes by address, not by path, so `case` bodies laid out in another
  order read as moved (the one `store` line on main, `func_002BFEA0`, is that). Loads really
  do move between two compilers on the same C (7 in the corpus below). Both stay `SOFT`.
- **Two calls to the same function** give the same `ret(f)`. Pairing by agreement can match
  a wrong call with its neighbour's arguments when a call is missing; equiv_check's call
  counts see that.
- **Floats** are uninterpreted, so `x * 0.5f` and `x / 2.0f` are a `HIT`. The original's
  float data are treated as constants (their bytes), integer data as variables.
- **Stack locals:** two scalars with their slots the other way round are `SOFT` (`another
  slot order?`) when a side reads the slot back, since those reads are compared as values; a
  slot at or above an address passed on, or one neither side reads (an outgoing argument),
  is a `HIT`. A store only one side has is `SOFT`, so a field of a local never filled is not
  a `HIT`. A stack value holding the address of a local section our object places elsewhere
  reads as `wrong data symbol`, as an argument or a heap store does. A lost value (`?`) is
  not compared.
- **The operation check is a set,** per function: `-=` for `+=` passes if the function has
  another `subu` elsewhere.

### Values in loops and merges

`tools/mipsfn.py` (`_join`) keeps a value where paths meet instead of dropping it:

| Value | Printed | Meaning |
|---|---|---|
| walk | `a0[?]+0x8` | base + index * stride + first trip's offset; a counter is the same with no base |
| loop value | `?loop` | what a loop changes in another way (`sum += x`, `p = p->next`): evaluated from its entry value and its step |
| merge | `?alt` | one of up to 4 values, from an if/else: evaluated from the set |

A pointer loop, an index loop and a byte offset added in the loop (known difference 3) are one
value, so their accesses pair by address. Filters in `behav_check` for one loop's other forms:

| Form | Treatment | Old project's name |
|---|---|---|
| Unrolled by another factor, or written out with no loop (known difference 16): a store only one side has, whole strides from a store of the other side's loop, with that store's value on that trip | dropped; with another value and one candidate, a `HIT` | `unrolled` |
| Same store again in the rest loop of an unrolled loop | dropped | |
| Loop tests: first-trip value in `i < n`, a guard above the loop (`0 < n`, `p < end`), `i < n - k` beside `i < n` | one test | |
| Both sides have tests the other has not (counter against pointer) | dropped | |
| Offsets of a walk differ where no access anchors it | `SOFT` | `xpair` |
| A narrow load stored narrower against the wider one, on stack or heap | same bytes | `covered`, for loads |
| One side walks, the other re-reads what it steps (`a walk on one side only`) | `SOFT` | `gen_of` at the compare |
| Stride neither way a multiple of the other | `HIT` | |

`gen_of` itself is `_gen_of`: a block after a loop that first saw the first trip's value keeps
what the loop made of it. Blocks that are no loop header take each predecessor's latest state,
so a first trip's value does not linger. `describe()` marks all three with a `?`, so
`equiv_check` still calls them unknown origin; there a constant or an access a loop's form
accounts for (stride, scale, trip count, the walked table's address) is a `NOTE`, because
`behav_check` compares the values. Values deeper than 4 levels stay `?` in `equiv_check`'s text
facts; `behav_check` evaluates them up to 16.

Compares have one form per test: `lt` for `ltu` when neither side can be negative (known
difference 1), `0 <u x` and `x <u 1` as `x == 0`, `x ^ y == 0` as `x == y`, a boolean's test as
what it was made of. `beqz` and `bnez` count as compares (rabbitizer gives them their own ids;
they were invisible to every gate before `gates3c`). `mula.s`/`madda.s`/`madd.s` read as their
`mul.s` and `add.s`, and `div1`/`mult1` have their own LO. A stack slot read back narrow gives
its bytes back. A spill (a slot read back whose address nothing takes) is not counted as a
local. `v0` and `f0` a caller never reads are not findings.

## defuse_check

```
python tools/defuse_check.py [--unit infutil] [--function inflate_flush]
```

It looks only at register-only near-misses: the same number of instructions and, one for
one, the same mnemonic, immediates, relocation types, call targets and branch targets,
with registers masked (`$zero`, `$sp`, `$ra`, `$gp` kept). Anything else is `SKIP` (printed
only in detail) and left to equiv_check and behav_check.

On both sides it computes reaching definitions: registers, HI/LO, the FPU condition bit,
the VU0 accumulator and stack slots (`$sp` plus offset); a call defines the caller-saved
registers; a branch reads its operands before its delay slot runs, while a call's
arguments and a return's v0/f0 are read after it; in a branch-likely the slot reaches only
the taken side. A move (`move`, `or`/`addu` with `$zero`, `paddub` with `$zero`, `mov.s`)
is followed to the value it copies when two operands are compared. An instruction whose
operands come from other defining instructions than the original's is followed through the
def-use chains, through moves too (swapped if/else arms differ only at their moves), to what
matters: stores, also to the stack, compares and branches, call arguments, v0/f0 at a return.
A register save reads the entry value of a callee-saved register, one wildcard for all of
them, so saves in another order stay quiet.

| Line | Meaning |
|---|---|
| `OK unit func 99.1%` | every instruction reads what the original's reads: a pure register-allocation miss |
| `NOTE unit func ...` | `commuted operands` of a commutative operation; `ours sets a5, the original does not` before a varargs or unknown call; a register `only an indirect call in the callee could read`, set on one side; `v0 at return ... differs (no caller reads it)`, or `(a void function?)` when no direct caller is known; instructions that read other definitions with no store, compare, argument or return depending on them |
| `WARN unit func ...` | `store at 0x8 (...)`, `compare at 0x54 (...)`, `call at ... argument a1`, `v0 at return ...` reads another value, with the first instruction that differs, ours against the original's |
| `SKIP unit func ...` | not register-only (detail only) |

### Blind spots

- **Only register-only functions:** one extra or moved instruction makes it `SKIP`.
- **Arity:** a call compares the registers its callee reads. For a varargs or unknown
  callee, as in behav_check, an argument register only we set above the last one the
  original sets is a `NOTE`; one the original sets is compared.
- **Void functions:** with no direct caller known, a v0 the original sets and also stores,
  passes or compares is taken as a temporary (`NOTE`); a v0 the original sets and never uses
  must match.
- **Memory** other than stack slots is not a definition: two loads of the same field are
  two values, which is right for register-only code, since the loads are in the same
  places.

## How often the new checks are wrong

Comparing exact functions proves nothing: both sides are the same bytes. So the corpus
compiles every unit with exact functions with another compiler build (game: 3.0b38 for
2.3-ra_sd; zlib, libpng, Alchemy: 2.3-ra_sd), where the C is the same and every finding is
false. Measured on 2,976 exact functions whose bytes change (`gates3b`, 2026-11-08):

| Check | `HIT`/`WARN` | `SOFT` |
|---|---|---|
| Operations | 1 (`sub.s` of an inline float to unsigned against 2.3's call) | |
| Values, all other checks, on the `gates3c` decoder over 3,296 such functions | 67 outside `wrong data symbol` (store 36, compare 14, call 12, other 5; 44 of them through a walk, 5 from the merge rule, 0 from the unrolled-copy and element-size rules). Before `gates3c`, on a decoder that lost most of these values: 61 (42, 11, 5, 3). By function 2,441 `OK` and 461 `SOFT` against 1,439 and 1,447 | 4,222 items against 4,539 |
| Stack, same slot | 260, all a section's address (below) | 2 |
| Stack, counts | 0 | 14 |
| Store across a call | | 0 |
| Load across a call | | 7 |
| defuse, stores to the stack and taint (31 functions in reach) | 0 | |

The 260 are `dependencies$N` against `D_003EC748` and so on in `arkRegister` functions: the
address of a local section stored for an outgoing argument, where the other compiler's data
does not sit at the original's address. The older store and argument checks report 294
`wrong data symbol` `HIT`s in this corpus (and 58 others, most a narrow load against a wide
one). On main `pair_locals` places such sections; the few it cannot are `gate_known` entries,
and no stack slot shows this.

## The callee-reads map

`tools/argmap.py` tells behav_check and defuse_check which argument registers each original
function reads and whether its callers read its return. It is backward liveness over the
original's objects (`build/expected`, `build/asm`), to a fixpoint over the call graph, on
`a0`–`a7`, `f12`–`f19`, `v0` and `f0`. The first gate to need it builds it (about 7 s) and
caches it in `build/argmap.json`, keyed by a hash of the objects and of argmap.py. The cache
comes from the owner's binary, so it stays in `build/`.
`python tools/argmap.py NAME` prints a function's entry; `--rebuild` ignores the cache.

- **A delay slot runs before the callee's reads,** so `jal f; move a1, s0` does not make the
  caller read `a1`. A likely branch's slot runs on the taken edge only.
- **A call or tail call reads what its callee reads.** A call then defines the caller-saved
  registers; through a tail call, `v0` stays live for the caller's caller.
- **`maybe`:** registers still holding the caller's value at a `jalr`, a `jr` through a
  register, a `syscall` or a name no object defines. They pass up through tail calls only;
  through ordinary calls they would soon cover most of the game (f13-f19 and a4-a7 are hardly
  ever written).
- **Varargs:** the entry block saves all of `a4`–`a7` to the stack (printf, sceSdRemote; 18
  functions). The saved registers don't count as reads for a caller, and calls to such a
  function keep the rule without the map.
- **Returns,** for `v0` and `f0`: `yes`, a direct caller reads it after the call, or returns it
  to one that does; `void`, direct callers exist, none reads it, and nothing takes the
  address (a `%hi`/`%lo` in code, a relocation or a word in data); else `unknown`.

A register the callee reads and the two sides differ on is a finding. One it doesn't read is
not, and needs no `gate_known` entry.

## data_check

```
python tools/data_check.py [--unit zlib/inftrees] [--function cplens] [--linked]
```

For every unit whose data comes from C (a subsegment with a dotted type such as
`{ type: .rodata, name: zlib/inftrees }` in `config/main.yaml`: the 10 libpng and 7 zlib
units today), it lays out the unit's sections of each kind from our objdiff base object as
the build links them: the sections `tools/cc.py`'s `dead_strip()` drops are left out, data
alignment is raised as its `align_data()` does, and the sections follow in object order
from the original's start address. Relocated words are filled in (our own sections from this layout, functions
and globals through `build/main.elf`). It then compares with `orig/SLUS_209.40` over the
range the split's `asm/data/UNIT.KIND.s` covers, and names every difference with the
split's label and our symbol there.

| Line | Meaning |
|---|---|
| `OK zlib/inftrees (.data 0x1110, .rodata 0x311)` | same bytes, size and order |
| `NOTE ...` | ours ends before the split's zero padding, or our objects start inside an original label |
| `WARN ...` | `differing run(s): D_0043D810+0x70 (1 byte(s); ours cplens+0x70: 01 against 02)`, `size 0x30 against the original's 0x28`, `tab_b is at 0x400100, the original's at 0x400110 (order)`, relocations it cannot place |

`--linked` checks the objects the build links (`build/src/...`, without `NON_MATCHING`),
which helps find the unit when the executable is not byte-identical. `--function SYMBOL`
keeps only findings about one data symbol. `--report` is accepted and not used.

### Blind spots

- **Statics with equal bytes** in another order are not seen (the order check needs a
  global name); the function gates catch code that references the wrong one, since our
  references resolve to linked addresses.
- **Units whose data comes from the split's assembly** (plain `data`/`rodata` subsegments,
  all the game and Alchemy units today) are not checked; they are assembled byte for byte.
- **bss** kinds compare sizes and order only.
