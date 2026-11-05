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
| CodeWarrior C++ runtime | `0x100000`–`0x1027D0` | `cw/runtime` (45 functions) | asm | Start of the image. The end is the switch of idioms (`paddub` moves and `sq` saves stop, `daddu` moves start, `docs/compiler-id.md`) and the first Alchemy file's module init at `0x1027D0` ("Alchemy translation units"). |
| Intrinsic Alchemy v3.0 | `0x1027D0`–`0x262280` | `alchemy/alchemy_XXXXXX` (13 units, 7,567 functions) | C, `INCLUDE_ASM` | Idiom switch at both ends; the libpng strings start at `0x262280`. Seven units are Alchemy's real files; the last 330 functions keep address cuts ("Alchemy translation units"). |
| libpng 1.0.8 | `0x262280`–`0x2753A0` | `lib/libpng` (126) | asm | **Proven** end: zlib's first unit (adler32) starts at `0x2753A0` (`docs/compiler-id.md`, unit layout matched). |
| zlib 1.1.3 | `0x2753A0`–`0x278E10` | `lib/zlib` (23) | asm | **Proven**: compiler-id matched all 23 located functions and the unit order adler32, crc32, deflate, infblock, infcodes, inffast, inflate, inftrees, infutil, zutil. The per-file cuts inside are known from that work and belong to the zlib import lane. |
| after zlib | `0x278E10`–`0x2790B8` | `lib/after_zlib` (15 small functions, 576 bytes) | asm | Past zutil and before the Sony crt0; not identified. Same idioms as the block (guess: Alchemy or libpng glue). |
| Sony SDK 2.7 + newlib | `0x2790B8`–`0x2A7270` | `sdk/sdk` (873) | asm | Starts at the ELF entry point (crt0). ee-gcc idioms (`sd` saves, 8-aligned functions) end at `0x2A7270`. Kept in assembly by owner decision. |
| Game code | `0x2A7270`–`0x3D8748` | `game/game_XXXXXX` (51 units, 3,310 functions) | asm | `paddub`/`sq` idioms of the game's compiler; the text ends at `0x3D8748` (zero padding to the VU1 block). Internal cuts: guesses (below). Assembly until the game's compiler is found. |
| Alchemy VU1 microcode | `0x3D8748`–`0x3EC6C0` | `vu1/microcode` | data | Starts after the text's zero padding at `0x3D8780`; its size (`0x13F40`) equals the `vu1_end_UCODE_END` offset in Alchemy's own VU1 entry table. 150 entry points are labelled from that table (`tools/vu1_symbols.py`). |
| Data | `0x3EC6C0`–`0x46E800` | `data`, `data_*`, `alchemy/*_data` … | data | Section layout known; the seven Alchemy files' parts are cut out (see "Data"). |
| bss | `0x46E800`–`0x50AB80` | `alchemy/*_sbss`, `alchemy/*_bss`, `bss_*` (noload) | bss | From the program header (`memsz`); cut like the data. |
| ELF tail | file `0x36E880`–end | `elf_tail` | binary blob | Section-name table, `.comment`, `.reginfo` and section headers. |

### Sony SDK

The `sdk/sdk` unit holds these libraries in link order (lane sdknames1). The banners
`PsIIlib<name>27x0` sit in `.data` in the same order (graph `0x3FE1F0`, dma `0x3FE230`, ipu
`0x3FE440`, kernl `0x3FE4C0`, cdvd `0x3FFBC0`, pad `0x401780`, sdr `0x4017C8`, mc `0x401808`;
libkernl, libcdvd, libpad and libmc are the 2.7.1 builds). A cut is placed where the code that
reads each library's data block, its strings and its RPC server ids changes hands.
`tools/sdk_names.py` names 570 of the 872 functions (`config/sdk_names.txt` plus 25 names
already in `config/symbol_addrs.txt`).

