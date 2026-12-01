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
| CodeWarrior C++ runtime | `0x100000`–`0x1027D0` | `cw/runtime` (`0x100000`–`0x102790`, 43 functions, exceptions on), `cw/runtime2` (`0x102790`–`0x1027D0`, 2 functions, exceptions off) | C, `INCLUDE_ASM` (cwrt1, cwrt2) | Start of the image. The end is the switch of idioms (`paddub` moves and `sq` saves stop, `daddu` moves start, `docs/compiler-id.md`) and the first Alchemy file's module init at `0x1027D0` ("Alchemy translation units"). The cut at `0x102790` (cwrt2): `0x100990`-`0x100A20` keep a frame around their last call and `__dl__FPv` has an exception-specification landing pad, which only `-Cpp_exceptions on` gives, while `0x102790` and `0x1027A0` end in tail jumps, which only exceptions off gives. No function between `0x100A20` and `0x102790` tells the settings apart (no other call sits in tail position), so the first file may hold more than one source file. With exceptions on the compiler adds a 12-byte `.exceptix` entry for each function with a frame; the image has none (the runtime's exception index range is empty: `func_00102450` and `func_001027A0` pass `0x46E620` as both its start and its end), and `linker/main.ld` drops `.exceptix` (`/DISCARD/`), so the image stays byte-identical. |
| Intrinsic Alchemy v3.0 | `0x1027D0`–`0x262280` | `alchemy/alchemy_XXXXXX` (13 units, 7,567 functions) | C, `INCLUDE_ASM` | Idiom switch at both ends; the libpng strings start at `0x262280`. Seven units are Alchemy's real files; the last 330 functions keep address cuts ("Alchemy translation units"). |
| libpng 1.0.8 | `0x262280`–`0x2753A0` | `lib/libpng` (126) | asm | **Proven** end: zlib's first unit (adler32) starts at `0x2753A0` (`docs/compiler-id.md`, unit layout matched). |
| zlib 1.1.3 | `0x2753A0`–`0x278E10` | `lib/zlib` (23) | asm | **Proven**: compiler-id matched all 23 located functions and the unit order adler32, crc32, deflate, infblock, infcodes, inffast, inflate, inftrees, infutil, zutil. The per-file cuts inside are known from that work and belong to the zlib import lane. |
| after zlib | `0x278E10`–`0x2790B8` | `lib/after_zlib` (15 small functions, 576 bytes) | asm | Past zutil and before the Sony crt0; not identified. Same idioms as the block (guess: Alchemy or libpng glue). |
| Sony SDK 2.7 + newlib | `0x2790B8`–`0x2A7270` | `sdk/sdk` (873) | asm | Starts at the ELF entry point (crt0). ee-gcc idioms (`sd` saves, 8-aligned functions) end at `0x2A7270`. Kept in assembly by owner decision. |
| Game code | `0x2A7270`–`0x3D8748` | `game/game_XXXXXX` (54 units, 3,310 functions) | C, `INCLUDE_ASM` (15 units), asm | `paddub`/`sq` idioms of the game's compiler; the text ends at `0x3D8748` (zero padding to the VU1 block). Internal cuts: twelve from evidence, the rest guesses ("Game translation units"). |
| Alchemy VU1 microcode | `0x3D8748`–`0x3EC6C0` | `vu1/microcode` | data | Starts after the text's zero padding at `0x3D8780`; its size (`0x13F40`) equals the `vu1_end_UCODE_END` offset in Alchemy's own VU1 entry table. 150 entry points are labelled from that table (`tools/vu1_symbols.py`). |
| Data | `0x3EC6C0`–`0x46E800` | `data`, `data_*`, `alchemy/*_data` … | data | Section layout known; the seven Alchemy files' parts are cut out (see "Data"). |
| bss | `0x46E800`–`0x50AB80` | `alchemy/*_sbss`, `alchemy/*_bss`, `bss_*` (noload) | bss | From the program header (`memsz`); cut like the data. |
| ELF tail | file `0x36E880`–end | `elf_tail` | binary blob | Section-name table, `.comment`, `.reginfo` and section headers. |

### Sony SDK

The `sdk/sdk` unit holds these libraries in link order (log: sdknames1). The banners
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
(addresses only), which brings the count to 11,961:

