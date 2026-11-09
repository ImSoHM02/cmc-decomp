# Hand-off: sig23 (signatures and prototypes)

Merge sig23's last commit. Read `docs/matching-log.md` "## sig23".

## Done
- Every function stored through `func_0022EC60` in `alchemy_1DDC30.c` is now `int (igTraversal* traversal, igNode* node)`
  with the derived cast inside (`igCompileTraversal* compile = (igCompileTraversal*)traversal;`,
  `igEnvironmentMapShader2* shader = (igEnvironmentMapShader2*)node;` ...): `func_0020D830`..`func_0020D890`,
  `func_0020D8A0`, `func_0020C5B0`, `func_0020DB70`, `func_00213800`. No `(igTraversalFunction)func_` cast is left.
  `func_0020C5B0` returns `func_0020CB10`'s result (v0 survives the tail call; `func_0020CB10` returns 2 or 0, so its
  declaration is now `int`). Byte-identical, 0 worse.
- `func_001BD3B0` has one declaration, in `igPsx2VisualContext.h`: `extern "C" bool (igVisualContext* context)`
  (the caller, igMatrixOptStateAttr::vfunc60, holds a generic context); the body in `alchemy_1911B0` casts to
  `igPsx2VisualContext*`. The local declaration in `alchemy_1027D0` is gone.
- igMemoryPool 0x54 is `bool vfunc54(unsigned int size, int reason)` (`vfunc54__12igMemoryPoolFUii`): the
  out-of-memory callback; `alloc__18igMallocMemoryPoolFUiUs` calls it with the size and 3 when the system
  allocation fails and retries while it returns true. Body still asm (the D_00470A90 hook call).

## Open, in order
1. `func_001BD340`, `func_001BC9C0`, `func_001BD000` and the others in `alchemy_1027D0`'s `extern "C" {}` block
   have the same split (generic context in 1027D0, `igPsx2VisualContext*` in 1911B0): give each one header
   declaration the way `func_001BD3B0` now has.
2. `vfunc190__17igArenaMemoryPoolFv`: `D_00470B60` is a pointer to an 8-byte static object `D_00470CC8` (bss,
   set lazily by `func_0018ACA0`), with a vtable at +0: slot 0x10 `(size)` with `malloc` as the fallback
   (`func_001505C0`), 0x20 with `free`-like fallback (`func_00150630`), 0x30 `(a1, a2, a3)` (vfunc190's tail
   call), 0x74 (`func_001592A0`), 0x38 () with a stored result (`func_0016E4E0`, `func_00156F10`,
   `func_00173C80`), 0x48 (a stack buffer, `func_00171D80`), 0x2C (`func_001575E0`): an OS-services interface. No code was found that writes its vtable, so the class is unknown; find the
   static constructor (or the vtable in `.data`) before declaring a class.
3. `vfunc60__16igCallStackTableFPUi` (guarded 86%): its row; sig23's two grow-test variants were worse.
4. `func_0022EA60` (guarded) still casts `_nodeSelectProc` (a `void*` igRawRefMetaField) to `igTraversalFunction`;
   that is a field conversion, not a stored function, so it was left.

## Avoid
- `igTraversalFunction` is a typedef local to `alchemy_1DDC30.c` (line ~328); moving it to
  `igTraversalFunctionList.h` is a natural next step if another unit needs it.