| Library | Vram | Functions | Evidence for the cut |
|---|---|---:|---|
| crt0 | `0x2790B8`–`0x2792E8` | 3 | ELF entry `_start`, `_exit`, `_root`. |
| libgraph | `0x2792E8`–`0x279D88` | 9 | Reads the block after its banner (`0x3FE200`); "sceGsSyncPath:" messages. |
| libdma | `0x279D88`–`0x27A5D0` | 19 | "libdma: sync timeout"; DMA channel registers; data at `0x3FE240`. |
| libmpeg | `0x27A5D0`–`0x282518` | 145 | MPEG-2 decoder messages; data `0x3FE250`–`0x3FE430`, between the dma and ipu banners (libmpeg has none). |
| libipu | `0x282518`–`0x282840` | 3 | `0x2825E8` reads the quantiser tables after the ipu banner. The cut at `0x282518` is probable, not proven. |
| libkernl | `0x282840`–`0x28C1C8` | 363 | Syscall stub table from `0x282840`; SIF, RPC, file I/O (server `0x80000001`), IOP heap (`0x80000003`), module loading (`0x80000006`), DECI2, newlib glue, kernel patches. |
| libcdvd | `0x28C1C8`–`0x28DFD8` | 35 | "Libcdvd" messages; servers `0x80000592`–`0x8000059C`. Starts with the alarm handler that `0x28C1F0` passes to SetAlarm. |
| libpad | `0x28DFD8`–`0x28F458` | 30 | "libpad:" messages; servers `0x80000100`/`0x80000101`. |
| libsdr | `0x28F458`–`0x28F858` | 4 | "sceSdRemoteInit()"; server `0x80000701`. |
| libmc | `0x28F858`–`0x291048` | 28 | "libmc" messages; server `0x80000400`. |
| libmtap | `0x291048`–`0x2914D8` | 7 | "libmtap:"/"sceMtap*" messages; servers `0x80000901`–`0x80000905`. |
| newlib libm | `0x2914D8`–`0x297F90` | 47 | `e_*`, `ef_*`, `k_*`, `kf_*`, `s_*`, `sf_*`, `w_*`, `wf_*` objects in archive order. |
| newlib libc | `0x297F90`–`0x2A4630` | 149 | `abort` … `__swsetup`, in archive (alphabetical) order. |
| libgcc | `0x2A4630`–`0x2A7270` | 30 | libgcc2 DImode routines, then fp-bit with the GOFAST names (`dpadd`, `fptodp`, `fptoui`…). |

## Function starts

splat (spimdisasm) finds functions from calls and from the code after a return; it found 11,854.
`tools/find_functions.py` adds the ones it cannot see and writes `config/functions_seed.txt`
(addresses only), which brings the count to 11,958:

- pointer targets in the data area (vtables, handler tables): 4,521, of which about 90 were
  merged into a neighbour before (most after a `jr $reg` tail call or a dispatch through a
  function-pointer table, for example `0x2B8350`, the first handler behind `0x2B8320`);
- frame-building code right after a `jr $reg` tail call: 57;
- every code pointer in the `.vtables` section, even where it follows a `jr $reg` tail call with
  no padding: 14 more, all three-instruction virtual-call thunks (`0x1C0050` was the first found).

A pointer target counts only if it is 16-aligned (every Metrowerks function is; the Sony code is
8-aligned), and either builds a stack frame or follows a return with only padding between. Targets
of bounds-checked switch tables are skipped, since those are case labels.

`python tools/split_check.py` checks the result against the original:

| Region | Functions | Fall through | Branch out | Unused seeds |
|---|---:|---:|---:|---:|
| CW runtime | 46 | 1 | 0 | 0 |
| Alchemy | 7,566 | 0 | 0 | 0 |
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

## Alchemy translation units

Alchemy was not built one class per file. Its field-name strings show it: `_type` exists in
only 4 copies and `_flags` in 4, although dozens of classes have such fields, and Metrowerks
pools equal literals within one object while `mwldps2` never merges them across objects (checked
by linking two objects with the same literals, see `docs/game-engine.md` 8.2). One copy of `%d`
serves functions from `0x138320` to `0x1670B0`, one copy of `rb` serves `0x14E4F0` to `0x187140`.
The library was compiled as a few large files (most likely one per Alchemy library), and each
file has the same shape:

