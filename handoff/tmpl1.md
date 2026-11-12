# tmpl1 hand-off (list templates' tail order)

State: build byte-identical; 1C9820's 37 tail copies link from C; bare 152 -> 115.

What works
- `include/alchemy/igDataList.h`: `igTDataList<T>::vfunc44` passes `igTDataList<T>::vfunc54()`
  (splits each unit's igTDataList members into a `vfunc54` run and a reversed `vfunc44` run);
  `template <class T> class igTDataStack;` and `template <class T> class igTObjectList;` forward
  declarations ahead of igTDataList (template groups come out in reverse order of first
  declaration). Tail order now: TNOL, TDL vfunc54, TOL, TDS, TDL vfunc44, as in every original.
- Per unit, instance order = include order: put the headers first (before the
  `alchemy_twins.py` block, with a comment) in the reverse of the original's emitted order per
  template (the `vfunc44` run is in instantiation order). 1C9820 is the worked example.

Open targets, in order
1. alchemy_1169E0 (tail 0x18D160-0x18D510): TNOL Thread, Context; TDL from the vfunc44 run
   (c, i, l, Ui, Us, s, Uc, f, d, Pv; StringRef's vfunc44 is mid-unit at 0x18C8E0, so it is
   instantiated first); TOL in the reverse of 0x18D230-0x18D350. Only when no other lane
   holds the unit.
2. alchemy_1DDC30 (tail 0x238360-0x238560): TNOL Node, Transform, AttrStackManager,
   RenderPackage; TOL in the reverse of 0x2383B0-0x238550.
3. Copies at inner file ends of multi-file units stay (link2: unit splits first).

How to check: delete the unit's tail INCLUDE_ASM lines, rebuild only the object, list it
(`build/tmpl1/obj.sh`, adapt the unit), compare with `build/tmpl1/otail.py FIRST LAST`, then a
full build; `build/tmpl1/diffs.py` lists byte runs on a FAIL (others units' tails can move).

Avoid: igTObjectList::vfunc58 out of class (no effect); including TOL headers before TDL
headers (no effect on group order); vfunc54 out of class (pairs come back, order1 t18).

Rows: hard-functions 1C9820 tail row (done); matching-log "## tmpl1"; matching-notes order1
bullet (last sub-bullet). Ruling asked: a template forward declaration placed for codegen.
