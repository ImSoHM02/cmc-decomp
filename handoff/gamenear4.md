# gamenear4 hand-off

Branch `worktree-agent-gamenear4`, from `4b6faf20`.

## Done (exact, bare)
- `func_0034A4F0` (game_34A070, 119 words): `u16 width1;` declared first, `s32 msg;` after `font`.

## What worked
- A colouring dump (`tools/mwdump.py`, `mwdump_read.py`, then `--sim --what renum:vA:vB --target ...`)
  names the renumbering a colouring miss needs before any spelling is tried. In game_34A070 the
  s-registers go in descending virtual-register number and named locals are numbered
  first-declared highest, so declaration order sets them.
- `build/gamenear4/ovr.py UNIT FUNC TAG OUT` writes a `--src-override` file for a dump of a variant.

## Open, in order (rows in `docs/hard-functions.md`)
1. `func_002C2420` (game_2BFB00, 2 diff): the game's operand shape is only reached by the `(s16)`
   fourth argument; find what makes code selection evaluate the shifted byte first there
   (casts on arguments 2 and 3, in a dump).
2. `func_002F6B20` (game_2F5850, 2 diff): arguments evaluated right to left at code selection;
   needs the `lw` created first at the second call. Try a second argument already in a register.
3. `func_00376870` (game_373860, 7): `fa` must be numbered between `ra` and `fb`; numbering
   follows neither declaration nor definition order here. Find the numbering rule in a dump.
4. `func_00373130` (game_36EB00, 6 words): `sound` must be numbered below the parameter `req`;
   compare `func_0035A3A0`'s dump.

## Avoid
- `s32` locals for the `func_002C2420` sums (19 diff); `f32`/`u16`/`s16` locals (9).

