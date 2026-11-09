# alch214 hand-off

Unit `alchemy_1DDC30` (and `alchemy_1911B0` for `func_001BEC20`). Read `docs/matching-log.md` "## alch214" and the
hard-functions rows of `func_001BEC20`, `func_0021D1D0`, `func_00200C80`. Scripts (gitignored, this worktree's
`build/alch214/`): `c1.txt` (the three constructor blocks), `b5.txt` (alch212's `func_001FC970` body),
`mk4.py` (writes a guarded-region block for `func_001BEC20` with the full `#ifdef` region, declarations included).

Done:
- Renamed `func_001E6E60` = `__ct__7igGroupFv`, `func_001E7F00` = `__ct__9igAttrSetFv`,
  `func_001F2AB0` = `__ct__11igTraversalFv` (`config/symbol_addrs.txt`, INCLUDE_ASM lines). Build byte-identical.
- `func_001FC970` guarded again (`NON_MATCHING`, 36 diffs) with its `gate_known` entry (fp `9261987a2491`); gates 0 WARN/HIT.
- `func_001BEC20`: one attempt (enum constants in both tests), same 8 diffs; row updated.

Constructors (left as INCLUDE_ASM, renamed): written as `Class::Class() {}` with `Class();` declared in the header,
igGroup and igTraversal come out EXACT, but igAttrSet's body then calls `__ct__7igGroupFv` instead of inlining the
igGroup/igNode/igNamedObject chain (23 diffs), and `igTraversal::instantiateVtable` (matched, `new (0) igTraversal`)
would lose its inlined ctor. So these three are compiler-emitted weak copies of inline (implicit) constructors,
not declared out-of-line constructors. Placement evidence: `__ct__11igTraversalFv` is preceded by a run of small
out-of-line functions (`func_001F29D0`..`func_001F2AA0`, igRef-style member ctors used in the same order by
`instantiateVtable__17igCommonTraversalFv`) and followed by `igCommonTraversal::registerClass`: MWCC put the weak
copies at the start of each original file, in reverse order of first use. In a merged unit they cannot be placed
by C; they need the unit split at those original-file boundaries (orchestrator / splitter question).

Open, in order:
1. Orchestrator ruling on the constructors (split 1DDC30 at file boundaries, or keep them as INCLUDE_ASM).
2. `func_0021CE00` (24 bytes) and `func_00203180` (88 bytes): owners still unknown. `func_0021CE00`'s argument
   is a child of a group (`func_002098A0` passes `_childList` elements) with a list at 0x74; it sits right
   after `igInterpretedShaderProcessor::vfunc58`, likely a weak copy at the start of igIntersectTraversal's file.
   `func_00203180`'s class is the unregistered `D_00473000` one (0x20 box, 0x60 field, slot 0x94).
3. `func_0021D1D0`, `func_00200C80`: not reached (one attempt each, from their rows).
4. `func_00219A10`, `func_00225D90`, `func_00220BB0` still need their classes.

Avoid: declaring an out-of-line ctor for a class whose ctor other code inlines; editing source while gates run;
heredocs, compound lines and `for` loops (the worktree guard).

Correction (recut1, 2026-11-09): the three runs of weak copies sit right after the first function that calls them (`instantiateVtable` of igCommonTraversal at 0x1F26D0, igPlanarShadowShader at 0x1E7B10), not at the start of an original file; no unit is cut (`docs/recut-study.md`). They wait on class headers with `igRef<T>` members.
