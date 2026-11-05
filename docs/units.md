# Units

How `SLUS_209.40` is cut into units (splat subsegments, `config/main.yaml`), and the evidence for
each cut. "Proven" means the cut is backed by evidence that leaves no other reading; "guess" means
the cut is only a convenient place that no evidence rules out. Every guess can move: while a unit
is still `INCLUDE_ASM`, moving a cut is a yaml edit and `python configure.py --split`.

The executable has one merged, unnamed load section (`0x100000`–`0x46E800` in the file, bss to
`0x50AB80`), so no section headers help. File offsets are vram − `0x100000` + `0x80`.

## Regions

| Region | Vram | Units | Kind | Evidence for the outer cuts |
|---|---|---|---|---|
| ELF header | file `0x0`–`0x80` | `elf_header` | binary blob | ELF and program headers, padded to the load image at file offset `0x80`. |
| CodeWarrior C++ runtime | `0x100000`–`0x1027F0` | `cw/runtime` (46 functions) | asm | Start of the image. The end is the switch of idioms: `paddub` moves and `sq` saves stop, `daddu` moves start (`docs/compiler-id.md`). |
| Intrinsic Alchemy v3.0 | `0x1027F0`–`0x262280` | `alchemy/alchemy_XXXXXX` (87 units, 7,552 functions) | C, `INCLUDE_ASM` | Idiom switch at both ends; the libpng strings start at `0x262280`. Internal cuts: guesses (below). |
| libpng 1.0.8 | `0x262280`–`0x2753A0` | `lib/libpng` (126) | asm | **Proven** end: zlib's first unit (adler32) starts at `0x2753A0` (`docs/compiler-id.md`, unit layout matched). |
| zlib 1.1.3 | `0x2753A0`–`0x278E10` | `lib/zlib` (23) | asm | **Proven**: compiler-id matched all 23 located functions and the unit order adler32, crc32, deflate, infblock, infcodes, inffast, inflate, inftrees, infutil, zutil. The per-file cuts inside are known from that work and belong to the zlib import lane. |
| after zlib | `0x278E10`–`0x2790B8` | `lib/after_zlib` (15 small functions, 576 bytes) | asm | Past zutil and before the Sony crt0; not identified. Same idioms as the block (guess: Alchemy or libpng glue). |
| Sony SDK 2.7 + newlib | `0x2790B8`–`0x2A7270` | `sdk/sdk` (873) | asm | Starts at the ELF entry point (crt0). ee-gcc idioms (`sd` saves, 8-aligned functions) end at `0x2A7270`. Kept in assembly by owner decision. |
| Game code | `0x2A7270`–`0x3D8748` | `game/game_XXXXXX` (51 units, 3,310 functions) | asm | `paddub`/`sq` idioms of the game's compiler; the text ends at `0x3D8748` (zero padding to the VU1 block). Internal cuts: guesses (below). Assembly until the game's compiler is found. |
| Alchemy VU1 microcode | `0x3D8748`–`0x3EC6C0` | `vu1/microcode` | data | Starts after the text's zero padding at `0x3D8780`; its size (`0x13F40`) equals the `vu1_end_UCODE_END` offset in Alchemy's own VU1 entry table. 150 entry points are labelled from that table (`tools/vu1_symbols.py`). |
| Data | `0x3EC6C0`–`0x46E800` | `data` | data, one block | Guess: not yet cut into .data/.rodata/.sdata or per unit (see "Data"). |
| bss | `0x46E800`–`0x50AB80` | (noload) | bss | From the program header (`memsz`). |
| ELF tail | file `0x36E880`–end | `elf_tail` | binary blob | Section-name table, `.comment`, `.reginfo` and section headers. |

## Function starts

splat (spimdisasm) finds functions from calls and from the code after a return; it found 11,854.
`tools/find_functions.py` adds the ones it cannot see and writes `config/functions_seed.txt`
(addresses only), which brought the count to 11,944:

- pointer targets in the data area (vtables, handler tables): 4,521, of which about 90 were
  merged into a neighbour before (most after a `jr $reg` tail call or a dispatch through a
  function-pointer table, for example `0x2B8350`, the first handler behind `0x2B8320`);
- frame-building code right after a `jr $reg` tail call: 57.

A pointer target counts only if it is 16-aligned (every Metrowerks function is; the Sony code is
8-aligned), and either builds a stack frame or follows a return with only padding between. Targets
of bounds-checked switch tables are skipped, since those are case labels.

