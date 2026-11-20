# aread6 hand-off (PS2 layer readability, last two units)

- Done: file comment and a comment above every function of `alchemy_246400` (82) and
  `alchemy_251940` (64); comments only, no code change. 57 name rows in `config/renames.tsv`
  block `# aread6` (draw entries, GS interrupt/vblank/finish handlers, signals, frame pacing,
  pools, matrix inverse, particle buffer accessors, lights). Four are the predicates' own names
  from their registration strings (`textureLoadedPredicate`, `textureDeferredPredicate`,
  `swapbuffersPredicate`, `swapbuffersDrawPredicate`) and one the read function's own error
  string (`p2readGSPrivRegister`); the rest are `ig_ps2_<object>_<verb>`.
- Handbook 2.10: six `(aread6)` bullets (wait conditions, GS interrupt, frame pacing, readback,
  draw entries by primitive, particle accessors).
- Left unnamed on purpose (comments only, role not proven): the dirty-state flush halves
  `0x2543B0`/`0x2546F0` and their helpers `0x254F60`, `0x2558F0`, `0x256930`, `0x2566B0`,
  `0x256EB0`, the setup cache `0x259AE0`/`0x25A430`, the lighting writers `0x24E7F0`, `0x24EF10`,
  `0x250B40`-`0x2515F0`, `0x24CF30`, `0x24D050`, `0x2570B0`, `0x259480`. `0x258D90` got the C-linkage form
  `ig_ps2_internal_buffer_set_size` of the alch408 role proposal (no string spells it).
- Next: the colour `0x47C580` set by slot 0x1C0 (`0x24E740`) is probably the ambient colour;
  confirm from igVisualContext's slot names before naming it.
