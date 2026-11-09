# game64 chain hand-off (after game78; volume in game code)

Candidate list: copy `build/tools-shared/worker_tools/game76/cands.py` to your lane dir and run
`py -3 build/LANE/cands.py 80` from the worktree root. `try.py put UNIT BLOCKS --guard` (venv
python) puts NON_MATCHING bodies without scoring. `unguard_loop.sh UNIT REPORT --only NAME`
takes one name per run (a second `--only` is ignored).

Done by game78 (build byte-identical, 8043 -> 8047 in its gates): `func_00377260`,
`func_00376F60`, `func_002B1FE0`, `func_00303A40` exact and unguarded.
Rows (docs/hard-functions.md, "game78"): `func_00377020`, `func_00304800` (difference 33 plus
colouring), `func_003B8D80` (difference 32), `func_003A7120` (not written: FP clamp).

What worked
- `bool` return with `return !(lo >= n);` gives the game's `slt; xori; xori` (`func_002B1FE0`).
- A `u32 i = D_byte;` local gives `sltiu` and no `andi 0xFF` re-mask before the index.
- An inlined `delete` written out (`if (p) { if (p) { dtor(p); func_0014F780(p); } }`) as in
  `func_003774C0` (provisional ruling) matched the deleting destructor `func_00377260`.
- `(u8)bank->obj` only as the index, the full value passed to the call (`func_00376F60`).
- Field-by-field copy, not struct assignment (that gives `lwc1`/`swc1` pairs): `func_003B8D80`.

Types: `UnkVoiceBank.flags` (0x38), `obj` (0xCC), `unkD0` (0xD0) in game_373860;
`UnkVolume300` padded to 0x4C, `UnkSoundBank300` view (volumes at 0x31C) and `D_0049BE90` as
`u8` in game_300F70; `UnkFileReq.unk14`/`unk1C`, `priority` now `u16`, and `func_003B8D80`'s
real prototype in game_3B8680.

Avoid
- `func_003A7120`: 0.0 stored with `sw zero`, the game `swc1 $f3`; three spellings; the C body
  trips equiv_check (WARN), so only a gate_known entry (config, orchestrator) lets it in.
- Loops with calls or call-free invariant loads: differences 3, 32, 33 (see rows).

Open, in order
1. `cands.py 80` upward, after the 48-word list (now done); prefer functions without loops.
2. Earlier rows: `func_002B12F0`, `func_002AFEB0`, `func_003059B0`, `func_003B9F20`.

Skip: game67's and game64's skips; game71's units if still taken; game77's guarded functions
while it runs.