`python tools/split_check.py` checks the result against the original:

| Region | Functions | Fall through | Branch out | Unused seeds |
|---|---:|---:|---:|---:|
| CW runtime | 46 | 1 | 0 | 0 |
| Alchemy | 7,552 | 0 | 0 | 0 |
| libpng + zlib | 164 | 0 | 0 | 0 |
| Sony SDK + libc | 872 | 2 | 2 | 0 |
| Game | 3,310 | 0 | 0 | 0 |

Known doubts, all left as they are on purpose:

- `0x102380` (CW runtime) ends in a call and never returns (an exception throw), so it "falls
  through" into padding. Not a fragment.
- Sony SDK `0x27C2B8`: hand-written MMI code with a 16-byte constant inside it at `0x27C300`;
  spimdisasm prints it as data. Two `j 0x27C2B8` tail jumps (from `0x27B4D8`, `0x27B51C`) are the
  two "branch out" rows. Assembly-only region.
- 31 "switch tables" that splat labels `jtbl_` are really dispatch tables of handler functions
  (state machines: `table[state]` with no bounds check, then `jr`), mostly in the game code at
  `0x415180`–`0x417C68` and `0x4243C0`, `0x4410D0`, `0x4594B0`. Their targets are now functions.
  The name `jtbl_` stays on the table.
- Switch tables in the data block do not get `.L` case labels, since the data is not split into
  per-unit rodata yet; the tables hold plain addresses, which is exact for the build.
- 17 Alchemy functions use VU0 macro instructions; `tools/fix_asm.py` writes those as `.word` in
  the per-function asm so mwccgap can assemble them.

## Cuts inside Alchemy and the game (guesses)

There are no source file names in the executable. `tools/unit_bounds.py` collects what evidence
there is, from the data each function uses:

- Metrowerks keeps a file's string literals, float constants and switch tables in that file's
  own sections, and the linker lays out the files' data in code order. So a cut between two
  functions is possible only if, within 40 functions either side, everything used before it lies
  below everything used after it. Functions with no possible cut between them are an "atom" and
  must share a file.
- Two functions using different copies of the same string or float constant are in different
  files, since Metrowerks merges duplicates only within a file.

| Region | Functions | With such references | Possible cuts | Largest atom | Duplicate-copy pairs | Certain cuts |
|---|---:|---:|---:|---:|---:|---:|
| Alchemy | 7,552 | 734 | 3,618 | 160 functions | 66 (need at least 14 cuts) | 0 |
| Game | 3,310 | 158 | 3,111 | 36 functions | 11 (need at least 4 cuts) | 0 |
| libpng + zlib | 164 | 50 | 67 | 97 functions | 2 | 0 |

That is too little to place file boundaries: the game builds most float constants in registers
and uses few strings, and Alchemy reaches its strings through data. So the units are **address
cuts**: about every 64 functions, at a possible cut, never inside an atom. Names are
`<region>_<start vram>`. They are not files and will be re-cut.

Leads for a lane that places real boundaries in Alchemy:

- About 717 Alchemy functions are three-instruction getters returning one global (the
  `getMeta`-style accessors of its reflection system; `func_001D0010` is one). Their globals sit
  in bss from `0x46EB08` on. In runs of consecutive getters the globals' addresses go down as the
  code goes up as often as up (313 of 716 pairs descend), and some vtables in `0x45Dxxx` run
  backwards against their functions' order too. If this compiler writes a file's data in reverse
  order of definition, each ascending step marks a file boundary; that hypothesis can be tested on
  zlib, which uses the same compiler and whose files are known.
- 870 vtables and pointer tables point into Alchemy; the functions only one table uses are
  that class's own virtual methods. Their ranges overlap across most of the block, so several
  classes share a file or a class's methods are spread over several files.
- Alchemy keeps 457 class names and about 1,260 field names as strings (reflection data); the
  data that uses them is ordered by file.

## Data

The data block `0x3EC6C0`–`0x46E800` is one `data` unit for now. What is known of its layout:

- jump and dispatch tables lie between `0x415180` and `0x459F00` (382 found by splat);
- dense pointer tables (vtables) fill `0x45C000`–`0x46E800`;
- strings cluster in `0x3F4000`–`0x3FC000` and `0x424000`–`0x440000`;
- `$gp` is `0x476670`, so small data starts near `0x46E670` and runs into the bss.

Cutting it into .data/.rodata/.sdata and per unit comes with matching: a decompiled function's
literals and tables have to land at the original addresses.
