# tmpl5 hand-off

Lane: alchemy_1027D0's inline-virtual run (0x115B80-0x116450) into its classes, so the template
tail (13 bare copies, 0x116460-0x1165C0) can link from C. Bare count 42 -> 42; no source or
header committed (research). Experiment: `build/tmpl5/run_inclass.patch` (gitignored; applies on
8605b08d; includes the 13-line cut and a scratch `IG_DECLARE_META_INLINE` macro in igObject.h).

Found:
- The run is 69 `getMeta` plus 36 setters/small virtuals (list in matching-log "## tmpl5").
  All moved at once, the object's deferred run comes before the template groups in the
  original's order, except:
  1. `getMeta__10igAttrPoolFv` missing: igAttrPool's key function `vfunc30` is NON_MATCHING
     (asm in the build), so the C emits no igAttrPool vtable. Blocks the full build.
  2. `getMeta__11igVec3fListFv` and both `igTDataList<igVec3f>` copies missing: igVec3fList is
     all-inline and nothing in our C needs its vtable; the original has `__vt__11igVec3fList` in
     1027D0's `.vtables`.
  3. Last four: ours ImageMipMapList, ObjectList::vfunc58, DataList, NamedObject; original
     DataList, ImageMipMapList, NamedObject, ObjectList::vfunc58.
  4. igGeometryAttr1_5: declare `vfuncA4` before `getPrimLength` (checked: fixes their order).
- Rule: deferred inline virtuals come class by class in vtable order (own members in declaration
  order, then inherited ones not yet emitted). Vtable order: classes with an out-of-line virtual
  at that function; all-inline classes at the end, reverse first use (the lists are exactly the
  reverse of their `instantiateVtable` order). `build/tmpl5/vtorder.py OBJ` lists them; compare
  with the `dlabel __vt__` lines of `asm/data/alchemy/alchemy_1027D0_vtables.data.s`.

Next (in order):
1. Match `igAttrPool::vfunc30` (hard-functions row "vfunc30__10igAttrPoolFb").
2. Find the original's first use of igVec3fList's vtable: between igImageMipMapList's and
   igModelViewMatrixAttrList's `instantiateVtable` (our .c lines 1336-1850; asm there:
   `func_00106D50`, igRef copies `0x107DB0`-`0x107EB0`). That may also fix item 3.
3. Then apply the patch, replace the scratch macro by a ruled in-class getMeta form, full build,
   `lost.py` on a fresh report.
4. After-tail (0x1165F0-0x116960): igRef destructors as file-scope globals need sinit2's config
   steps (drop the `_init`/`_ctor` pieces, destructor names) - an orchestrator/config lane.

Rows: docs/hard-functions.md "template tail `0x116460`" (1027D0); matching-log "## tmpl5".
Scripts (gitignored, build/tmpl5/): mv1.py, mv2.py, vtorder.py, inl.py, other.py, doc.py,
and tmpl4's textorder.py, cut.py, otail.py, rep.sh (paths set to build/tmpl5).
