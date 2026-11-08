# reread4 hand-off (2.3 register dumps, game code)

Base: main 2f628c3. Read first: `docs/matching-notes.md` section 4, "2.3 register rule"; log `## reread4`.

## Done
- `tools/mwdump_profiles/mwcps2-2.3-991202-ra_sd-k25-ge-hl-df-pl.json`: the `ra_sd` profile with the
  patched compiler's SHA-256. `tools/mwdump.py` now dumps game units directly; every dump checked
  "object identity: OK" and "registers against the object: OK".
- Exact and linked: `func_002D1530`, `func_002D1B50` (game_2CF6A0), `func_002DCDD0` (game_2D9980),
  `func_002E2D50` (game_2E2C60). Lever: the call result in its own index local
  (`u8 index = func_0032E310(op[0], 0);`, `s32` where the game has no `andi`), the actor pointer
  as a separate call-free local placed after the operand locals.

## Mechanism
The allocator colours on the pre-allocation schedule, which keeps statement order for independent
instructions; the post-allocation scheduler moves loads down afterwards. A scratch value in `$v1`
where the game has `$a0` means the game's operand load was earlier in that order and overlapped the
address chain. A local initialised with a call is computed at its declaration, so split the call out.

## Open targets, in order
1. More operand handlers with `&D_004FEA30[func_0032E310(...)]` inline: `build/reread4/callidx.py`
   lists the guarded bodies; check each with `build/reread4/fdiff.py UNIT FUNC -v` for a pure
   register diff on an operand load after the chain.
2. `func_00384200`/`func_003842E0`: needs `op + side` as a temporary before the sum's store (row).
3. `func_002E0DA0`, `func_002F8760`, `func_002D2310`, `func_002D62F0`: scheduling or structure,
   not this rule.

## Scripts (build/reread4/, untracked)
- `dd.sh UNIT SIG FUNC NAME...`: dump NAME.txt bodies; writes `s_` (after pre-allocation
  scheduling), `f_` (final), `c_` (GPR colouring). `sub.py` splices a body.
- `mkprof.py EXE OUT`: profile copy for a patched 2.3 build. `rows2.py`: move a row to done.