- pointer targets in the data area (vtables, handler tables): 4,521, of which about 90 were
  merged into a neighbour before (most after a `jr $reg` tail call or a dispatch through a
  function-pointer table, for example `0x2B8350`, the first handler behind `0x2B8320`);
- frame-building code right after a `jr $reg` tail call: 57;
- every code pointer in the `.vtables` section, even where it follows a `jr $reg` tail call with
  no padding: 14 more, all three-instruction virtual-call thunks (`0x1C0050` was the first found);
- code addresses the code builds with `lui`/`addiu` (`code_ref`), function pointers stored at run
  time: 3 new, the field invariance callbacks `0x114250`, `0x114F40` and `0x115030`
  (`_cachedUnitID = _unitID`), which field setups store at field + 0x30 and which follow a
  `jr $t9` tail call. The other 1,650 such targets were already starts. Data pointers into code
  that fail the tests below were checked by hand (splits1): constants and floats, no starts.

A pointer target counts only if it is 16-aligned (every Metrowerks function is; the Sony code is
8-aligned), and either builds a stack frame or follows a return with only padding between. Targets
of bounds-checked switch tables are skipped, since those are case labels.

`python tools/split_check.py` checks the result against the original:

| Region | Functions | Fall through | Branch out | Unused seeds |
|---|---:|---:|---:|---:|
| CW runtime | 45 | 1 | 0 | 0 |
| Alchemy | 7,570 | 0 | 0 | 0 |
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
| `alchemy_1169E0` | `0x1169E0`–`0x18D5C0` | 2,792 | Module init `0x1169E0` (flag `0x46E810`); its first class `igVirtualCFuncMetaField` has the next `_Meta` (`0x46F360`) | Tail `0x18BE60`–`0x18D350` (184 getters, `_Meta` `0x46F360`–`0x4708F8`), then the destructor `0x18D540` that `__sinit` #3 registers | proven; one file, no cut inside ("Open questions"); log: units5 |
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

