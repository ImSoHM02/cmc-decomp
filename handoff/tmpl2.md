# tmpl2 hand-off (template tails of alchemy_1169E0 and alchemy_1DDC30)

State: build byte-identical; include blocks committed in both units; no tail copy linked; bare 115.

What is in place
- Each unit has an include block before its `alchemy_twins.py` block, giving every typed list
  template's instances in the reverse of the original's emitted order. With the tail
  `INCLUDE_ASM` lines deleted, the object's tail order is the original's (1DDC30 exactly,
  1169E0 except `igTDataList<igStringRef>::vfunc54`).

What blocks the rest
1. Both units have asm functions after the template tail (1169E0 `func_0018D540`; 1DDC30
   `func_00238590`, `func_00238610`, `func_00238690`, `func_00238710`), igRef-style deleting
   destructors with no reference. As `INCLUDE_ASM` they come out in source order, ahead of
   every deferred template copy, and land at the tail's first address. Our C emits no igRef
   copy after the tail. Next: find what C makes MWCC emit an igRef destructor after the
   template instances (a destructor first needed by a deferred inline/template member, or a
   class whose implicit destructor is generated at the end), then delete the tail lines.
   Seen in 1169E0: our weak `igRef<igPsx2File>` destructor already comes out in the deferred
   phase (after the last source function, before the TNOL group), although its users are
   mid-unit and igRef is declared before the list templates; the original has one after
   the vfunc44 run instead. Find out why it is deferred, and what decides its place there.
2. 1169E0: StringRef's `vfunc54` comes out alone ahead of the TNOL group, not at 0x18D220.
   Deleting `func_0018C8E0` (its `vfunc44`) lands that `vfunc44` mid-unit like the original,
   but the `vfunc54` stays early. Look at why: it is the only list whose `vfunc44` is used by
   compiled code mid-unit (igStringRefList::vfunc34).

How to check
- `build/tmpl2/cut.py UNIT FIRST LAST` (1169E0 18D160 18D510; 1DDC30 238360 238560) deletes
  the tail lines; `build/tmpl2/obj.sh UNIT 50` lists the object's tail; then a full build and
  `build/tmpl2/diffs.py`, and `build/main.map` for where the asm functions landed.
- Copy the scripts from `build/tools-shared/worker_tools/tmpl2/` if the orchestrator saved them.

Rows: hard-functions 1169E0 and 1DDC30 tail rows; matching-log "## tmpl2".