1. a **module-init function** guarded by a one-byte flag in `.sbss` (`lbu flag; bnez; flag = 1`,
   then calls to the file's class registrations). Its flag is the file's first `.sbss` item;
2. the classes, each as a block: constructor (stores the vtables), registration function (takes
   the class-name string and the class's `_Meta` in `.bss`), meta getters, field registration
   (takes `.data` arrays of field types, names, keys and sizes);
3. a **tail of deferred inline functions**: the out-of-line copies of inline virtual methods,
   above all a run of three-instruction `getMeta` copies, one per class whose vtable the file
   emits, each returning that class's `_Meta`. Metrowerks writes these after all other
   functions of a file. Weak copies the linker kept (`igRef<T>` destructors used by static
   objects) follow them.

A tail followed by a module-init function is a file boundary. `python tools/file_bounds.py
--markers` lists both markers; `--sections <cuts>` prints where each unit's part of each data
section starts (the "Per-unit data" table below). The "Unit" column is `config/main.yaml`.

| Unit (`alchemy/…`) | Text | Functions | Start evidence | End evidence | Confidence |
|---|---|---:|---|---|---|
| `alchemy_1027D0` | `0x1027D0`–`0x1169E0` | 798 | Module init `0x1027D0` (flag `0x46E800`, the first `.sbss` item); the file's class registrations (`func_00102990`, `func_00102BB0`, …) call it | Tail `0x114DF0`–`0x1165C0` (79 getters, `_Meta` `0x46EB08`–`0x46F290`), then the four destructors that `__sinit` #1 registers (`0x1165F0`–`0x116770`) and three more weak copies to `0x1169DF` | proven |
| `alchemy_1169E0` | `0x1169E0`–`0x18D5C0` | 2,792 | Module init `0x1169E0` (flag `0x46E810`); its first class `igVirtualCFuncMetaField` has the next `_Meta` (`0x46F360`) | Tail `0x18BE60`–`0x18D350` (184 getters, `_Meta` `0x46F360`–`0x4708F8`), then the destructor `0x18D540` that `__sinit` #3 registers | proven |
| `alchemy_18D5C0` | `0x18D5C0`–`0x1911B0` | 146 | Module init `0x18D5C0` (flag `0x46E9D0`) | Tail `0x190D70`–`0x191180` (14 getters) | proven |
| `alchemy_1911B0` | `0x1911B0`–`0x1C9820` | 1,178 | After the previous tail; 19 `IG_GFX_*` enum registrations (global functions, called from other files, so not part of the previous file's deferred tail), then module init `0x1918D0` (flag `0x46E9D8`) | Tail `0x1C9240`–`0x1C9810` (60 getters) | start: probable (the enum block could still close the previous file); end: proven |
| `alchemy_1C9820` | `0x1C9820`–`0x1DDC30` | 510 | After the previous tail; module init `0x1CF120` (flag `0x46EA60`) lies inside | Tail `0x1DD560`–`0x1DD8F0` (41 getters) | proven (one file or more: nothing splits it yet) |
| `alchemy_1DDC30` | `0x1DDC30`–`0x238790` | 1,634 | Module init `0x1DDC30` (flag `0x46EA64`) | Tail `0x2351F0`–`0x238550` (152 getters) | proven |
| `alchemy_238790` | `0x238790`–`0x23DC20` | 179 | Module init `0x238790` (flag `0x46EA88`) | Tail `0x23C790`–`0x23DBF0` (28 getters, two inline virtuals) | proven |
| `alchemy_23DC20` … `alchemy_261EF0` | `0x23DC20`–`0x262280` | 330 | | | **guesses**: no class tails, no module inits but one (`0x246520`, flag in `.bss`); the old address cuts stay |

Cross-checks that agree with every cut above:

- **`.sbss` order.** The files' `.sbss` items do not overlap and run in link order:
  `0x46E800`–`0x46E80C` | `0x46E810`–`0x46E9CC` | `0x46E9D0`–`0x46E9D4` | `0x46E9D8`–`0x46EA5C` |
  `0x46EA60` | `0x46EA64`–`0x46EA84` | `0x46EA88` | `0x46EA8C`–`0x46EA98`, each starting with the
  file's module-init flag.
- **`.rodata` order** (strings, switch tables): `0x425410`–`0x426358` | `0x426360`–`0x42F0FF` |
  `0x42F110`–`0x42F890` | `0x42F8F0`–`0x436A80` | `0x436BB0`–`0x437470` | `0x437480`–`0x43AB0C` |
  `0x43AB18`–`0x43AF18` | `0x43AF20`–. The only outliers are named objects used from another file.
- **Static initialisers** (below): `__sinit` #1 registers destructors at the end of the first file,
  #3 one at the end of the second, #4 uses `.rodata` of `alchemy_1911B0`, #5 `.rodata` of
  `alchemy_1C9820`, #6 `.bss` of `alchemy_1DDC30`. `__sinit` #2 owns only a static object at
  `0x46F348`–`0x46F358`, between the first two files' `.bss`: a file whose functions were all
  dead-stripped, so it has no text to cut.
- **Duplicate strings.** The 58 strings with more than one copy separate the same groups; the
  copies that sit inside one file (five copies of one message 0x30 bytes apart, in descending
  order) are inline or template instances, so `tools/file_bounds.py` ignores copies closer than
  0x100 bytes.

What did not work: the data of single functions. Only 1,130 of 7,552 Alchemy functions have a
string, switch table or `.data` array of their own, and inside a file everything is monotone, so
`tools/file_bounds.py`'s possible-cut test leaves thousands of possible cuts (2,687 with a
150-function window) and proves none by itself. Earlier lanes' "313 of 716 getter pairs run
backwards" was the `getMeta` tails and the parent-class getters (each class has a getter that
returns its parent's `_Meta`), not a reversed data order.

### Open questions

- `alchemy_1C9820` may hold more than one file: its module init is at `0x1CF120`, not at its
  start. Nothing splits it: one tail covers all its classes, its `.sbss` is the one flag, and
  no string has two copies inside it (none has inside any of the seven files).
- `0x23DC20`–`0x262280`: no tails, no `.sbss`-flag inits, few strings (the PS2 layer:
  `vfprintf`, VU1 entry names, `NTSC`, swap-buffer predicates). Its `.data` users overlap from
  `0x246400` to `0x261EF0`, so those four guessed units may be one file; its `.rodata` runs in
  order. Next step: its `.bss` order and its callers.

## Cuts inside the game (guesses)

`tools/unit_bounds.py` (the earlier, windowed test) found 3,111 possible cuts and 11
duplicate-copy pairs (at least 4 cuts) among 3,310 game functions, and no certain cut. The game
units are therefore **address cuts**: about every 64 functions, at a possible cut, never inside
an atom. Names are `<region>_<start vram>`. They are not files and will be re-cut; the
module-init and tail markers above apply only if the game's files have the same shape.

## Data

The data block `0x3EC6C0`–`0x46E800` and the bss are laid out section by section, and inside each
section the files follow the code's link order (CodeWarrior runtime, Alchemy, libpng, zlib, Sony
SDK, game):

| Section | Vram | Contents |
|---|---|---|
| `.data` | `0x3EC6C0`–`0x425180` | Alchemy from `0x3EC720` (field-registration arrays), libpng/zlib/SDK from about `0x3FC000`, game from about `0x40C000` |
| `.rodata` | `0x425180`–`0x45A300` | runtime (`std::exception` names), Alchemy `0x425410`–about `0x43B6C0`, libpng, zlib (`0x43CD70`…), SDK, game |
| `.init` | `0x45A300`–`0x45BBD0` | the 20 static initialisers (`__sinit_*`): code, inside the data block |
| `.ctor` | `0x45BBD0`–`0x45BC20` | the constructor table: 20 pointers into `.init` |
| `.vtables` | `0x45BC20`–`0x46E620` | runtime vtables (with typeinfo), then Alchemy's (typeinfo 0: built without RTTI), then the game's |
| (linker) | `0x46E620`–`0x46E680` | one table `{0x100000, 0…}`, passed to the runtime's second init call as an empty range |
| constant pool | `0x46E680`–`0x46E728` | `$gp`-addressed float and double constants, not in file order (some values twice) |
| `.sdata` | `0x46E780`–`0x46E800` | small initialised data, in file order |
| `.sbss` | `0x46E800`–`0x46EB00` | small bss, in file order (Alchemy `0x46E800`–`0x46EA98`) |
| `.bss` | `0x46EB00`–`0x50AB80` | runtime, Alchemy `0x46EB08`–about `0x47D000`, SDK, game from about `0x485000` |

The constructor table is walked by `func_001027A0` (runtime), which crt0 calls through the
Alchemy stub `func_00134C70`; `func_00100AC0` calls each entry, and `func_00100A90` registers a
static object's destructor. Entries 1 to 6 belong to Alchemy, 7 to 20 to the game.

### Per-unit data

Each of the seven Alchemy files has its own subsegments for `.data`, `.rodata`, `.vtables`
(`alchemy/<unit>_data`, `_rodata`, `_vtables`, all splat type `data`) and for `.sbss` and `.bss`
(`_sbss`, `_bss`). A cut sits at the first item only that file uses (by code reference; for
`.rodata` strings also through its `.data` arrays; for `.vtables` the constructors' references).
The cut minimises the items left on the wrong side, which are named objects used from another
file: at most 11 per cut in `.rodata` (the second file's), 5 in `.data`, 3 in `.vtables`, 15 in
`.bss`, none in `.sbss`.

| Unit | `.data` | `.rodata` | `.vtables` | `.sbss` | `.bss` |
|---|---|---|---|---|---|
| `alchemy_1027D0` | `0x3EC720` | `0x425410` | `0x45BC50` | `0x46E800` | `0x46EB08` |
| `alchemy_1169E0` | `0x3ED768` | `0x426360` | `0x45E2F0` | `0x46E810` | `0x46F360` |
| `alchemy_18D5C0` | `0x3F06F8` | `0x42F110` | `0x464720` | `0x46E9D0` | `0x470CD0` |
| `alchemy_1911B0` | `0x3F0B90` | `0x42F8B0` | `0x464E40` | `0x46E9D8` | `0x470F00` |
| `alchemy_1C9820` | `0x3F39D0` | `0x436AB0` | `0x4675A0` | `0x46EA60` | `0x472560` |
| `alchemy_1DDC30` | `0x3F3BC0` | `0x437480` | `0x468CE0` | `0x46EA64` | `0x4727B8` |
| `alchemy_238790` | `0x3F6950` | `0x43AB10` | `0x46D870` | `0x46EA88` | `0x474140` |
| (next piece) | `0x3F6C88` | `0x43AF20` | `0x46E230` (game) | `0x46EA8C` | `0x4742F0` |

The `.init` and `.ctor` block is cut per static initialiser, in constructor-table order:
`alchemy_1027D0` (`0x45A300`, entry `0x45BBD0`), the dead-stripped file (`init_45A440`,
`ctor_45BBD4`), `alchemy_1169E0` (`0x45A480`, `0x45BBD8`), `alchemy_1911B0` (`0x45A500`,
`0x45BBDC`), `alchemy_1C9820` (`0x45AF70`, `0x45BBE0`), `alchemy_1DDC30` (`0x45B370`,
`0x45BBE4`), then the game's (`init_45B6E0`, `ctor_45BBE8`) and the runtime's first vtables
(`data_45BC20`). In front of every Alchemy piece sits an empty piece of the C unit's own
section, where its C object will supply that section (`docs/building.md` "C++ sections").

`bss_46F348` (`0x46F348`–`0x46F360`) is the static object of the file behind the second static
initialiser, whose code was dead-stripped. libpng's and zlib's data have their own pieces
(zlib1). The generic pieces (`data`, `data_3F6C88`, `data_3FE1E4`, `data_43AF20`, `data_43DB24`, `data_45BC20`,
`data_46E230`, `bss_46EA8C`, `bss_4742F0`) hold the rest: the runtime's, the SDK's and the
game's data, the last Alchemy region's, the constant pool and `.sdata` (the game's `.init` and `.ctor` have pieces of their own). Within each file the vtables run in reverse order of their
classes' code (the last file: the vtable at `0x46E1D0` is `0x2387B0`'s, the one at `0x46DC90`
`0x23A350`'s), as in the test build.

All pieces are splat type `data` (or `bss`) so the linker script keeps them in address order:
splat groups subsegments by `section_order`, and a `rodata` piece would move ahead of the
later `data` pieces. A matched C unit's sections do not need typed pieces of their own: the
empty pieces in front of its assembly pieces name the C object's sections with splat's
`linker_section` and keep the address order (`docs/building.md` "C++ sections").