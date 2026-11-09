# asweep1 hand-off (near-miss sweep of guarded Alchemy functions)

Base 465b9189. List: `build/asweep1/listnm.py` (game74's, pointed at `src/alchemy/`), rows via
`build/asweep1/rows.py`. 55 guarded Alchemy functions at 95% or more in the starting report.

Done: `vfuncA0__20igPsx2VertexArray1_1FiPC7igVec4f` exact and unguarded (float locals declared
b, g, a, r; assigned x, y, z, w).

Looked at, one or two tries each, rows updated (asweep1, 2026-11-10):
- `vfuncA4__20igMemoryRefMetaFieldFP8igObjectP11igDirectory` (2 diff, `b; nop`): fillprobe
  shows no branch-optimiser change; the `b` goes to a label made after the arms.
- `func_001C8420` (3), `func_001A5B90` (5), `func_001BEC20` (8), `func_001A2F10` (2 words).

Open targets, in order (not yet tried by this lane):
1. `func_001C8800` (7, frame size only), `vfunc54__19igAnimationDatabaseFP9igIGBFileP8igObject` (4).
2. `vfunc54__15igParticleArrayFP16igParticleFormatUiP15igVisualContextff` (8, v0/v1 in the
   sprite branch; next: an inline format setter taking `units`).
3. `func_0021D1D0` (10, registers), `vfunc54__19igPsx2ParticleArray...` (11),
   `createBinding__11igAnimation...` (12), `func_001DA530` (9), `func_001DA0F0` (12).
4. `func_00209740` (7): parameters a/b swap s1/s2; needs the owner's parameter types or a dump.

Skip: the alch238 four (igEventTracker 0x74, igLocationTable 0x64, igMemoryDictionary 0x70/0x78),
3.0.3 rows (`func_002xxxxx` in 23DC20..261EF0 marked "under 3.0.3"), `vfunc12C` (ruling on a
doubled `if (light)`), `vfunc318` (dumped), `update__10igDataPumpFl` (ruling 6).

Avoid: a try block for a function whose guard region starts before its signature must copy the
whole region (try.sh replaces the region); `func_001BEC20`'s starts at its type declarations.
Read: `docs/matching-log.md` "## asweep1".
