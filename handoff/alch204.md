# alch204 hand-off

Units `alchemy_1911B0` and `alchemy_1DDC30`. Read `docs/matching-log.md` "## alch204" and the hard-functions row of
`func_001B40C0`. Blocks in `build/alch204/` of the alch204 worktree (gitignored): `b1.txt` (the CLUT pool @head and
both bodies), `b3.txt` (func_001B40C0 without the `list` local), `rows.py` (the row edits). Run with
`tools/lane/try.sh UNIT BLOCKS`.

Done (exact, unguarded):
- `func_0022EA60`: `if (!node->hasMeta(igNode::_Meta))` with the new inline `igObject::hasMeta(igMetaObject*)`
  (`return getMeta() == meta;`, the argument loaded before the vcall).
- `func_001B3950`: frees every used CLUT handle from the top down, then the pool. The loop guard is `i > -1`
  (`slti`/`beqz`); `i >= 0` gives `bgez`.

New in `alchemy_1911B0.c` (after the includes): `igPsx2ClutList`, the pool behind `_pClutList` (header as
igPsx2MediaHandlePool: count, free capacity, free count, free ids, slots) with `isUsed(int handle)` (in range and not
on the free list) and `at()`; `igPsx2ClutSlot` (igPsx2ClutEntry with word 0x8 typed `Ps2ListNode*`). The two CLUT
structs could be merged once func_001B37A0's caller is typed. `_pTexList` and the Buf/Light lists share the header;
`isUsed` probably fits them too (func_001B3A40, freeTexture).

Open, in order:
1. `func_001B40C0` (guarded, 7 register diffs: slot/texture s1/s2 swapped). Row: try the free as a slot inline, or a
   register dump.
2. triage2's `protos.py` list smallest first (regenerate with `tri3.py`/`sub3.py` from `build/alch204/report.json`);
   `func_001B3A40` and `func_001B3BE0` sit next to the done ones and likely use `isUsed`.
3. alch199 category 2 (open unwritten members under 400 bytes, smallest first).
4. `vfunc94__10igGeometryFv` (one attempt: `while`, `int` index against the unsigned count). Untried here.
5. `vfunc80__6igNodeFP6igNode`, `findBinding`: dump lane.

Avoid: heredocs, compound shell lines, and running two try.sh at once (the second refuses on the `.orig` file).
Python `Path.write_text` writes CRLF on Windows; use `newline=""` or strip with sed.
