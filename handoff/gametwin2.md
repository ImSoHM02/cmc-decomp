# gametwin2 hand-off

Branch `worktree-agent-gametwin2`, from `de96d65c`.

## Done (exact, bare)
- `func_002AB710` (game_2A7270), `func_002B3100` (game_2B2C00), `func_002AFB80` (game_2AB7A0),
  `func_002B2A60` (game_2AFC10), `func_00335730` (game_32E630).

## What worked
- Deleting destructors: the twin's shape (`if (p) { body; ref.~igRef() per member, reverse
  order; if ((s16)flags > 0) func_0014F780(p); } return p;`). Where the shared struct has `void *`
  fields at the reference offsets, a unit-local view with `igRef<igObject>` members
  (`UnkCamStrip`, as game_2B2C00's `UnkStrip2B3`).
- A body using `igRef` needs a braced `extern "C" { ... }` right after it: moving a later
  function's prototype there (`func_002B3840` in game_2AFC10) is enough.
- `similar.py` pairs freshly matched destructors with the next ones: re-run it on the
  remaining deleting destructors (`func_002B49A0` row 698 is a nop case).

## Open, in order
1. `func_003A9260` (game_3A63C0): row "counts `info->bits10.bit6` down", 6 diff best; tries (a)-(d)
   listed there. Next: store through `actor->info->bits10.bit6` with (b)'s `s32 count`.
2. `func_002C50E0` (game_2C3500): known difference 20 (new row); blocks in `build/gametwin2/f1.txt`.
3. `func_002AFAA0`, `func_003330F0`, `func_002B0870`: parked rows (switch bias lui/ori/add;
   inlining needs `-inline auto`); nothing new tried.

## Avoid
- `func_002AFB60` (the array thunk; needs the unit's statics in C, row 214).
