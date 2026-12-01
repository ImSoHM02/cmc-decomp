# cpatch15 hand-off (2026-12-02)

Read `docs/compiler-id.md` "Constants into flagged uses (cpatch15)" and `docs/matching-log.md` "## cpatch15".

Done:
- `cprop_imm16` (`tools/mwcc_patch/port_passes.py`): 2.3's copy and constant propagation gives a use with node flag
  `0x4000` a reaching integer constant in [-32768, 32767], nothing else. New id
  `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1-cp` (`aa20a68b...`) in `download_tools.py`,
  `config/cflags.txt`, `RECONSTRUCTED`, the docs and an mwdump profile.
- Score: byte-identical, 22 better, 0 worse, matched 9,300 to 9,304 (`texture_free_clut_handles`, `light_set_colors`,
  `script_op_part_counts_money`, `script_op_side_part_counts` unguarded). Any constant or zero only were scored and dropped.

Open:
- Where flag `0x4000` is set (not found); the game's real rule may differ from "fits 16 bits" with the same split.
- `shaderbuf_restore_transparent`, `shaderbuf_set_transparent`: one `addu` operand order; `layer2d_model_delete`: one `addiu`.
- `image2d_update`'s `sll v0, zero, 1` (another shape of difference 3).

Scripts (`build/cpatch15/`, gitignored): `xd.py`, `scan.py`, `cu.py`, `fd.sh`, `fe.sh`, `restore.py`, `rep.py`, `rows.py`, `prof.py`, `chk.py`.
