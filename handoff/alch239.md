# alch239 chain hand-off (after alch246; Alchemy volume, smallest unwritten first)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy it from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch244/cands2.py`).

Done by alch246 (exact, unguarded by the gates' loop)
- Rename batch: igDirEntry slots 0x5C/0x68 take `igObject*` (mangled `FP8igObject`, igDirEntry and
  igObjectDirEntry; no other overrides). igObjectDirEntry vfunc5C/vfunc68 in C (release).
- func_0014CE70, func_0014F730, func_00151C80, func_0015BEF0, func_00152790, func_0015AA70,
  func_00160C30, func_00160C80, func_00161B60.

What worked
- Plain first-guess bodies for the 20-instruction rows; extern "C" helpers taking the object
  (`igMemoryPoolArray*`, `__internalObjectList*`, `igMetaEnum*`) as first parameter.
- `index >= 0 && index < count` gives the target's `bltz` + `slt`.
- One try batch per several functions (try.sh takes many blocks; one build).

Open targets, in order
1. func_0015BF40 (2 diff, row): try an inline bounds-checked igIntList getter.
2. func_0013AE30 (7 diff, row): an inline `find` member whose result temp coalesces with the
   index; check the callers func_0013C940/func_0013CEF0 for the same body inlined first.
3. func_001523A0: `igResult f(x) { if (D_00470AC0) return D_00470AC0->vfunc78(x); return D_0042B278; }`
   (hidden result pointer in a0); D_00470AC0's type is unknown (find its writer first).
4. List rows of 20 instructions, next up: func_00163950, func_00163A60, func_001642B0,
   func_001653E0, func_001670B0, func_00167100, func_00167150, func_00167980, func_0016C0D0,
   func_0016C620, func_00185940, func_001869F0, func_0018AE60, func_0018BE10, then 24s.
Avoid: func_00185920, func_0018AC00, func_0013DC10, func_0013F440 (constructors/destructors writing
vtables), `__as__7igVec*`, igObjectDirEntry vfunc58/64, template members. alchemy_1027D0's
`__dt__11igStringRefFv`, func_00116670/F0 are out-of-line destructors (igStringRef, igRef<T>): skip.
Rows: func_0015BF40, func_0013AE30 (docs/hard-functions.md, Open).
