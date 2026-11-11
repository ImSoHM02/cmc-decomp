# alchemy_1DDC30 hand-off (after alch352)
Scripts: `build/alch352/` (apply.py and guard.py with R set to alch352's worktree; mkclr.py,
twinfind.py, log_b.py, mkov.py as alch346's). Copy them, then set R with the Edit tool.
Write block files and doc edits as script files; the worktree guard refuses heredoc + run chains.
apply.py does not take a `//== @head` block: add includes by hand with the Edit tool.

Done in alch352 (all bare, build byte-identical)
- func_002258B0 (732 bytes): projector node update. Levers: `float view[4][4]` locals (no
  identity call) passed cast; `igMatrix44f depth(D_004371A0)` copy constructor. New view
  `UnkProjectorNode` replaces this unit's `UnkColorNode` (same class, meta D_00472CD8).
- func_002338A0 (728 bytes): triangle tangent/binormal. Lever: `e1.set(a, b, c)`; local
  `extern "C" float fabsf(float x);` (math.h has none).
- igPsx2EnvironmentMapShader vfuncC0 (744 bytes): `extern igRef<T> D_x;` globals, `D_x = NULL;`.

Guarded (row in docs/hard-functions.md)
- func_00220EE0 (23 diff): only the Bezier block's load order of `_interpList`/`_dataList`.
  Uses the new inline `igTDataList<T>::get(int)` (include/alchemy/igDataList.h).

Blocked (proposed-names.md, alch352 line)
- vfunc5C__19igVertexArrayHelperFv takes two arguments (twin of vfunc60, alch346 line).

Skip (not C-ready): func_00207370 and func_0022A750 (data placement), func_00212EC0 (VU0
`.word` ops), func_00202500 (4 tries, log only).

Open targets, in order
1. igEnvironmentMapShader2 vfuncC8 (216 instructions).
2. cands_range 100-256 (`alchemy/alchemy_1DDC30 1DDC30 23DC20`), smallest first, minus the
   ones above and the brief's skip list.
3. func_00220EE0 (row: read order), func_00233B80 and func_001FF030 (rows: mwdump).

Rows to read: func_00220EE0 (new), func_00233B80, func_001FF030, func_002018D0, func_002082C0.
