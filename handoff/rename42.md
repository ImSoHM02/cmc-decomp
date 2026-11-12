# rename42 hand-off

Base 47747358. Slot batch applied in one split (two runs: the first failed on the 0x8C rename),
full build byte-identical. Log: docs/matching-log.md `## rename42`.

Applied (symbol_addrs, headers marked `/* hand: rename42 */`):
- igVertexArrayHelper 0x6C third parameter `igUnsignedIntList*`, 0x70 `(igGeometry*)`,
  0x94 `igGeometryAttr* (igGeometryAttr*, float length, float angle)`,
  0x98 `(igGeometryAttr*, unsigned int index, float t0, float t1, float t2)`,
  0xAC `(igGeometryAttr*, int unit)`.
- igCommonTraversal 0x70 returns `igDisplayListAttr*` (header + body, still exact).

Dropped (read before the next batch):
- igVertexArrayHelper 0x8C `(igGeometryAttr*, igRef<igGeometryAttr>*)`: a mangled name with `<`
  is split as `func_00230700.s`, so INCLUDE_ASM of the renamed symbol fails. Rename only together
  with an exact body (or a splitter fix, orchestrator's call).
- igEventRecord constructors -> `const char*`: needs igMemoryPool event slots 0xFC-0x134 (15 slots,
  `int x2C, int x38, int x40`, mangled) plus overrides and callers in the same batch.
- Slot 0x5C is already `apply(igNode*)`: nothing to rename.

Open targets, in order:
1. igVertexArrayHelper `vfunc98` (guarded, 15, scheduling): row; blocks `build/rename42/v98*.txt`.
2. `func_0020EA50` (guarded, 121, registers): row; `build/rename42/ea50.txt`.
3. igVertexArrayHelper `vfunc70` (INCLUDE_ASM, 16 instructions short): row; `build/rename42/v70.txt`
   (needs `#include "alchemy/igGeometryAttrList.h"`, as its @head).
4. igVertexArrayHelper `vfunc94`, `vfuncAC` (not started; m2c drafts
   `build/tools-shared/m2c/alchemy/alchemy_225B90/func_00232730.c`, `func_00233E00.c`).

Notes: equiv_check reads the existing objdiff base object; rebuild it
(`ninja build/objdiff/src/alchemy/alchemy_1DDC30.c.o`) after try.sh before checking.
Scripts: build/rename42/ (rename42.py batch, docs42.py, splitbuild.sh, apply.py, guard.py,
slot.py, cmpfn.py, opdiff.py, mkov.py, chkdiff.py with R set).
Rows to read: vfunc98__19igVertexArrayHelper..., func_0020EA50, vfunc70__19igVertexArrayHelper...
