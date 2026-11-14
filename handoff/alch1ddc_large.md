# alchemy_1DDC30 large functions (after type4)

Band: `cands_range.py alchemy/alchemy_1DDC30 0 FFFFFFFF 80 700 --root WT`, smallest first.
Scripts: `build/alch470/` (cands_range.py, fam.py, put_bare.py NAME BODYFILE), `build/type4/`
(b15.txt = func_002253A0's best block; shift1.py N compares the .chk with the right column shifted).
Run try.sh, py and git as separate plain commands; `try.sh ... -v` prints the side-by-side diff
(always in build/try/alchemy_1DDC30.chk). Put a block in with `try.py put UNIT BLOCKS` (venv python;
`--guard` for a guarded one). A try of this unit takes about 30 s; the full build about 3 min.

Done: alch466 three exact (1892 bytes); type1 `func_002234B0` (1304); type2 `func_00224CF0` (1704);
type3 `func_00223E80` (1272). Guarded: `func_00201FF0` (25 diff), igAnimationCombiner `vfunc58` (300).

type4: `UnkProjectorNode` typed in its gaps and moved above `func_002253A0` (matching-log "## type4"):
igRef fields 0x90/0x94/0x98/0xA8/0xAC, bind attrs 0x9C/0xA0/0xA4/0xB8, viewports 0xB0/0xE4, texture
matrix 0x68, width/height/format 0x80/0x84/0x88. New view `UnkProjectorImageSetup : igObject` (0xA8)
with setters `setSetup`/`setImage`/`setTexture`. Full build byte-identical.

`func_002253A0` (row in hard-functions): b15 is 2 diff lines. Its opening test is exact only as
`bool unset = !node->_format; if (unset != false)` (ruling asked). The rest: igImage slots 0x68/0x6C
(`FUs`) get `lhu 0x80/0x84` where the target passes `lw`; unsigned fields change nothing. Next: find
0xAC's real class (what `func_00113D50` does with its second argument), or a slot parameter of `int`
on a view of it; if the ruling accepts `!= false` and 0xAC resolves, b15 goes in bare.
Avoid: `!x`, `x == 0`, `== false`, casts, enum or unsigned fields, an inline bool getter (all `bnez`
or no `andi`).

Open targets, in order
1. `func_002253A0` (above), then `func_00203400` (not started; 7 arguments, type its meta globals).
2. `func_00201FF0` (25 diff) and igAnimationCombiner `vfunc58` (300 diff): read their rows.
3. `func_0022D270`, `func_00202500` (alch466 rows/notes, drafts in worker_tools/alch466 e1.txt, b1.txt).
4. `func_00205030`, `func_002281E0`, `func_00218DD0`.
Skip: the brief's skip list; every function with a hard-functions row.
