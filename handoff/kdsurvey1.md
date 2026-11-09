# kdsurvey1 hand-off (2026-11-10)

Read `docs/compiler-id.md` "Open differences ranked (kdsurvey1)" and `docs/matching-log.md` "## kdsurvey1".

Done:
- Counted the open differences over the 773 guarded functions under 100% (main `e31d0b0`),
  by hard-functions rows and gate reasons, and by loop signatures in the game's assembly.
- Probed the loop patterns on 2.3-991202, 2.3.3, 2.4, 3.0b38, 3.0b52, 3.0.3, 3.0-011126 and
  the build's `-pcrel`/`-pcrel-lc`.
- New differences 32 (load hoisted from call-free loops, 3.0-011126's back end) and 33
  (`nop` after a call block in a loop, the 3.0 builds) in `matching-notes.md`.

Findings:
- Loops with a call: the game never strength-reduces them (27 functions show it in the
  assembly); call-free loops it does. No build we have does that.
  `#pragma opt_strength_reduction off` on `-pcrel-lc` gives `func_002ADD50`'s loop minus one
  `nop` (33). The IR reduction sits in the per-loop routine with the invariant motion
  (2.3 string ref `0x4ca8e8`, 3.0-011126 `0x4dd6cb`).
- Proxy (`srmeasure.py`, unit alone with the pragma): `func_002ADDE0` exact, `func_002ADD50` and
  `func_002ADE70` off only by the 33 `nop`, `func_002ABCC0` by one swap; five worse (call-free
  loops), seventeen unchanged (C fitted to 2.3 or not counter loops).
- Unrolling (16): the 3.0 builds have the game's limits; a port is a whole IR pass.
- 20 (64-bit byte extension, 31 functions cite only it): no build reproduces it.

Open / next:
- Scratch experiment: in 2.3's per-loop routine, skip strength reduction when the loop has a
  call (the back end's own test, 2.3 `0x4a3cc0`, flag 8). Not a port: a fitted rule, owner's call.
- Port candidates from 3.0-011126: 32 (back-end pass `0x4aca70` against 2.3 `0x4a3de0`) and 33
  (pass not located).
- Find a source shape that gives 20 before porting anything for it.

Scripts (`build/kdsurvey1/`): `guarded.py SRC REPORT`, `classify.py TSV HF GATES [cat]`,
`asmscan.py TSV ASMROOT [sig]`, `pr.sh SRC CC`, `all.sh SRC`, `fn.sh BASE FUNC [CC..]`,
`xref.py EXE STRING`.
