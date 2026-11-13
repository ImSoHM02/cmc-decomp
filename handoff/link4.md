# link4 hand-off

Lane: write the dead-stripped users (ruling stripped1) that place the bare copies in
alchemy_1169E0 (5) and alchemy_1DDC30 (13). Bare count 42 -> 42; no source changed; full build OK.

Result: no group meets stripped1. Read `## link4` in docs/matching-log.md and the (link4) sub-bullet
under link1 in docs/matching-notes.md.

What was learned:
- The missing `instantiateFromPool` next to each group is not the user. Written in the siblings'
  exact form (igMorphInstance, scratch) it goes to `.dead` and moves nothing: it uses no igRef.
- The units' surviving igRef field accessors (`return attr->_field;` as `igRef<T>`) emit no
  destructor copy, so no attested accessor can place a `__dt__` copy.
- Copy runs read backwards give the user's marking order. 1DDC30 before igSceneInfo is an
  out-of-line constructor of a class `: igGroup` with `igRef<igTexGenMatrixAttr>` then
  `igRef<igColorAttr>`; a scratch class of that shape moves the two destructor copies into place
  (`build/link4/scratch_scene.py`). No registered class has those members: a whole stripped class.
- 1169E0's four are igEventTracker's members in destruction order, then igStringObj; 1DDC30's
  RenderListAttr + igGeometry dtor pair is an igGeometry-subclass destructor; igUserInfo's dtor +
  getStaticMeta points to a stripped igUserInfo subclass.

Open, in order:
1. A ruling on writing whole stripped classes (not covered by stripped1). Without it the 18 stay
   bare.
2. Not this lane's: 1027D0's five (tmpl4), 1911B0's two and 1DDC30's three with assembly users.

Avoid: re-testing instantiateFromPool or plain field getters as users.
Scripts (gitignored, build/link4/): pred.py, textorder.py, where.py, rep.sh, lost.py, unlink.py,
scratch_scene.py, addlog.py.
