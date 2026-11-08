# PS2 layer hand-off (alch151; units `alchemy_23DC20` to `alchemy_261EF0`)

Read `docs/matching-log.md` "## alch151" and "## alch150". Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`,
`-lang c++`. Handbook §2.9 has the GS register mirror map (alch150) and the packet cursor/flush (alch151).

## This lane
- Exact and linked (1): `func_0023F310` (23DC20). Drafts in src with rows: `func_0025C070` (2 diffs, gate proposal
  `handoff/alch151-gate-proposals.txt`), `func_00244560` (8 diffs). Rows only (bodies out): `func_002412A0`, `func_002525C0`.

## Levers that work
- Packet writers ending in the flush: `if (!(s->_30 < s->_28)) { if (D_0047A4D0) func_00244560(); else func_00244ED0(1); }`.
  `func_00244560` has no parameters. Writers return what the asm leaves in v0 (`func_0023F310` returns 1).
- 31-bit DMA tag address fields: a bitfield `addr : 31` in a union over the word gives `dsll32`/`dsrl32`.
- A constant passed as `li a1,128` to a `char` param: the callee's param is `unsigned char`.
- From alch150: GS setters need the context struct's bitfields; `Ps2GsReg` for `ld`/`sd`; `volatile` on semaphore ids.

## Open targets, in order
1. `func_0023FE30` (137, 23DC20): the same flush tail as `func_0023F310`, plus a qword-copy loop (`lq`/`sq`, needs a
   128-bit type) and a GIF tag `sh`/`sb` into `D_003F6D00`/`D_003F6D02`. Start from `func_0023F310`'s block (b1.txt).
2. Writers with the same flush: `func_0023F0C0`, `func_00240FA0`, `func_00241C40`, `func_00248680`, `func_0024A720`,
   `func_0024C220` (grep `func_00244560` in asm). `func_002525C0` row: pointer steps not folded, try struct writes.
3. `func_0025EDC0`, `func_0023E920` (rows), then `bash build/alch151/fresh.sh 150 60`.

## Skip
- alch150's Skip list still holds: `func_00245F70`, `func_0023FC10`, `func_00260B90`, `func_002468E0`, `func_002454F0`,
  `func_00259480`, `func_00241EB0`, `func_00258D90`, `func_00244BE0`, `func_00261A50`, `func_00244D50`, `func_0025DA50`,
  `func_00260350`, `func_00261070`, `func_0024E050`.

## Tooling notes
- The guard refuses compound git lines, heredocs that write files and `cd && python script` lines: use the Write and
  Edit tools for blocks and docs.
- `guard.py UNIT BLOCKS` puts non-exact blocks in as NON_MATCHING; take a draft out if the gates flag it.
- Run `tools/unguard_loop.sh UNIT build/<lane>/report.json` after the gates.
