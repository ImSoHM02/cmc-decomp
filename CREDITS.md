# Credits

## Imported libraries

The game links two open-source libraries. Their official releases are in the repository
unchanged except for a first line naming the source; the one exception is marked below.

- **zlib 1.1.3** (`src/zlib/`, `include/zlib.h`, `include/zconf.h`), (C) 1995-1998 Jean-loup
  Gailly and Mark Adler, under the zlib licence (the notice is in `include/zlib.h`). Source:
  <https://zlib.net/fossils/zlib-1.1.3.tar.gz>.
- **libpng 1.0.8** (`src/libpng/`), (C) 1995-2000 Guy Eric Schalnat, Group 42, Inc., Andreas
  Dilger, Glenn Randers-Pehrson and the contributing authors, under the libpng licence
  (`src/libpng/LICENSE`). Source: <https://download.sourceforge.net/libpng/libpng-1.0.8.tar.gz>.
  `src/libpng/pngconf.h` is an altered version, as the licence requires us to say: it carries the
  game's configuration (32-bit `png_uint_32` and `png_int_32`, no interlaced reading), marked
  in the file.

## Tools

- [splat](https://github.com/ethteck/splat) (MIT), with
  [spimdisasm](https://github.com/Decompollaborate/spimdisasm) and
  [rabbitizer](https://github.com/Decompollaborate/rabbitizer): the split.
- [mwccgap](https://github.com/mkst/mwccgap) (MIT): `INCLUDE_ASM` for Metrowerks.
- [binutils-mips-ps2-decompals](https://github.com/decompals/binutils-mips-ps2-decompals): assembler and linker.
- [objdiff](https://github.com/encounter/objdiff) (MIT/Apache-2.0): diffs and the progress report.
- [mwccps2-debugger](https://github.com/Raikaru/mwccps2-debugger) (MIT, (C) its author Raikaru; the notice is in its `LICENSE`):
  `tools/mwdump_gdb.py` subclasses its capture and `tools/mwdump_profiles/` follow its profile format. It runs under
  [ssbssa/gdb](https://github.com/ssbssa/gdb) (GPL). Neither is in this repository; `tools/download_tools.py --only mwdump` fetches them.
- The Metrowerks CodeWarrior PS2 compilers as collected by [decomp.me](https://github.com/decompme/compilers),
  and the licence stub DLL from [files.decomp.dev](https://files.decomp.dev/). None of them are in
  this repository; `tools/download_tools.py` fetches them.
- `tools/struct_diag.py` is adapted to MIPS from the near-miss classifier of the owner's earlier
  PowerPC decompilation, *Yu-Gi-Oh! The Falsebound Kingdom* (`decomp/tools/struct_diag.py`).

## Sources for the Sony SDK names

`tools/sdk_names.py` and `config/sdk_names.txt` name the SDK and libc functions from these
public sources. Only names, numbers and the order of functions were taken; no code was copied.

- [ps2sdk](https://github.com/ps2dev/ps2sdk) (Academic Free License 2.0): syscall numbers and
  names (`ee/kernel/include/syscallnr.h`, `ee/kernel/src/kernel.S`), SIF command and RPC
  functions (`sifcmd.c`, `sifrpc.c`), file I/O, IOP heap and module-loading RPC numbers
  (`fileio.c`, `iopheap.c`, `loadfile.c`, `fileio-common.h`, `loadfile-common.h`), DECI2
  (`deci2.c`), libcdvd (`ee/rpc/cdvd`), libpad (`ee/rpc/pad`), libmc (`ee/rpc/memorycard`) and
  libsdr (`ee/rpc/sdr`).
- [PCSX2](https://github.com/PCSX2/pcsx2) (GPL-3.0-or-later): the names of reserved syscall
  numbers ps2sdk leaves out, from the BIOS name table in `pcsx2/R5900OpcodeImpl.cpp`.
- [newlib](https://sourceware.org/newlib/) (BSD-style licences): libc and libm function names and
  their source files, which fix the archive order.
- GCC's libgcc (`libgcc2.c`, `fp-bit.c`; GPL with the runtime exception): the DImode, conversion
  and soft-float routine names, including the GOFAST names (`dpadd`, `fptodp`, `fptoui`).

## Algorithms

- Alchemy's 4x4 determinant (`0x1DB640`), and the inverse and adjoint around it, follow Richard Carling's
  "Matrix Inversion" gem in *Graphics Gems* (Academic Press, 1990): `det4x4` expanded through `det3x3`
  and `det2x2`. Our `igDet2x2`/`igDet3x3` (`include/alchemy/igMath.h`) and `func_001DB640` are written
  from the game's code in that form. The Graphics Gems code may be used in any program; credit is given here.

## Prior work this setup learned from

- [decomp-kit](https://github.com/kira-502/decomp-kit) and
  [dotr-decomp](https://github.com/kira-502/dotr-decomp) by kira-502 (CC0): the whole-file link
  with the ELF header and tail as blobs, the idea of padding Metrowerks functions to their slot
  (`tools/cc.py`), the `mwccgap.inc` include (`include/mwccgap.inc`) and writing VU0 macro
  instructions as `.word` (`tools/fix_asm.py`). Its notes on compiler state carried between
  files of one compiler run led to `tools/warm_up.c`, its one-line warm-up function.
- [memory-of-alessa](https://github.com/dreamingmoths/memory-of-alessa) (MIT) and
  [mh1j](https://github.com/2Tie/mh1j): how to run splat, mwccgap and binutils for a
  Metrowerks PS2 game. Nothing was copied from either.
- The Monster Hunter 2 decompilation ([Batenkaitos-dev/mh2-decomp](https://github.com/Batenkaitos-dev/mh2-decomp),
  `docs/mwcc-matching.md`, CC0) and [DW4_Decomp](https://github.com/crashbashash/DW4_Decomp) by crashbashash
  (`docs/`, CC0): Metrowerks 3.0b52 codegen notes (declaration order, `const` accessors, enum
  ternaries, `daddiu` constants, switch and loop shapes) that `docs/matching-notes.md` cites.
  Only their documentation was read; no code was copied.
- Names only: the trackball helpers in `game_2A7270` match the code of SGI's public `trackball.c` sample (Gavin Bell, Silicon Graphics, 1993, shipped with GLUT); the project names them after that sample's functions. No code was copied from it.
