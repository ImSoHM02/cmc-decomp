# ctor1 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor1"; matching-notes section 5 "Alchemy, 3.0b52", the constructor lines.

## What works
- Declaring a class's reference members as `igRef<T>` (every member its original
  `instantiateVtable` constructs with `jal COPY` + `addiu a0, s0, OFF`) makes MWCC 3.0b52 call the
  base constructor and every member constructor out of line in that `instantiateVtable`, as the
  original does, and emit the weak copies after it in the original's order (destructor copies,
  then constructor copies in reverse call order, base constructor last). No flag or pragma.
- Done: `igPlanarShadowShader` (0x1E7B10 in C; copies 0x1E7C60-0x1E7F00 linked from C, named in
  `config/symbol_addrs.txt`). Earlier copies keep INCLUDE_ASM under real names so the C calls link:
  `0x1E6E40` `__ct__20igRef<11igColorAttr>Fv`, `0x1999E0` `__ct__7igVec4fFv` (1911B0).

## Half done: igCommonTraversal (0x1F26D0)
- The trial is saved as `build/ctor1/ct_trial.diff` (gitignored; apply with `git apply`): all 24 raw
  reference members of `igCommonTraversal.h` to `igRef<T>`, the standard ivt body, 24 names
  (`build/ctor1/mk2.py` prints the spec for `build/ctor1/syms.py`), 20 INCLUDE_ASM lines dropped.
  The ivt and its copies then link, but the build fails: exact `func_00209080` (0x209080, reads
  `traversal->_attrStack` before `func_0022ED40`) swaps s0/s1/s2 (`manager` and `target`) once
  `_attrStack` goes through `igRef::operator T*()`. `build/ctor1/cmp.sh START STOP` diffs the
  built image against the original over a vram range.
- Next: fix `func_00209080` under the igRef header (declaration order of `manager`/`target`, or
  read `_attrStack` after the call into a local), then rebuild; other users of the 24 members may
  show the same, so run a full build before the gates.

## Next targets after that
1. Other asm `instantiateVtable`s calling igRef constructors out of line (refcopy1's 46 CT copies):
   igSorter, igFrustCullTraversal, igCompiledGraph (0x1F0BA0), igPsx2EnvironmentMapShader (0x1FBBF0).
2. The `0x1E6D40` group (`__ct__7igGroupFv` 0x1E6E60): emitter still open (recut-study).

## Scripts (build/ctor1/)
`hdr.py`, `hdr2.py HEADER`, `syms.py SPEC`, `inc.py FILE drop NAMES | rename OLD NEW`, `mk2.py`, `cmp.sh`.

## Watch
`cc.py: ... kept mwccgap's code (the section lists differ)` for 1027D0, 1911B0, 1DDC30, 1169E0 on
full rebuilds; build byte-identical anyway. Not checked whether main prints it too.
