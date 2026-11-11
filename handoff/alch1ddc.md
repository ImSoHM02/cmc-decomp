# alchemy_1DDC30 hand-off (after alch354)
Scripts: `build/alch354/` (apply.py, guard.py, log_b.py with R set to alch354's worktree;
mkclr.py, twinfind.py, mkov.py as alch346's). Copy them, then set R with the Edit tool.
Write block files and doc edits as script files; the worktree guard refuses heredoc + run chains.
apply.py does not take a `//== @head` block: add includes by hand with the Edit tool.

Done in alch354 (all bare, build byte-identical)
- igEnvironmentMapShader2 vfuncC8 (852 bytes): two `mkclr.py` list clears, a bool, nine igRef `= NULL`.
- igIniShaderFactory vfunc64 (608 bytes): `igStringRef name = func_002157C0(this);`,
  `igRef<igDriverDatabase> database(NULL); database = func_0021C130(...)`, registry values read as
  `(igRegistryValue*)func_00167080(_implementation, i)`. New include igRegistryValue.h.

Guarded
- func_00220EE0 now 13 diff: Bezier reads declared c1, c0, p1, p0 fixed every integer
  instruction; only FP colouring is left (row: mwdump next).

Left with a log line
- func_0022D270 (2 tries, 221/249 diff): the bit-2/bit-4 rotation paths share one centre block
  in the target; neither `||` nor a duplicated block reproduces it, and the drafts spill s6/s7.
  The handbook (igTransformSequence1_5 line) now describes what it computes.

Blocked
- func_002196D0 calls func_0011A840 (waits for the igStringObj::instantiateFromPool rename,
  like func_0021CA90).

Skip (not C-ready): func_00207370 and func_0022A750 (data placement), func_00212EC0 (VU0
`.word` ops), func_00202500 (4 tries, log only), func_0022D270 (above).

Open targets, in order (cands_range 100-256, smallest first, minus skips)
1. func_0021ED20 (176; key-interval search with mula/madd FP, unknown class).
2. vfunc60__17igShaderProcessor (196; attr-stack push/pop per pass, deep).
3. func_002014D0 (200; light attr push via the findSorted inline that func_002018D0's row covers).
4. vfunc54__19igVertexArrayHelperFii (208), then the 216+ list.
5. func_00220EE0 (row: mwdump of FP colouring).

Rows to read: func_00220EE0, func_002018D0, func_00233B80, func_001FF030.
