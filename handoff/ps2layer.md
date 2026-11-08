# PS2 layer hand-off (alch172; units `alchemy_23DC20` to `alchemy_261EF0`)

Read `docs/matching-log.md` "## alch172", "## alch168" and "## alch152". Compiler: 3.0.3-020716,
`-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 has the GS register mirror map (alch150), the packet
cursor/limits (alch151, alch152), the render-list handle and the 0x240FA0 upload (alch168), 0x23DD00/0x24DA70 (alch172).

## This lane
- No new exact functions. `func_0023DD00()` now takes no arguments (both callers leave a0/a1 unset for it).
- Rows updated: `func_00240FA0`, `func_0023E8F0`, `func_0023FE30`; new row `func_0024DA70`.

## Levers that work
- `func_00240FA0`: a `static inline` upload helper with a `bool` buffer parameter, called with the int `dual`,
  reproduces the game's second `sltu` (139, `build/alch172/b1.txt`), but equiv_check WARNs on the `andi 0xff`, so
  src keeps alch168's 147 draft. Shows the original had a bool conversion there.
- `func_0023E8F0`: a value held in v0 through the body gives the game's registers exactly (trial only).
- Packet writers: `if (!(s->_30 < s->_28)) { if (D_0047A4D0) func_00244560(); else func_00244ED0(n); }`, plain
  `int* p = (int*)D_0047A5A4->_30;` stores; `extern unsigned char X[];` for `lui`/`%lo` byte globals (pending ruling).

## Open targets, in order
1. `func_00240FA0` (147): find why the game keeps `dual * 4` and rebuilds `&D_00474410[dual]`; then the `andi 0xff`.
2. `func_0023E8F0` (9): a natural value live in v0 (row).
3. `func_0024DA70` (43) and 0x240FA0's loop share one cursor-stepping shape (s0 += 0x14/+8 with a0/a1 = s0 +- 4,
   no folded offsets): finding it may fix several writers (`func_0024D8E0`, `func_0024DB90` look the same).
4. `func_0023FE30` (row: no fall-through delay-slot fills in this function only), `func_0023E920` (row, not retried).
5. Writers in 246400: `func_00248680`, `func_0024C220`; then `bash build/alch172/fresh.sh 150 60`.

## Skip
- `func_00241C40`, `func_0025EDC0` (alch168 reasons), `func_0024A720` (1712 words). alch150's list: `func_00245F70`,
  `func_0023FC10`, `func_00260B90`, `func_002468E0`, `func_002454F0`, `func_00259480`, `func_00241EB0`,
  `func_00258D90`, `func_00244BE0`, `func_00261A50`, `func_0025DA50`, `func_00260350`, `func_00261070`,
  `func_0024E050`.

## Tooling notes
- The guard refuses compound git lines, heredocs, `( ... )` subshells and awk programs: use Write/Edit and plain commands.
- `build/alch172/reguard.py UNIT BLOCKS` replaces an existing NON_MATCHING region (alch168's `guard.py` nests a
  second copy inside it). A block for a guarded function holds only the function text, not the `#ifdef` lines.