- `alchemy_1169E0` is one file (2026-11-07; `python tools/unit_ties.py 1169E0 18D5C0`; log: units5).
  It has one module init: 124 of its 141 class registrations call `0x1169E0` first, and the
  other 17 (the meta-field classes, `igMetaObject`, `igMemoryPool`, `__internalObjectList`) call
  the meta registration `0x15E830` directly, so the "about a dozen module inits" an earlier
  survey reported are not there. All registrations sit in one block, `0x116B00`–`0x133DC0` in
  reverse alphabetical class order, and the class code follows in about alphabetical order.
  The tests that rule out a cut:
  - Literals: 78 string copies are each used by two or more functions of the unit and by none
    outside it. Every cut position from `0x116EF0` to `0x189B90` lies between two users of at
    least one of them (at least four from `0x1182C0` to `0x187390`).
  - Section order covers the two stretches no literal ties. If a cut started a later file,
    every item only the code after it uses would lie above every item only the code before
    it uses. That fails at every position from `0x189F30` to `0x18CAD0`. The vtable at
    `0x45E430` has all four of its own slots there (`0x18AC40`, `0x18AD10`, `0x18AD20`,
    `0x18ADF0`; its other 28 are inherited from `0x185990`–`0x186A50`), and it lies below
    164 vtables only earlier code uses. At `0x116EF0` it fails on 17 vtables. The only
    positions that pass are `0x116A30`, which would leave the module init as a file by
    itself, and those inside the tail from `0x18CAE0` on. The getters there and the getters
    before them are mixed in the unit's vtables (`0x45E2F0`–`0x464720`), so one object
    emitted both.
  - The tail's deferred copies use the body's statics: `0x18C630`/`0x18C640` read `.sbss`
    `0x46E9C4`, which `0x183100` also uses, and `0x18C4F0` reads `.bss` `0x470C78`, which
    `0x187EB0` uses.
  - The unit has one static initialiser (`__sinit` #3). It sets the constants at `0x42B270`/
    `0x42B278`, which the code uses from `0x133F20` on, and it builds the object at
    `0x470CC8` (constructor `0x18AC00`, destructor `0x18AC40`, in the `0x189F30` stretch) and
    the one at `0x470A80` (destructor `0x18D540`).
  - Template members: all 43 are in the final tail (`0x18C8E0`, `0x18D160`–`0x18D510`). The
    17 getMeta-shaped functions in the body stand alone (`getMeta__8igObjectFv` `0x13B7B0`,
    `getMeta__9igContextFv` `0x13A050`, …), each with its class's code, and none is followed
    by a module init.

  The literal test only works where a unit reuses strings. Over `alchemy_1027D0` and
  `alchemy_1C9820` it finds 2 and 1 tying copies, so it settles nothing there.
- `alchemy_1C9820` may hold more than one file: its module init is at `0x1CF120`, not at its
  start. Nothing splits it: one tail covers all its classes, its `.sbss` is the one flag, and
  no string has two copies inside it (none has inside any of the seven files).
  The two `5e-07f` copies in the `$gp` pool do not split it either (log: units5; 2026-11-08; no cut
  made). Their users interleave: `0x46E6A4` serves `0x1D4890`–`0x1D62A0`, `0x1D7600` and
  `0x1DC690`, `0x46E714` serves `0x1D6A40` and `0x1DA530`, so one file per copy would need four
  boundaries between `0x1D62A0` and `0x1DC690`. Each copy also serves another file (`0x111640` in
  `alchemy_1027D0`, `0x2209F0` in `alchemy_1DDC30`). The pool was built by the linker, which
  shares entries between files, and a value that appears twice there says nothing about where a
  file ends (`docs/game-engine.md` 8.2). `tools/file_bounds.py` now leaves the pool out by name
  (its copies, all closer than 0x100, never counted). Over all of Alchemy it finds no
  certain cut (2,704 possible, 79 duplicate-literal pairs that need at least 6 cuts).
  `func_001D6A40` was matched without a cut: `tools/cc.py` now gives a literal one section per
  pool copy its loads name.
- `0x23DC20`–`0x262280`: no tails, no `.sbss`-flag inits, few strings (the PS2 layer:
  `vfprintf`, VU1 entry names, `NTSC`, swap-buffer predicates). Its `.data` users overlap from
  `0x246400` to `0x261EF0`, so those four guessed units may be one file; its `.rodata` runs in
  order. Next step: its `.bss` order and its callers.

## Game translation units

The game code is cut into 54 units. Thirteen cuts rest on evidence (table below); the other units
keep the address cuts of the first split (about every 64 functions, at a possible cut) and are
not files. `python tools/file_bounds.py --game` prints the evidence: the static initialisers,
the uncalled functions, the game vtables with their constructors, and the script dispatchers.

The game's part of each section starts after the SDK's last item (`.data` `0x401F94`,
`.rodata` `0x440A20`, `.bss` `0x486440`); its vtables start at `0x46E230`, its `.sbss` at
`0x46EA9C`. What marks a file in the game:

- **Static initialisers.** Entries 7 to 20 of the constructor table belong to 14 game files,
  in link order; a file has at most one. Their static objects sit in their files' `.bss`, in the
  same order: `0x486538` (#7), `0x4869C0` (#8), `0x49BF88` (#10), `0x4FE038` (#11), `0x4FE0A0`
  (#12), `0x4FE880` (#13), `0x4FEA20` (#15), `0x503290` (#16), `0x503358` (#17), `0x5033B0`
  (#18), `0x505386` (#19), `0x50A410` (#20); #9 and #14 are empty (`jr ra`).
- **Functions that only an initialiser references**: the destructor thunk of a static array
  and out-of-line copies of inline constructors and destructors. Metrowerks writes them after
  the file's other functions, like Alchemy's getMeta tails, so each one ends its file.
- **Module files.** `app_register_modules` calls `0x340C20` and `0x3D4F40` and nothing else. Each one
  calls its file's class registrations and is followed by a flag-guarded module init whose flag
  is in `.sbss` (`0x340C60`, flag `0x46EA9C`; `0x3D4F70`, flag `0x46EAA4`). This is Alchemy's file
  shape, with the register function first. The two files' vtables, `_Meta` objects and flags
  form clean blocks in every section.
- **Inline virtual copies.** A function referenced only from vtables is an inline virtual
  (getMeta and the like). The linker keeps one copy, at the end of the file that emitted it.

| Cut | Units | Evidence | Confidence |
|---|---|---|---|
| `0x2A7270` | start of `game_2A7270` | first function after the Sony SDK | proven |
| `0x2AB7A0` | `game_2A7270` / `game_2AB7A0` (was `0x2AB710`) | #7's file ends with `0x2AB710`, the destructor of its static object `0x486550`, referenced only by `__sinit` #7; the class is constructed inline in the initialiser, so the destructor is a deferred inline. #7's statics end at `0x4869A8`, #8's start at `0x4869C0`; `0x2AB7A0`–`0x2AC000` have no data of their own | probable; `0x2A7270`–`0x2AB7A0` may hold more than one file |
| `0x2AFC10` | `game_2AB7A0` / `game_2AFC10` (new) | #8's file ends with `0x2AFB60` (the destructor thunk of its static array `0x4869D0`), the element's inline destructor `0x2AFB80` and constructor `0x2AFC00`, referenced only by `__sinit` #8 and the thunk. `0x2AFC10` is a regular function (called from `0x322AF0`). The array (the memory files) is used only by `0x2AC070`, `0x2AC200` and `0x2AC2E0` and the thunk, so #8's file holds `0x2AC070`–`0x2AFC00` and the first split's cut `0x2AF500` was no boundary: it is removed (units3), and the fader (`0x2AF270`–`0x2AF500`) stays with the stage | proven |
| `0x30A050` | `game_300F70` / `game_30A050` (was `0x309F50` and unit `game_309F50`; moved first to `0x30A030`, then to `0x30A050` and renamed the unit); log: small1, small2 | `0x309F50` is `height + battle_obj_top(obj)` with `battle_obj_top` (`0x309DE0`) inlined, as its twin `0x309E70` inlines `0x309D50`; MWCC inlines only a callee defined earlier in the same file, so `0x309F50` ends that file or follows it in it. The callback `0x30A030` is referenced only by `game_300F70` code (`0x3061A0`, `0x309BE0`, `0x309C80`) and has no data, so it ends that file too | probable |
| `0x317E20` | `game_312140` / `game_317E20` (replaces `0x318890`) | #11's statics (`0x4FE038`–`0x4FE09C`) are used by `0x312150` and `0x312240`, #12's (`0x4FE0B0`) by `0x317E20`, `0x317E90` and `0x317FB0`, so a file boundary lies between them. The const table `0x4418E8` (file-local in C++) ties `0x3147C0`, `0x3175F0` and `0x317860` together, which leaves `0x317890`, `0x317B10`, `0x317CB0` or `0x317E20`; the cut takes the first user of #12's object. The game-flag functions `0x3187D0`–`0x318DA0` share the mask table `0x441978`; the old cut `0x318890` split them | boundary proven to within four functions; exact cut probable |
| `0x32E630` | `game_32B1C0` / `game_32E630` (new; `0x3315E0` removed) | #15's file ends with the destructor thunk `0x32E550` and the inline destructor `0x32E5B0`, both referenced only by `__sinit` #15, and `0x32E600`, called only by `0x32E5B0` and an exact copy of `0x2D7840`, which follows the class's constructor `0x2D7760` in another file. The removed cut split a class group: the vtables `0x46E230`, `0x46E270` and `0x46E2B0` (constructors `0x331C80`, `0x331340`, `0x32EB50`) run in reverse order of their code, as within one file, and the cut separated `0x331570` from the rest of its class | proven |
| `0x340C20` | `game_33D360` / `game_340C20` (new) | module file: register function called from `0x2A76A0`. It is preceded by `0x340610`–`0x340C10`, inline virtuals of its classes (vtables `0x46E2F0`, `0x46E380`) with two copies of one string 0x20 apart (`0x459190`, `0x4591B0`): the previous file's kept copies | proven |
| `0x341B00` | `game_340C20` / `game_341B00` (was `0x341A10`) | the module file ends with `0x341A10` (inline virtual, vtable `0x46E400`), `0x341A20` and `0x341AA0` (they use the file's static `0x503368`, #17); `0x341B00` is called from other files (`0x2CC570`, `0x2D9240`, `0x306430` and more) | proven |
| `0x35A5E0` | `game_35A270` / `game_35A5E0` (new) | the script-command table `0x417200` (used only by the dispatcher `0x37B090`) points, in address order, to a run of handlers from `0x343AF0` that ends with `0x35A270`–`0x35A5D0` (two text boxes drawn through `0x349E60`, like the handlers from `0x34A070`, and six that return 1). From `0x35A5E0` no function is in a table: it recreates the board `0x5033A0` (constructor `0x35A690` called only from it, deleting destructor `0x35AB40`), every later function of the unit uses the board, and its `.bss` (`0x50339C`, used only by `0x35B070`, then `0x5033A0`, `0x5033A8`) follows the handlers' last item (`0x503398`). The handlers' own `.data` ends at `0x416D38` (`0x358AF0`), the board's starts by `0x417050` | probable |
| `0x36EB00` | `game_36DCC0` / `game_36EB00` (new) | #18's file ends with the inline constructor `0x36EAF0` of its static array `0x5033B0`, referenced only by `__sinit` #18 | proven |
| `0x3BC880` | `game_3B8680` / `game_3BC880` (units3's `0x3C1000`, units4) | the battle-AI file. Its core: the handler tables `0x424BD0` and `0x424CD0` (`.data`) are referenced only by `0x3C1000`, and their 128 entries are the 64 pairs `0x3C12F0`–`0x3C39C0`, which nothing else references (units3 joined the old cuts `0x3C1330` and `0x3C2C10`, which split the group). From `0x3BC880` every function is called only by functions of `0x3BC880`–`0x3D3290` or by the AI script handlers `0x2E4D10`, `0x2E6610` (and `0x2E6A30`, `0x2E71B0`–`0x2E7580`); the one exception, `0x3CB120`, is also called by `0x32E100` and `0x3B8290`. `0x3BC880` is the first user of the AI state `0x5097B0`. Before it, `0x3BC390` (called from `0x361BA0`) with its helpers `0x3BBD10` and `0x3BC060`, called only by it, and the text-token readers `0x3BC7C0`, `0x3BC850` (called from `0x3613E0`) serve the code at `0x3613E0`–`0x361BA0`. The data edges agree: `.data` `0x424BB0`–`0x424BB4` (`0x3BBD10`, `0x3BC060`) before the AI's from `0x424BB8`; `.bss` `0x509780`–`0x5097A8` (`0x3BB040`–`0x3BBC50`) before `0x5097B0`; `.rodata` `0x459BD0` (`0x3BABE0`) before the AI's switch tables from `0x459BE0` (`0x3BEF40`, `0x3BFC60`, `0x3C7610`, `0x3C7A90`, in code order). `0x3BC390`–`0x3BC850` have no data, so the data alone leaves the cut anywhere from `0x3BC390` to `0x3BC880` | probable (the callers pick `0x3BC880`) |
| `0x3D3290` | `game_3BC880` / `game_3D3290` (was `0x3C4080`, units4) | the battle AI ends with `0x3D2CD0`, called only by `0x3C8560` and `0x3CDF50`; `0x3D3290` starts the memory-card manager (loads the card modules, called from `0x2B6B30`; its other functions are called from each other, `0x2F4250` and `0x2F53E0`). Every section has its edge here: `.data` `0x424E00` (`0x3CC6A0`, the AI's last item) / `0x424E10` (`0x3D3FC0`); `.rodata` `0x459C90` (`0x3C7A90`'s switch table) / `0x459CE0` (`0x3D3290`'s module paths); `.bss` `0x509920` (`0x3CDF50`) / `0x509930` (the save image). The old cut `0x3C4080` was a first-split address cut inside the AI | proven |
| `0x3D4F40` | `game_3D3290` / `game_3D4F40` (was `0x3D5050`) | module file: register function called from `0x2A76A0`, then module init `0x3D4F70` | proven |
| `0x3D6B00` | `game_3D4F40` / `game_3D6B00` (new) | the module file's tail: inline virtuals `0x3D5DC0`–`0x3D5F30`, then `0x3D69C0`/`0x3D69D0`, which only `0x3D5E40`'s code reaches. `0x3D6B00` is called from other files, and the next items in `.bss` (from `0x50AAD0`) belong to the functions after it | probable |

`game_340C20` and `game_3D4F40` have their own data pieces (`game/<unit>_data`, `_rodata`,
`_vtables`, `_sbss`, `_bss`, all splat type `data` or `bss` like Alchemy's). Each piece starts
at the first item that only the unit uses, and the next generic piece starts at the next
unit's first item:

| Unit | `.data` | `.rodata` | `.vtables` | `.sbss` | `.bss` |
|---|---|---|---|---|---|
| `game_340C20` | `0x416B10` | `0x4591D0` | `0x46E2F0` | `0x46EA9C` | `0x503300` |
| (next piece) | `data_416C18` | `data_459290` | (`game_3D4F40`) | (`game_3D4F40`) | `bss_503370` |
| `game_3D4F40` | `0x424E98` | `0x459F20` | `0x46E480` | `0x46EAA4` | `0x50A9E0` |
| (next piece) | `data_425180` | `data_45A2C8` | `data_46E620` | `bss_46EB00` | `bss_50AAD0` |

The `_Meta` objects `0x5032E8`–`0x5032F8`, used only by the inline copies before `0x340C20`,
stay in the generic piece.

### Probable boundaries not cut yet

- The script-command handlers of table `0x417200` (`0x343AF0`–`0x35A5D0`, about 160 in table
  order with a few helpers such as `0x349E60`) look like one file that the address cuts `0x34A070`,
  `0x353BD0` and `0x35A270` split; the handlers of the table `0x4163C0` (`0x341DC0`–`0x343610`)
  come just before them. `game_35A270` (`0x35A270`–`0x35A5D0`) is the run's tail. The run's start is not
  pinned (`0x343AF0` or the earlier table's `0x341DC0`), so the units were not joined.
- The battle-AI file was cut (units4) at `0x3BC880`–`0x3D3290` (table above). Its start is
  probable only: `0x3BC7C0` and `0x3BC850` have no data and no caller inside either file, so
  they could still be the AI file's first functions. The AI's element tables
  `0x424BB8`/`0x424BC0` (used by `0x3C1CE0`, `0x3C31E0`, `0x3C6F30`, `0x3CD7E0`) do not decide
  it: they have a twin at `0x416CB0` (used by `0x34D4D0` and `0x37F3A0`, on both sides of the
  proven cut `0x36EB00`).

- A class file `0x32E630`–`0x33C380`: the three vtables above, and a tail of helpers
  (`0x33C050`–`0x33C370`) called only from the class code, with `0x33C370` reached only from
  vtables. `0x33C380` is called from three functions elsewhere (`0x2A96B0`, `0x2F2710`, `0x2FBF30`). Cutting there would move the start of
  the C unit `game_337FF0` (`0x337FF0`) into it, so it waits for stronger evidence.
- `__sinit` #10's file holds `0x303B00`–`0x3041B0` and, by its `.bss` block, probably
  `0x2FDDB0`; #16's lies about `0x3360C0`–`0x33FAA0`; #19's static (`0x505386`) is used by `0x3796B0`–`0x37AA10`;
  #20's by `0x3D3FC0`.
- #13's objects (`0x4FE880`, `0x4FE8C0`) and one 6-byte string are used by inline code in four
  files: `0x2AF410`, `0x2DB680`, `0x382A80`/`0x383EE0` and `0x3B5C10`, with string copies at
  `0x440BF8`, `0x4410C8`, `0x4595F0` and `0x459BB8`. These are four different files.

### What did not work

- **Script dispatchers.** 42 functions `return table[i]()` (`--game` lists them), each followed
  by the handlers of its table, look like file starts. They are not, at least not by
  themselves: tables nest (`0x2D2A80`'s covers `0x2D57C0`'s module), and `.bss` order runs
  backwards across many of them (`0x2D57C0`, `0x2DDAA0`, `0x2F2AA0`).
- **Data order.** The game's `.bss` mixes file statics with many externs (large arrays from
  `0x487FFF`, globals at `0x48FD40`–`0x48FFxx` used by hundreds of functions). The possible-cut
  test on symbolic references leaves 177 atoms when an item's users may lie up to 20 functions
  apart, and none with 400. Inside the files that are known, `.bss` follows the code in order,
  so order alone proves no cut.
- **Alignment.** Every game function is 16-aligned.
- **Float literals.** The game builds its float constants in registers (`lui`/`mtc1`), so it has
  no per-file pools to compare.
- **Strings.** The game code references 200 strings; six of them have copies far apart (above
  and in "Probable boundaries").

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