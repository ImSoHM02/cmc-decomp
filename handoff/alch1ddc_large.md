# alchemy_1DDC30 large functions (after type3)

Band: `cands_range.py alchemy/alchemy_1DDC30 0 FFFFFFFF 80 700 --root WT`, smallest first.
Scripts: `build/alch470/` (cands_range.py, fam.py, put_bare.py NAME BODYFILE), `build/type3/`
(b3.txt = func_00223E80's block). Run try.sh, py and git as separate plain commands; `try.sh ... -v`
prints the side-by-side diff (always in build/try/alchemy_1DDC30.chk). Put a block in with
`try.py put UNIT BLOCKS` (venv python; `--guard` for a guarded one).

Done: alch466 three exact (1892 bytes); type1 `func_002234B0` (1304); type2 `func_00224CF0` (1704);
type3 `func_00223E80` (1272). Guarded: `func_00201FF0` (25 diff), igAnimationCombiner `vfunc58` (300).

type3: `UnkTransformNode` typed in its gaps (matching-log "## type3"). New views above
`func_00223E80`: `UnkProjectorSetup` (now an igAttr; D_00473EB0 and the node's 0x98/0xA8; texture
ref 0x20, size 0x28/0x2C, inline `setSize`/`setTexture`), `UnkProjectorSetupAttr` (igRef at 0x0C,
`setSetup`), `UnkTextureTargetAttr` (slot 0x78 takes a texture). The setters await a ruling.
Levers: node fields read through `igRef<T>` (`operator->`) fixed the colouring of every access
through them; a setter where the target loads the argument before the object and stores once.

`func_002253A0` (not started; UnkProjectorNode): from the m2c draft, 0x90 is an UnkProjectorSetup
(also words 0x30/0x34/0x38 = 0x18/8/0x10, size from 0x80/0x84), 0x94 an UnkProjectorSetupAttr
(`_setup = 0x90`), 0x98 igTextureAttr (filters, `_source` 3, func_00113D50(0x98, 0xAC, 0), slot
0x58 with func_001AFDC0()), 0x9C/0xA0/0xA4/0xB8 igTextureBindAttr (units 0/1/2/1; 0xB8 gets a NULL
igRef local), 0xB0/0xE4 igViewportAttr, 0x64/0x68 igTextureMatrixAttr (`_isProjective`, slot 0x5C 0),
0x80/0x84 width/height, byte 0x88 (an odd `== 0` test first; indexes the table D_0043AA80).
0xA8 is an unknown class: words 0x0C (3), 0x1C..0x28 (0), refs at 0x10 (D_00473EB0), 0x14 (0xAC),
0x18 (0x98), size 0x2C/0x30. 0xAC: slots 0x68/0x6C/0x70 (width, height, table value): probably an
igImage-like. Try the igRef field spelling and setters from the start. Ends with func_00225D90(node,
&node->_unknown70). Draft: `build/tools-shared/m2c/alchemy/alchemy_21CA90/func_002253A0.c`.

Full build: the alchemy unit links byte-identical; the build fails only on game_37E970
`func_003823D0` (18 bytes at 0x382508), also after rebuilding that object (type2's open question).

Open targets, in order
1. `func_002253A0` (above), then `func_00203400`.
2. `func_00201FF0` (25 diff) and igAnimationCombiner `vfunc58` (300 diff): read their rows.
3. `func_0022D270`, `func_00202500` (alch466 rows/notes, drafts in worker_tools/alch466 e1.txt, b1.txt).
4. `func_00205030`, `func_002281E0`, `func_00218DD0`.
Skip: the brief's skip list; every function with a hard-functions row.
