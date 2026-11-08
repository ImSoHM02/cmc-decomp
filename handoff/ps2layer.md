# PS2 layer hand-off (alch152; units `alchemy_23DC20` to `alchemy_261EF0`)

Read `docs/matching-log.md` "## alch152" and "## alch151". Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`,
`-lang c++`. Handbook §2.9 has the GS register mirror map (alch150) and the packet cursor/limits (alch151, alch152).

## This lane
- Exact and linked (1): `func_0023F0C0` (23DC20). Drafts in src with rows: `func_0023FE30` (132 diffs, branch
  layout), `func_00241C40` (27 diffs, s-register order).

## Levers that work
- Packet writers: `if (!(s->_30 < s->_28)) { if (D_0047A4D0) func_00244560(); else func_00244ED0(1); }`, plain
  `int* p = (int*)D_0047A5A4->_30;` stores, `D_0047A5A4->_30 = (unsigned int)p + 0x30;`.
- One-byte globals addressed with `lui`/`%lo`: declare `extern unsigned char X[];` (a scalar goes gp-relative under
  `-sdatathreshold 1`). Ruling pending.
- Separate symbols inside one record (`D_0047A434`/`D_0047A436`, `D_003F8C78`/`7A`/`7B`): declare each at its own
  symbol so the relocations name it.
- `__int128` gives `lq`/`sq`.

## Open targets, in order
1. `func_00241C40` (241750, 27 diffs, register-only): row's next step (pointer locals, or p read after the calls).
2. `func_00240FA0` (23DC20, 164): writer loop with the flush; `func_00244ED0` called with no a0 set here.
3. `func_0023FE30` row: what keeps delay slots unfilled (try an inline helper with its own `return`).
4. Writers in 246400: `func_00248680`, `func_0024C220` (large), then `func_0025EDC0`, `func_0023E920` (rows), then
   `bash build/alch151/fresh.sh 150 60`.

## Skip
- `func_0024A720` (1712 words). alch150's Skip list still holds: `func_00245F70`, `func_0023FC10`, `func_00260B90`,
  `func_002468E0`, `func_002454F0`, `func_00259480`, `func_00241EB0`, `func_00258D90`, `func_00244BE0`,
  `func_00261A50`, `func_00244D50`, `func_0025DA50`, `func_00260350`, `func_00261070`, `func_0024E050`.

## Tooling notes
- The guard refuses compound git lines, heredocs that write files, `sed -i` with a variable path and `mkdir ... &&`
  chains: use the Write and Edit tools for blocks and docs.
- `guard.py UNIT BLOCKS` puts non-exact blocks in as NON_MATCHING; `try.sh --keep` only exact ones.
- try.sh's @head may redeclare globals already declared further down; remove the duplicates after `--keep`.
