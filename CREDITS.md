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
- The Metrowerks CodeWarrior PS2 compilers as collected by [decomp.me](https://github.com/decompme/compilers),
  and the licence stub DLL from [files.decomp.dev](https://files.decomp.dev/). None of them are in
  this repository; `tools/download_tools.py` fetches them.

## Prior work this setup learned from

- [decomp-kit](https://github.com/kira-502/decomp-kit) and
  [dotr-decomp](https://github.com/kira-502/dotr-decomp) by kira-502 (CC0): the whole-file link
  with the ELF header and tail as blobs, the idea of padding Metrowerks functions to their slot
  (`tools/cc.py`), the `mwccgap.inc` include (`include/mwccgap.inc`) and writing VU0 macro
  instructions as `.word` (`tools/fix_asm.py`).
- [memory-of-alessa](https://github.com/dreamingmoths/memory-of-alessa) (MIT) and
  [mh1j](https://github.com/2Tie/mh1j): how to run splat, mwccgap and binutils for a
  Metrowerks PS2 game. Nothing was copied from either.
