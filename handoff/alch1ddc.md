# alchemy_1DDC30 hand-off (after alch339)
Scripts: `build/alch339/` (apply.py, guard.py with R set; mkov.py builds a src override for
mwdump from a blocks file; docs1.py/docs2.py write rows and log lines; twinfind.py). Copy
them, then set R with the Edit tool.

Done in alch339
- func_001FDFB0 (540 bytes) exact: igAnimationCombiner hierarchy set-up. Lever: the cache
  matrices' column clear through a walking pointer (`m->m[0][3] = 0.0f; ...; m++;`), not `[i]`.
  `func_0015B640` (memory-ref field allocate, igResult by hidden pointer) is declared just above
  it; the fields are passed as `(igMemoryRefMetaField*)igAnimationCombiner_k_...`.
- igShaderData::vfunc5C (544 bytes) exact: vfunc74's three object-list clears + `_dataPumps = NULL`.
- func_002018D0 (444 bytes) guarded, 8 diff, registers only (row). New inline sorted search:
  `igTDataList<T>::findSorted(T v)` -> `findSorted(const T*)` and
  `igTNonRefCountedObjectList<T>::findSorted(T* item)` -> `findSorted(&item)` ->
  `igTDataList<igObject*>::findSorted(*item)`. The two `&` levels give the target's two frame
  copies of the key; `_count` read twice (no local) and `||` for the after-loop test match.

Open targets, in order
1. func_002018D0 row: `_Meta` (a CSE temp, r50 in the dump) must colour before the unit's list
   loads. Try a spelling that makes the list loads CSE temps, or ask for an inline getClassMeta.
2. func_001FECE0 (136 instr): pool frees through func_0022B060 (D_00473BD8 and D_00473BC0),
   igTObjectList's inline removeAt(0) style removal (removeAt at igObjectList.h:87), a bone-info
   reset through func_001FEFB0/EF30/EF10/EF00 (field set helpers at 0xC/0x10/0x14/0x24);
   none of these callees has a prototype yet. Returns `bool` (0 when the state list is empty).
3. func_002082C0, func_00232410, func_00204D80, ... (cands_range 100-256).
4. igEnvironmentMapShader2 vfuncC4/C8/A8/B8.
5. func_00201A90 / igCommonTraversal::vfunc54 colouring dump (brief item 3; not reached).

Skip: as alch336's list (alch252's list, func_00219930, func_0022D670, func_0021E480,
func_00222F90, func_002194F0, igGroup::vfunc40, func_0020B8F0, func_00225B90, func_0021CA90,
func_00214650, func_0022AC30) and every row.
Constructs for a ruling: the findSorted chain (three inline levels across igTDataList and
igTNonRefCountedObjectList); the walking matrix pointer in func_001FDFB0.
