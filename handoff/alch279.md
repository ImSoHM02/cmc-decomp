# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `remain.py`
(copy the .py/.txt tools from worker_tools/alch363 or alch340; set R in apply.py and guard.py).
PS2 layer 23DC20..261EF0 is out.

alch363 (log "## alch363"): two linked, two guarded.
- Exact: igPsx2VisualContext::vfunc1B4 (920 bytes; the single-colour setters' template in a row)
  and func_001C6C60 (1000 bytes; its own `coordData` local for the second half).
- Guarded: vfuncAC (igVertexArray2Helper, 4 diff: list/size load order in the igFloatList case)
  and func_001A7020 (MWCC hoists `count - 1` of the weights loop; one more saved register).
- vfuncB0 (igVertexArray2Helper byte setter): 83 diff after 3 tries, left INCLUDE_ASM. The byte
  vectors need member-wise copies without taking element addresses; igVec4uc can't take a copy
  constructor (vfunc98 passes it by value).

Open targets, in order
1. func_001C3E40 (256 words, 1911B0, igPsx2TexEntry upload; not started, no row).
2. func_001DC8D0 (213, colour pack, 7-case jtbl): find the initialiser of D_004373E0/F0 first.
3. The 257..500 list: `cands_range.py alchemy/alchemy_1911B0 1911B0 1C9820 257 500`.
4. Rows: vfuncAC, func_001A7020 (docs/hard-functions.md), then func_001A3C90, func_001D43A0.
1C9820 has no untried 100..256 candidates left (vfuncDC family and func_001DC0A0 are skipped).

Blocked (rename batch first)
- igImage vfunc80 (0x1A1BD0): igImageConvert slots 0x5C..0x80 need signatures (proposed-names,
  alch363 line). igImage slot 0x80 returns bool.
- igPsx2VisualContext vfunc3FC (0x1C0190): a 0x1C8-byte struct copy whose source and target data
  are split into one symbol per doubleword; needs one symbol each (splitter question).

What worked
- A matched sibling as the template, pasted in the target's statement order (vfunc1B4).
- A separate local per half of a function where one reused local swaps s0/s1 (func_001C6C60).
- Earlier: reference locals to a parameter's members; struct-member format word; scoped counters.

Avoid: heredocs, `python -`, shell chains, `sed` with a variable in a worktree command (refused).
Skip: as the alch363 brief's Skip list plus vfuncB0 until the byte vectors get a ruling.
Rows to read: vfuncAC__20igVertexArray2HelperFii, func_001A7020 in docs/hard-functions.md.
