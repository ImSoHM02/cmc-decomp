# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `remain.py`
(copy the .py/.txt tools from worker_tools/alch366 or alch363; set R in apply.py and guard.py).
PS2 layer 23DC20..261EF0 is out.

alch366 (log "## alch366"): one linked, one guarded.
- Exact: igPsx2VisualContext::vfunc3FC (1012 bytes). `UnkPsx2Counters` (57 `long long`) for
  D_004721B0 / D_00472380, copied as 57 element assignments (`build/alch366/gen3fc.py`): a struct
  assignment gives an lq/sq loop, a for loop is not unrolled. objdiff pairs the `sym + off` relocs.
- Guarded: func_001C3E40 at 8 diff (row): arg0 load order in the two loop calls, and a stray
  split label D_003B3970 (= D_003F3970 - 0x40000) on the first table address.
- vfuncB0: one more try (member-wise igVec3uc copies), 86 diff; still `&v.y` hoisted. Left.

Open targets, in order
1. igPsx2VisualContext vfunc400 (0x1C0590, ~740 words): reads UnkPsx2Counters deltas
   (`cur - prev` to float, `__floatdisf`) in a 60-case sparse switch; struct is in place above it.
2. func_001DC8D0 (213, colour pack, 7-case jtbl): find the initialiser of D_004373E0/F0 first.
3. The 257..500 list: `cands_range.py alchemy/alchemy_1911B0 1911B0 1C9820 257 500`, then 1C9820.
4. Rows: vfuncAC, func_001A7020, func_001C3E40 (docs/hard-functions.md), then func_001A3C90,
   func_001D43A0.

What worked
- For a copy the target writes out doubleword by doubleword: the element assignments in order.
- An inline that re-reads the format (`texturePsm(entry)`) as its own statement before the call,
  and the list element read after it: MWCC otherwise hoists the element load above the call.
- `igPsx2TexEntry::_38` is now `igRef<igImage>*` (copy-assign computes the slot first).

Avoid: heredocs, `python -`, shell chains, `sed` with a variable in a worktree command.
Skip: as the alch366 brief's Skip list; vfuncB0 until someone has a new idea for `&v.y`.
Rows to read: func_001C3E40, vfuncAC__20igVertexArray2HelperFii, func_001A7020.
