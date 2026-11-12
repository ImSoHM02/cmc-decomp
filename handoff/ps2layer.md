# PS2 layer hand-off (ps2l8; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## Open targets, in order
1. The nop puzzle shared by 25B2E0/25B670 (mwdump 25B2E0's nop fill), then 254CC0's last delay slot.
2. Untried in 251940 (cands_range 100..900): 252B70 (VIF unpack setup, 244), 2526D0, 258890, 259590,
   257D90, 258310, 2546F0, 258E80; then 25BE10 (10) and 23DC20 (7); `func_00251940` (adjoint, ps2l7 row).
3. Older rows: 2543B0, 248680, 25CFA0, 260900, 260590, 244350, 249860/249C60, DB90.
4. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
