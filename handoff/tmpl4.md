# tmpl4 hand-off

Lane: alchemy_1027D0's template tail (13 bare copies, 0x116460-0x1165C0) and the mid-unit
`vfunc44<igObject*>` (0x10FC20). Bare count 42 -> 42. Full build byte-identical at the head.

Done (kept):
- alchemy_1027D0.c has an include block before the alphabetical one (igAttrList ...
  igBlendMatrixPaletteAttrList). With the 13 tail lines cut (`build/tmpl4/cut.py FILE 116460
  1165C0`), the object's weak copies are the original's 13 in order. The lines stay because
  the copies land after `func_00116960`, while the original has 0x1165F0-0x116960 after them.

Found (not kept):
- An in-class virtual is deferred: it comes out after every written function and asm piece,
  ahead of the template groups. `igObjectList::vfunc34` in class lands after `func_00116960`
  and the full build fails from 0x116330. So the original's run 0x115B80-0x116450 (getMeta
  and setters, which our C writes out of line in order) is deferred output as a whole.
- Both `vfunc34` in class: deferred order is igObjectList::vfunc34, vfunc44<igObject*>,
  igNonRefCountedObjectList::vfunc34. 0x10FC20 needs a user after `func_0010FC10` that the
  image doesn't have: link3 group 1 (ruling pending).
- `func_00116490` is a non-virtual `igTDataList<igObject*>` member declared after `vfunc54`
  (its place in the original's igTDataList group), reached from deferred code. Name unknown;
  not renamed.

Next (in order):
1. Move the whole inline-virtual run into its classes at once (IG_DECLARE_META's getMeta is
   shared by every unit: check how other units' tails react), compare the deferred order with
   `build/tmpl4/otail.py 115B80 116460` on the object listing before any full build.
2. After-tail: igRef destructors 0x1165F0-0x1167F0 as file-scope globals (order2), igThread
   `vfunc84`/`vfunc7C` and `igDataList::getStaticMeta` in class; then cut the 13 lines.

Rows: docs/hard-functions.md "template tail `0x116460`" (1027D0); matching-log "## tmpl4";
matching-notes order1 sub-bullet "(tmpl4)".
Scripts (gitignored, build/tmpl4/): textorder.py, pred.py, rep.sh, lost.py, otail.py, cut.py.
