# alchemy_1DDC30 large functions (after type2)

Band: `cands_range.py alchemy/alchemy_1DDC30 0 FFFFFFFF 80 700 --root WT`, smallest first.
Scripts: `build/alch470/` (cands_range.py, fam.py, put_bare.py NAME BODYFILE, docs_add2.py + rows.txt).
Run try.sh, py and git as separate plain commands; `try.sh ... -v` prints the side-by-side diff
(always written to build/try/alchemy_1DDC30.chk). Put a blocks file in with
`try.py put UNIT BLOCKS` (venv python; `--guard` for a guarded one).

Done: alch466 three exact (1892 bytes); type1 `func_002234B0` exact (1304 bytes); type2
`func_00224CF0` exact (1704 bytes). Guarded: `func_00201FF0` (25 diff), igAnimationCombiner
`vfunc58` (300 diff).

type2: typed D_00473EB0..D_00473FB0 above `func_00224CF0` (matching-log "## type2" lists each
class and why). D_00473EB0 is the view `UnkProjectorSetup` (words 0x0C, 0x14, 0x24, bool 0x18).
Levers that worked: type1's reused `igClearAttr* clear` local; a list emptied inline in
func_00200A30's spelling (release loop, zero loop on a fresh count, `_count = 0`); an igRef block
ending where the target releases; look-at vectors declared eye, center, up and assigned up,
center, eye (store order follows the assignments).

`func_00223E80` (not started; 332 asm lines): its node fields do not fit `UnkTransformNode` as
declared (it writes a byte at 0x90's +0x52, and 0x58/0x5C/0x90 are typed there as matrix attrs):
check its caller's node type first. Its 0x98 and 0xA8 objects take the same field pattern as
D_00473EB0 (words 0x0C/0x10/0x14, bool 0x18, a counted ref at 0x20, word 0x24, width/height at
0x28/0x2C, 0x38/0x3C): probably one class, worth naming before typing either. 0xA0/0xB0 look like
igTextureAttr (slots 0x78..0x84, field 0x2C), 0xA4/0xB4 igTextureBindAttr (5C unit, 7C texture),
0xC0/0xC4 a viewport-like slot 0x78(x, y, w, h, 0, 1.0f), 0x60/0x64 look-at and ortho (-8..8).
The m2c draft is `build/tools-shared/m2c/alchemy/alchemy_21CA90/func_00223E80.c`.

Full build: on type2's commit the alchemy unit links byte-identical but game_37E970
`func_003823D0` (18 bytes) compiles differently in the worktree than in the main checkout
(identical inputs); ask the orchestrator before chasing it.

Open targets, in order
1. `func_00223E80`, `func_002253A0` (node views, see above), then `func_00203400`.
2. `func_00201FF0` (25 diff) and igAnimationCombiner `vfunc58` (300 diff): read their rows.
3. `func_0022D270`, `func_00202500` (alch466 rows/notes, drafts in worker_tools/alch466 e1.txt, b1.txt).
4. `func_00205030` (400, char* object family), `func_002281E0` (igSorter package draw),
   `func_00218DD0` (ini shader factory, ~15 untyped callees).
Skip: the brief's skip list; every function with a hard-functions row.
