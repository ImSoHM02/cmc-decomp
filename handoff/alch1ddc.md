# alchemy_1DDC30 hand-off (after alch348)
Scripts: `build/alch348/` (apply.py and guard.py with R set to alch348's worktree; mkclr.py,
twinfind.py, log_b.py, mkov.py as alch346's). Copy them, then set R with the Edit tool.
Write block files with the Write tool; a multi-step sed + try.sh chain was refused by the
worktree guard, so run each step as its own command.

Done in alch348
- func_00200E80 (664 bytes, exact, bare): igAttrStackManager root flush. Levers: `int n = 0;`
  between the two first `setCount`s, `out` declared before `indices`/`next`/`stacks`, and the
  igRef swap in its own `{ }` block so the local is released before `_stackChanged = false`
  (asked for a ruling).
- New inline `igVec3f::operator+=` in igTypes.h (func_00233B80's draft uses it).

Guarded drafts (rows in docs/hard-functions.md)
- func_00233B80 (12 diff, argument temps' registers only).
- func_001FF030 (28 diff, a three-way s-register rotation of states/list/info).
  Both want a colouring dump (mwdump) next.

Blocked (proposed-names.md, alch348 lines)
- vfunc8C__7igActorFP17igCommonTraversal: igAnimationHierarchy/igSkeleton slot 0x54 and
  igAnimationSystem slot 0x58 are declared `()`.
- vfuncA8__23igEnvironmentMapShader2FP11igTraversal: slot 0xB8 takes one argument.

Skip (not C-ready): func_00207370 and func_0022A750 (data placement: local table, local
static), func_00212EC0 (VU0 `.word` ops), func_00202500 (4 tries, log only).

Open targets, in order
1. cands_range 100-256 after func_00212EC0: vfunc5C__19igVertexArrayHelperFv (180),
   func_002258B0, func_002338A0 (184; the tangent maths func_00233B80 calls), igSkeleton
   vfunc54 (blocked by the slot rename), igPsx2EnvironmentMapShader vfuncC0, func_00220EE0.
2. igEnvironmentMapShader2 vfuncC8 (216), vfuncB8 after its rename; vfuncC4 is ~520
   instructions.
3. The two guarded drafts above, with a dump.

Rows to read: func_00233B80, func_001FF030 (new), func_002018D0, func_002082C0.
