# cpatch14 hand-off (2026-12-02)

Read `docs/compiler-id.md` "Second pipeline (cpatch14)" and `docs/matching-log.md` "## cpatch14".

Done:
- `pipeline1` (`tools/mwcc_patch/port_passes.py`): 2.3.3's second-pipeline pass written for 2.3, run before the
  peephole. New id `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1` (`2f79cc02...`) in `download_tools.py`,
  `config/cflags.txt` and `RECONSTRUCTED`.
- Score: byte-identical, nothing lost, 13 better, 8 worse, none exact. `hit_grid_flood` and `board_cells_rect_set_flags` re-fitted, `board_cell_side_value_at` closer (15 better, 7 worse after); the four rows that
  cited `compiler 22` re-kinded; `docs/hard-kinds.tsv` regenerated.

Open:
- Candidate difference: the game and 2.3.3 put the two-operand `mult` of `/ 205` straight after the three-operand
  `mult` it reads, 2.3 puts the sign `srl` first (`colornode_get_color`; probe `o->r * c->r / 205`).
- `board_cells_rect_set_flags` (re-fitted to 88.4%; the game divides `to % w` again in each arm), `entry_chain_set_own_color`, `anim2d_key_msg_color`.
- Needs a `tools/mwdump_profiles` copy for the new SHA-256 (no profile address is patched).

Scripts (`build/cpatch14/`, gitignored): `xd.py`, `immref.py`, `pr.sh`, `t22.c`, `objs.sh`, `fd.sh`, `pipes.sh`, `rep.py`.
