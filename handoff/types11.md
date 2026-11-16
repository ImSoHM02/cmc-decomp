# types11 hand-off (2026-11-17)

Branch worktree-agent-types11. Details: docs/matching-log.md "## types11 (2026-11-17)".

Done: `UnkStageEntry.track` is `UnkTrack *` (stage.h); the `UnkEntryTrack` views are gone from
game_2C3500, game_2CB350, game_2D9980, game_35A5E0, game_39B9F0; `UnkTrack::unk9C` is `f32`.
`UnkLight` (game_32E630): `ref34` is `igRef<igLightStateAttr>`, colours `igVec4f`; the guarded
`func_00335300` has no casts (93.5%, unchanged).

Open, in order:
1. `UnkTrack::color` (0x40) should be `UnkColor`: game_35A5E0 `func_00360D70` (guarded) copies it
   as a 4-byte struct; with `u8 color[4]` it fell 97.8% -> 60.7% (row in hard-functions.md).
   Move `UnkColor` into a header track.h includes (drop the copies in game_2BFB00, game_2CB350,
   game_35A5E0), change game_32E630 `func_00331060` and game_337FF0 (~line 250, `color[3]`) to
   `color.a`, then put back `board->colors[i] = track->color;`.
2. `func_002C26B0` is an out-of-line copy constructor: scratch build/types11/vt.c gives the
   game's `func_002C25C0` word for word with class `X` (inline `X(const igVec4f &)`, out-of-line
   `X(const X &)`), `X copy(*pos);` and a by-value `X` to `func_002C2630`. Needs the rename
   `func_002C26B0` -> `__ct__<n>XFRC<n>X` first (orchestrator). Open tension: `func_002C24B0`
   passes the copy's return straight to `func_002C25C0` (vt2.c: a by-value param drops the
   inline copy). game_2E7D50's `func_002EFEC0`/`func_002F0080` (implicit copy ctors) after that.

Avoid: nothing new.

Scripts: build/types11/chk.sh UNIT... (objdiff + full objects, scores vs report_start.json),
fz.py REPORT FUNC..., dropview.py, rows.py, docs.py; scratch compiles vt.c, vt2.c.
