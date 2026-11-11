# PS2 layer hand-off (ps2l2; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l2 lines).
Log: `docs/matching-log.md` "## ps2l1", "## ps2l2". List: `py -3 build/ps2l2/cands2.py 140`.

## ps2l2
- Exact in place (23DC20): `func_00240870` (CLUT node). `Ps2VramBlock` and `Ps2Tex0` moved from
  alchemy_25BE10.c into `ps2layer.h`; block word 0x2C is now `Ps2ListNode* _2C` (the owning node).
  `Ps2ListNode` (23DC20) has `void* _08` and bitfields `_kind:2`, `_fmt:4` (signed char), `_mode:4` (short).
- Guarded (row): `func_0025F2C0` (79, returns the block; one loop test as a value + colouring).
  Row only: `func_002611A0` (86, the `lui at` question; its guarded body WARNs in equiv_check, block d.blk).
  alchemy_25BE10.c now includes `<stdio.h>` (for 2611A0's `fprintf(stderr, ...)`).
- Row only: `func_0024D270` (GS interrupt handler, 96: the game does not CSE `csr & N`).

## Levers that worked here
- Declaration order decides which of two constants gets which saved register (`int h; int w;`),
  and `h = w = 16` vs `w = h = 16` decides which one is copied.
- A dead store followed by the real store to the same field (`sw zero,8(s0)` then `sw s3,8(s0)`)
  came from a `static inline` pop helper that clears the word (waiting for a ruling).
- ps2l1's levers still hold (clamps as ternaries, `x - 1U`, the ruled `mfc0`, `sync`/`ei` lines).

## Open targets, in order
1. `func_0024D270` (row): try the bits as `if/else` statements, or a `Ps2GsCsr` local read by bitfields.
   Needs `D_0047C440` as a union in alchemy_246400 (`func_0024DE90` then reads `.value`).
2. The `lui at` question (`func_002611A0`, `func_00260B90`, `func_00261070`, `func_00246910`): ours
   hoists an absolute address into a register when a store can be scheduled early.
3. `func_00261A50` with `func_00245BB0` (stack slots), `func_00245550`/`func_002456F0`, `func_002557A0`.
4. Fresh: `func_0024E050` (two 4-byte VIF templates copied through `lwc1`/`swc1`, one cleared by an
   inline 4-byte loop, then stored into `D_0047C540`..`D_0047C55C`), `func_0024D8E0` (packet writer with
   many byte/halfword globals at `0x3F9100`..), `func_00246550`, `func_0024A0E0`, `func_0024DB90`.
5. Waiting for the data split: `func_00241EB0`, `func_00259480`, `func_00258D90`, `func_0025FE20`.
   VU0 with C loops: `func_0023FC10`, `func_0023F780`, `func_0023FB10`, `func_0023F9E0`, `func_0023F880`.
6. Older rows: `func_0025DA80`, `func_0023E8F0`, `func_00245DA0`.

## Tooling
- `build/ps2l2/` (gitignored): apply_blk.py, guardput.py, var.py, tern.py, sw.py, cands2.py, mv_vram.py,
  docs1.py. Blocks: a.blk (25F2C0), b2.blk (240870), c1.blk (24D270), d.blk (2611A0).
- In Git Bash, `var.py` arguments starting with `//` get mangled by MSYS path conversion: write those
  variants with the Write tool.
