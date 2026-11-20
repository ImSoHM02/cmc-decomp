# aread5 hand-off (PS2 layer readability)

- Done: file comment and a comment above every function of `alchemy_261EF0`, `alchemy_23DC20`,
  `alchemy_241750` and `alchemy_25BE10` (comments and parameter names only; no code change).
- Open, in order: `alchemy_246400` (1758 lines: vertex packet writers, draw-arrays entries,
  GS interrupt, register senders) and `alchemy_251940` (1837 lines: matrices, particles, render
  lists per pass, pools `0x258E80`, timed callbacks, vblank/flip).
- Start from `python tools/namepack.py UNIT` and handbook 2.10; the aread5 bullets there give the
  register-copy map (offset / 8 = dirty bit, 0x100.. = GS regs 0x40..), the microcode block
  table, the watchdog and the DMA chain/predicate/job model.
- Rows: `config/renames.tsv` block `# aread5`. Two are original C names from the game's own
  strings (`p2SetDisplayFrameCount`, `p2LoadTexture`, plus the predicate
  `p2PreviousFinishFuncDonePredicate`); the rest are `ig_ps2_<object>_<verb>`.
- Left unnamed on purpose: the 0x68/0x70 copies set by `0x25D250`/`0x25D3E0`, `0x25C5C0`, the
  three 0x2A0 paths `0x25DA80`/`0x25E280`/`0x25E640`, and the cached flag at `0x47DC28`.
