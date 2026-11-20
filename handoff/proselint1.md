# proselint1 hand-off (prose check for comments and docs)

Done: `tools/proselint.py` (docs/building.md "Prose check"; `--list` gives each check's measured
precision) and the Naming line in docs/contributing.md. Fixed: 10 comments that restated their
function's name or were a leftover `@name` marker, 7 stale type names in 6 places (two comments, the handbook,
three hard-functions rows), and contributing.md's three rule lists without bold labels.

Open, in order:
- bold-lead (off by default) still finds 19 lists, all reference lists keyed by topic
  (building.md 48, compiler-id.md 163-806, game-engine.md 110 and 1057, matching-notes.md 336,
  units.md 231 and 306, recut-study.md 14 and 50, alchemy-classes.md 11, recon.md 20). Rewrite
  them only if the owner counts topic-keyed lists as the tell.
- hard-functions.md:200 names `UnkSingleton` (now Image2DBank) in game71's record of what it
  tried; left as history.
- Out of scope here, stale names in tools/README-gates.md (58, 79, 179, 243) and
  tools/mwcc_patch/README.md (91).
- game_36EB00's `UnkSoundReq` is the file request of the 2D animation player (read17), not a sound
  request: a type rename for the next read lane. game_2D9980 gives script_op_actor_fade_color and
  script_op_4158D8_1 the same comment; check whether they are twins.
