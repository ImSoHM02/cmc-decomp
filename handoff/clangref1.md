clangref1 (2026-11-20): clang 18 as a reading tool for field renames, nesting folds and layout checks.
Tools: `tools/clangast.py` (parse, cache in build/clangast/), `tools/fieldref.py` (uses, `--rename`, `--path`,
`--compare`, `--layout`), `tools/clang_shim.h`; docs/building.md "Field references from clang", docs/toolchain.md
"Parsing CodeWarrior code with clang". All 56 game/CW units parse; 2 keep errors (game_300F70's retyped block-scope
externs, game_32B1C0's `__destroy_arr` call); one member expression is lost (game_300F70:459).
`--compare`: 41/43 field rows give identical spans; the 2 others rename.py refuses (CardForm `cost`, UnkMsgKey
`value` accesses it cannot type) and clang is right on both. No span where the tools disagree on a rename.
fold7 target 1 dry run: build/clangref1/campose_dryrun.txt, 91 edits in 7 units (pose 39, pos 25, distance 9,
saved 8, unk80 3, savedPos 3, savedDistance 3, savedUnk80 1), no refusals; a text scan finds every other
`.pose`/`.pos`/`.distance` is StageEntry, UnkTransform, ScriptState or another record. The mapping assumed
`unk80` -> `cur.pos.w` and `saved` -> `saved.pose`: the fold lane picks the CamPose member names and rereads those.
`--layout` (build/clangref1/layout.txt): every offset comment matches clang except polymorphic classes (Track,
TimedTrack, AnimTrack: clang's vptr at 0). Size comments larger than the view: UnkBattleSave (0x160 vs 0x2868),
UnkBattleState (0x2678 vs 0x2868), BoardMarker (0x5C vs 0x80), Anim2DResSlot (4 vs 0x10), BlockHeap (0x24 vs 0x2C),
UnkEffect (0x4034 vs 0x403C): prefix views or wrong comments, to read.
Open, in order: 1. run the fold with `--path`, then `--layout` on the folded headers; 2. teach rename.py to call
fieldref for rows it refuses on untyped accesses; 3. a MWCC-style vptr placement for --layout's polymorphic classes.
Scripts: build/clangref1/textcheck.py WT name ... (text accesses vs clang), coverage.py WT (text accesses with no AST node).
