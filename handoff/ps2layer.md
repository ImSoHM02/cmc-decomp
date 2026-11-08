# PS2 layer hand-off (alch168; units `alchemy_23DC20` to `alchemy_261EF0`)

Read `docs/matching-log.md` "## alch168" and "## alch152". Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`,
`-lang c++`. Handbook §2.9 has the GS register mirror map (alch150), the packet cursor/limits (alch151, alch152) and
the render-list handle and the 0x240FA0 upload (alch168).

## This lane
- Exact and linked (2, alchemy_241750): `func_00244D50`, `func_00244DA0`. The render-list functions now take the
  handle types igPsx2VertexStream stores (int handle, `unsigned char*` buffer/header) and convert to `Ps2Node18*` in a
  local. Draft in src with a row: `func_00240FA0` (147 diffs).

## Levers that work
- A parameter of the stored type converted to the node pointer in a local changes the register allocation (it fixed
  both 0x244D50 and 0x244DA0). s-registers go to locals in declaration order, parameters after them.
- Packet writers: `if (!(s->_30 < s->_28)) { if (D_0047A4D0) func_00244560(); else func_00244ED0(n); }`, plain
  `int* p = (int*)D_0047A5A4->_30;` stores; `func_00244ED0`'s argument is the buffer number (`D_0047A5A0[n]`).
- One-byte globals addressed with `lui`/`%lo`: `extern unsigned char X[];` (ruling pending). Separate symbols inside
  one record: declare each at its own symbol. `__int128` gives `lq`/`sq`.

## Open targets, in order
1. `func_00240FA0` (23DC20, 147): row's next step (where the second `dual != 0` comes from).
2. `func_0023E8F0` (9 diffs, registers only with `int i = D_0047A9D0;`): row.
3. `func_0023FE30` row: what keeps delay slots unfilled.
4. Writers in 246400: `func_00248680`, `func_0024C220` (large), then `func_0023E920` (row), then
   `bash build/alch168/fresh.sh 150 60` (fresh candidates under 100 words are mostly on the skip list).

## Skip
- `func_00241C40`: its row's next steps are a codegen-only pointer-local set (refused) or a read the game does
  before the calls; needs a new idea. `func_0025EDC0`: `_0B0` as `Ps2GsReg ._v` is the same 46.
- `func_0024A720` (1712 words). alch150's Skip list still holds: `func_00245F70`, `func_0023FC10`, `func_00260B90`,
  `func_002468E0`, `func_002454F0`, `func_00259480`, `func_00241EB0`, `func_00258D90`, `func_00244BE0`,
  `func_00261A50`, `func_0025DA50`, `func_00260350`, `func_00261070`, `func_0024E050`.

## Tooling notes
- The guard refuses compound git lines, heredocs that write files, `( ... )` subshells and `cd ... && git`: use the
  Write and Edit tools for blocks and docs, and plain single commands.
- try.sh's `//== @head` lands before the unit's own types; put declarations that need them inside the function
  block instead (guard.py then keeps them inside `#ifdef NON_MATCHING`).
- `guard.py UNIT BLOCKS` puts non-exact blocks in as NON_MATCHING; `try.sh --keep` only exact ones.
