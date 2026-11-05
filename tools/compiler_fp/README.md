# compiler_fp

Compiles C sources with many Metrowerks CodeWarrior PS2 builds and flag sets, then compares every function against the original executable, with relocation fields masked, and ranks the builds. `docs/compiler-id.md` holds the results.

The script contains no game bytes. It reads the original ELF from the path you give it.

## Requirements

- Python 3.8 or later. Only the `show` subcommand needs `rabbitizer` (`pip install rabbitizer`).
- A folder with one subfolder per compiler build, each holding `mwccps2.exe` and the `LMGR326B.DLL` licence stub (see `docs/compiler-id.md`). Builds that load `LMGR8C.DLL` (3.0.1b145 and later) show a FlexLM dialog, so keep them out of that folder.
- Windows, or a Win32 runner, for the compilers.

## Subcommands

```
python -I tools/compiler_fp/fp.py compile --cc-root CC --flags-file flags.txt \
    --src a.c --src b.c -I inc -I src --out OUT [--builds "mwcps2-3.0*"] [--extra=-DFOO] [--jobs 4]
```
This compiles every source with every build in `CC/<build>/` and every flag set (one per line in `flags.txt`; `--flags=...` adds one set), writing `OUT/<build>/<flag tag>/<stem>.o`. It skips objects that already exist unless you pass `--force`. Builds run with `-nostdinc`, so supply headers with `-I`. Keep `--jobs` at 4 or below.

```
python -I tools/compiler_fp/fp.py locate --elf SLUS_209.40 --range 262280-2790b8 \
    --starts funcs.json --obj OUT/b/f/x.o [--obj ...]
```
This finds the most likely original address of each function in the objects. It compares opcode-and-register tokens (immediates dropped) at every known function start in the range, using difflib. It prints `name address size # ratio`, and you edit the output into a map.

```
python -I tools/compiler_fp/fp.py rank --elf SLUS_209.40 --map zlib.map --objs OUT \
    [--stem inflate] [--norm moves,ra] [--per] [--json out.json]
```
For every build and flag folder under `OUT`, this compares each mapped function word by word, masking the bits that the object's relocations fill in, and counts exact functions and differing words. It sorts by exact count, then by differing words. Two options help:
- `--norm moves` treats `daddu`/`paddub`/`por`/`addu`/`or rd,rs,$zero` as one move.
- `--norm ra` ignores the width of the `$ra` save and restore.

These isolate the other differences when no build reproduces a region's move or `$ra` idiom.

```
python -I tools/compiler_fp/fp.py show --elf SLUS_209.40 --obj x.o --func name --addr 2753a0
```
Prints a side-by-side disassembly with `!!` on differing words.

Map files hold one function per line: `symbol hexaddress [size]`, and `#` starts a comment. `rank` and `show` also accept a C++ object whose symbol is the map name plus a mangled suffix (`name__...`), when exactly one symbol has that prefix.

## Limits

- Functions are compared at their own length. A function that is longer in the original shows the extra words as differences only when the object is the shorter one.
- `locate` needs a list of function starts (for example from the recon function map). Small getters with identical bodies cannot be told apart, so check their addresses by hand.
- Unit layout (16-byte alignment, linker dead-stripping) is not checked here. `docs/compiler-id.md` describes the manual check.
