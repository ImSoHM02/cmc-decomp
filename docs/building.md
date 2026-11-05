# Building

The build rebuilds `SLUS_209.40`, the game's main executable (USA, SHA-1
`7e40ec73e5d6c3f7712c144f50c2f37a44166cce`), byte for byte, and checks it. It runs natively on
Windows; the Metrowerks compilers run without wibo or Wine once their licence DLL is replaced
with the stub that `tools/download_tools.py` installs.

## You need

- Python 3.12 or later (3.12 is what the tools were tested with).
- Your own copy of the game: a `.zso` or `.iso` of *Yu-Gi-Oh! Capsule Monster Coliseum*
  (USA, SLUS-20940). Nothing from the game is in this repository.
- About 400 MB of disk for the tools, the split and the build.

## First setup

From the repository root:

```
python tools/download_tools.py
python tools/extract.py "path/to/Yu-Gi-Oh! Capsule Monster Coliseum (USA).zso"
python configure.py
build/tools-shared/venv/Scripts/ninja.exe
```

1. `tools/download_tools.py` puts everything in `build/tools-shared/` (gitignored) and checks
   each archive's SHA-256: a venv with splat64 0.50.1 and ninja, binutils-mips-ps2-decompals
   v0.10, objdiff-cli 3.8.3, mwccgap (a pinned commit of `mkst/mwccgap`) and decomp.me's MWCC PS2
   builds up to 3.0.1b103, each with the licence stub. Builds after the game's link date
   (3.0.1b119 and the 2005 builds) are left out: the 2005 ones load the real FlexLM 8 DLL and open
   a licence dialog. `--cache DIR` (repeatable) reuses archives you already have.
2. `tools/extract.py` reads `SLUS_209.40` straight out of the disc image (ISO 9660, plain or
   LZ4 ZISO), writes it to `orig/` and checks its SHA-1. It writes nothing next to the image.
3. `configure.py` splits the executable with splat into `asm/` (about a minute, only when the
   split is missing or its inputs changed; `--split` forces it) and writes `build.ninja` and
   `objdiff.json`.
4. `ninja` assembles, compiles, links, checks and writes the progress report. A full build from
   a fresh split takes about 40 seconds.

A successful build ends with:

```
OK: build/SLUS_209.40 is byte-identical to the original (SHA-1 7e40ec73e5d6c3f7712c144f50c2f37a44166cce)
```

## What the build does

- **Split.** `config/main.yaml` is the splat config (`platform: ps2`, `compiler: MWCCPS2` set
  by hand). Function starts that splat cannot find by itself come from
  `config/functions_seed.txt` (`tools/find_functions.py`) and the VU1 microcode's entry points
  from `config/vu1_symbols.txt` (`tools/vu1_symbols.py`); both are generated from the original
  and hold addresses and names only. `docs/units.md` lists the units and the evidence for each
  cut.
- **Assembly units** (`asm` in the yaml: the CodeWarrior runtime, libpng, zlib, the Sony SDK
  and the game code) assemble with GNU as from `asm/`.
- **C units** (`c` in the yaml: Alchemy in 13 units, zlib, libpng and the game units being decompiled) compile from `src/` with `tools/cc.py`, which
  runs mwccgap: every `INCLUDE_ASM` line becomes the original function, assembled from
  `asm/nonmatchings/`. After the split, `tools/fix_asm.py` writes VU0 macro instructions there
  as `.word`, which mwccgap cannot assemble otherwise.
- **Compilers.** `configure.py` (`REGION_COMPILERS`) picks the compiler build and flags by
  region: MWCC PS2 `3.0b38-030307` with `-O4,p -sdatathreshold 0` for Alchemy (`-lang c++`),
  libpng and zlib (`-lang c`), as `docs/compiler-id.md` found. The game and the runtime were
  built with a build that is not public; they use the reconstructed compiler `2.3-991202-ra_sd`
  (2.3-991202 plus the `ra_sd` patch, made by `tools/download_tools.py` with
  `tools/mwcc_patch/patch.py`) with `-O4,p -sdatathreshold 0 -lang c++ -Cpp_exceptions off`, one
  build for the whole region. Functions there that keep their `func_XXXXXXXX` name are
  `extern "C"`. A file that needs other flags (some Alchemy files use a nonzero
  `-sdatathreshold`; a plain C game file may use `-lang c`) gets a line in `config/cflags.txt`:
  `src/alchemy/alchemy_1027D0.c  3.0b38-030307  -O4,p -sdatathreshold 8 -lang c++`.
- **Function padding and alignment.** Metrowerks puts each function and each data object in its
  own section (16-aligned functions in 3.x, 4-aligned in 2.3-991202). The `main` segment has `subalign: null`, so the linker keeps every input
  section's own alignment (the assembly units are 4-aligned and laid out byte for byte).
  `tools/cc.py` also pads every function's section to 16 bytes with zeros, whatever the build, which is exactly the
  nop padding the original has before every Metrowerks function.
- **Dead-stripping (imported libraries).** zlib and libpng are compiled whole. The original
  linker dropped every function and data object nothing referenced; for files under
  `src/zlib/` and `src/libpng/`, `tools/cc.py` keeps the sections that define a name listed in
  `config/symbol_addrs.txt`, plus everything they reference, and renames the rest `.dead`, which
  the linker script discards. It also raises data sections below 8-byte alignment to 8, as the
  original linker placed them. A function that exists in the original but is missing from
  `symbol_addrs.txt` is reported by the link as "defined in discarded section".
