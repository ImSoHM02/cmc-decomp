# triage1 hand-off

Read `docs/matching-log.md` "## triage1" (category table). Scripts: `build/triage1/` in the triage1 worktree
(`tri.py`, `tri2.py`, `twins.py`, `twin2.py`, `proto.py`, `genc8.py`); copy them to your lane before use.

Done: 19 exact and linked in `alchemy_1169E0` (16 array `vfuncC8`, `func_00160D30`, `func_00160D80`,
`func_0016E2D0`). GATES: 0 WARN/HIT, 19 better, 0 worse.

Recommended next lanes, in order:
1. Prototyped `func_` body lane (1169E0): `python build/triage1/proto.py TSV alchemy_1169E0` lists 58 open
   `func_` under 200 bytes that already have an `extern "C"` prototype in the unit (44 typed). Bodies need no
   type research; 3 of 4 matched first try. Start with the small ones (`func_0016C770` first: 22 diffs after
   early returns and nested ifs; next shape: one `return NULL` at the end reached by `&&` tests, since the
   target shares `daddu v0,zero; b end`). Skip `func_00159600` (`func_001595F0` is declared `void` but
   returns the pool manager: a prototype fix for the orchestrator) and `func_00160E30` (needs igObject's
   count word split so byte 7 is a field).
2. Meta-field family lane (1169E0, 59 left): twins first (`twins.py` groups: `vfunc88`/`vfunc90` of
   igStringMetaField, `vfunc7C`/`vfunc80` of igRefMetaField, `vfuncDC` long/unsigned long, the three 8-byte
   `vfunc28` tail calls `j func_0012B170` with `this->_0x34`). Lever from the vfuncC8 family: read a field
   into a local before the call when the target loads it first.
3. Named-plain twins: `vfunc58/5C/60__8igFolderFv` = `vfunc58__15igShaderFactoryFv` (one body, four exact).
4. Signature lane for the 48 `Fv` placeholders (igObjectDirEntry, igAliasMemoryPool, igFile family) after sig18.
5. Type-research lane for the ~200 unprototyped `func_` (callers are asm; read the caller to type it).

Blocked, don't start without a ruling or tool work: the igRef<T> destructor (9+31 named, 18 unnamed)
and constructor (8+52) copies in mid-unit (linked only behind a C `instantiateVtable` user); the generated
per-class functions held by vtables. In 1DDC30, 99 of the 170 are those two igRef copies.

No half-done work in the tree. Rule: no `python -`; heredocs into files are refused by the harness here,
use the Write tool.
