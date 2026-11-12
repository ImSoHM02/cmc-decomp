# alchemy_1DDC30 hand-off (after alch412)
Scripts: `build/alch412/` (R set in apply.py, guard.py, mkblk.py, reguard.py, row.py, row2.py;
reguard.py NAME BLOCK swaps a guarded body for a block's). Run try.sh, cp, py and git as
separate plain commands.

alch412
- `func_00200570` (328 bytes) exact, bare: igAttr's getClassMeta written out inline, the
  `D_00473BF8` list (now `igMetaObjectList*`) read into a local before the inline `find(meta)`.
- `func_00208140` guarded at 21 diff (row): only key vs list/stack s1/s2 left. New header
  members in igObjectList.h: `igObjectList::insertSorted(igObject*, void*)`,
  `igObjectList::sortedFind(igObject*, void*)` and typed igTObjectList forwarders (sortedFind
  is now two levels deep; full build still identical). First parameter typed
  `igCommonTraversal*`, both callers cast.
- `func_002082C0` guarded at 49 diff (row): registers only.
- Lever: per-use casts make the compiler keep `traversal + 0x104` in s0 when an igRef list
  field is used twice through `->`; a cast local or a typed parameter avoids it.
- Avoid: an `igRef<igStringObj>` key or an `igRef<igNodeList>` stack local in 8140 (worse).

Open targets, in order
1. `func_001FCE90`, igSorter `vfunc54`, `func_00203AC0`, `func_0020CCA0`, `func_002218E0`,
   `func_0020EF40`, `func_002239D0`; then cands_range 500-1200.
2. `func_00208140` and `func_002082C0`: both want an mwdump of the vreg numbering (key wants a
   number above the list/stack temps).

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_00208140 (alch412); func_002082C0 (alch342, alch412).
