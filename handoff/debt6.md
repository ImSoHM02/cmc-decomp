# debt6: the last `argN` parameters (S9), lane paths in docs (S14), compilers in lane setup

Whole-tree lint at cb9037bb: REFUSE 273 (S9 227, S14 46); at the end REFUSE 9 (S9 0, S14 9). Every
source commit built byte-identical; objdiff over the 61 rebuilt objects: 0 better, 0 worse.
The 9 left are local paths in matching-log.md (8) and rulings.md:202, log docs outside the brief.

Names from the asm, weakest first (each a role, not a proven field name): window_menu_setup's
`byte08`/`byte09` and snd_load_queue_add's `word14`/`word20` (stored to unnamed words);
image2d_rect_blend_colors' `firstSize`/`secondSize`; vfunc2A0's `bufferX/Y`, `textureX/Y`,
`width`/`height` (named by the block each pair is passed beside); func_001C3100's `kind` (entry
0x14: 2 render target, 3 buffer), `flags` (0x18, bit 0 tested), `count` (clamped 1..6);
`mode` where a byte is only compared (board effect-range steps, p2LoadTexture, battle_attack_calc).
anim_start's second is an `offset`: anim_node_update adds the node's 0x08 to its address argument.
actor_add_tile_bonus_mode's third is `setElement` (== 1 lets it write actor 0x136).

tools/lane/setup.sh: the compilers step now copies each mwcps2 version folder the lane lacks from
the main checkout and runs download_tools.py with `--cache MAIN/build/tools-shared/downloads`.
Cause of the download: the main checkout's 3.0.3-020716-bn, -al, -al2 and -al3 folders have no
`.installed` marker, so every lane setup re-made them and fetched the licence-stub zip. Running
`python tools/download_tools.py --only mwcps2` once in the main checkout would mark them.