- **Link.** GNU ld links from splat's script (`linker/main.ld`), then `objcopy -O binary` writes
  the file. The ELF header (`0x0`–`0x80`) and the section-header tail (`0x36E880`–end) are kept as
  binary blobs in the link, so the raw output is the whole executable. This is the one post-link
  step, and it is the reason the merged, unnamed load section needs no ELF rewriting: the
  output never goes through a linker-written ELF header.
- **Check.** `tools/link.py` deletes the marker `build/SLUS_209.40.ok` and the old output
  before it links, and `tools/check.py` deletes the marker again, hashes the freshly linked
  file and writes the marker only on a match. On a mismatch it prints the first differing
  offset.
- **Progress.** `tools/progress.py` runs `objdiff-cli report generate` over `objdiff.json`
  and writes the README's progress section and `progress/*.svg` from that report alone.
  Commit them after a merge when they change; resolve conflicts in them by rebuilding.

## Targets

| Command | What it does |
|---|---|
| `ninja` | Build, check, progress report |
| `ninja build/SLUS_209.40.ok` | Build and check only |
| `ninja progress` | Progress report (needs a passing check) |
| `python configure.py --split` | Split again (after editing `config/*.txt` or the yaml) |
| `python tools/split_check.py` | Report split problems: fallthroughs, branches leaving a function, unused seeds |
| `python tools/unit_bounds.py --region game --list` | Data-reference evidence for file boundaries |

## objdiff

`objdiff.json` has one unit per split unit. For a C unit the target object is the unit's
original functions assembled together (`tools/expected.py`, in `build/expected/`) and the base
object is the C file compiled on its own with `NON_MATCHING` defined, so `INCLUDE_ASM`
functions are absent and count as not matched (`build/objdiff/src/`). Assembly units have a
target and no base. Open the project folder in the objdiff GUI, or run
`build/tools-shared/objdiff-cli.exe diff -p . -u alchemy/alchemy_1027D0 <function>`.

## Decompiling a function (outline)

1. Find the unit in `src/` that holds the function's `INCLUDE_ASM` line.
2. Replace that line with the C. `ninja` must still print the OK line. Alchemy units compile
   as C++, so until a function gets its real (mangled) name, keep the `func_XXXXXXXX` symbol
   with `extern "C"`. This was tried once on `func_001D0010` (a three-instruction getter): the
   build stayed byte-identical and the report counted it as linked.
3. A function that matches alone but cannot go into the build yet stays as
   `#ifdef NON_MATCHING` C followed by `#else INCLUDE_ASM(...) #endif`; the progress report
   counts it as matched one by one, not linked.

To turn an assembly unit into C, change its type from `asm` to `c` in `config/main.yaml` and run
`python configure.py --split`: splat writes `src/<unit>.c` with an `INCLUDE_ASM` line per
function (it never overwrites an existing C file).

## Lanes

A lane works in its own git worktree. From the worktree's root:

```
bash tools/lane/setup.sh LANE BASE
```

checks that HEAD contains the commit `BASE`, hard-links `orig/SLUS_209.40` from the main
checkout (it copies the file and says so if the link fails), copies `binutils`, `mwccgap`,
`mwcps2` and `objdiff-cli.exe` from the main checkout's `build/tools-shared/`, creates the
venv, splits, builds, and saves the objdiff report as `build/LANE/report_start.json`. It
takes two to three minutes, most of it the split, and ends with `SETUP OK`. It refuses to
run in the main checkout, which needs `tools/download_tools.py` and `tools/extract.py`
first.

`bash build/LANE/gates.sh` runs `tools/lane/gates.sh LANE`:

1. deletes `build/SLUS_209.40` and its marker, builds them again and requires the OK line;
2. builds the objdiff objects and writes `build/LANE/report.json` (it does not run the
   progress target, so `README.md` and `progress/` stay untouched);
3. runs every `tools/*_check.py` that takes `--no-detail`, with that flag. Scripts without
   it, such as `split_check.py`, are reports and are skipped;
4. runs `tools/score.py build/LANE/report_start.json build/LANE/report.json`, which pairs
   functions by unit and address, lists those that got better or worse, and fails on any
   regression.

It ends with a `GATES LANE: ...` summary line and `EXIT <code>`; the build's log is
`build/LANE/gates.log`. `gates.sh LANE --baseline` saves a new `report_start.json`.

Shared inputs in the main checkout's `build/tools-shared/` (gitignored, regenerated from
the split):

- `m2c/<unit>/<function>.c`: m2c drafts from `python tools/m2c_drafts.py` (m2c at a
  pinned commit, installed into `m2c-src/` on first use). A function m2c could not
  handle has a one-line `<function>.txt` instead; `m2c/summary.tsv` lists the status of
  each. Drafts are a starting point: in a function without a switch, `jr $reg` was
  drafted as a call followed by a return.
- `twins.tsv` from `python tools/twins.py`: functions with an identical body, exact and
  with relocation fields masked (jump targets, `%hi`/`%lo`/`%gp_rel` immediates, branches
  leaving the function). Matching one member of a group gives the others' C up to the
  symbols they use.

## Troubleshooting

- `orig/SLUS_209.40 is missing`: run `tools/extract.py` on your disc image.
- `tools are missing`: run `tools/download_tools.py`.
- A `FAIL:` line from the check names the first differing offset and its address. Compare the
  two files with `build/tools-shared/binutils/mips-ps2-decompals-objdump` or objdiff.
- splat's log is `build/split.log`.
