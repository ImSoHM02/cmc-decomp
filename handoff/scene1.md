# scene1 hand-off

Base f5d8c7b7. Full build byte-identical. Log: docs/matching-log.md `## scene1`.
Row: docs/hard-functions.md `__ct__8UnkSceneFv` (game_31DE60), now covering both bodies.

Done:
- UnkScene members typed from the constructor (game_31DE60.c): `igLongTimer* obj98`,
  `igRef<igAlphaFunctionAttr> unk12C`, `igRef<igAlphaStateAttr> unk130`,
  `igRef<igTextureStateAttr> unk134`, `f32 unk80[4]`, `s32 unkF4`, `s32 unk18470`;
  `~UnkScene()` and a class `operator delete` (func_0014F780) declared.
- `UnkScene::UnkScene()` guarded (576 vs 624), `UnkScene::~UnkScene()` guarded (284 vs 294).

Not done, and why:
- The three copy renames (`func_003213D0` -> `__dt__15igRef<7UnkAttr>Fv`, `func_00321450` ->
  `__ct__15igRef<7UnkAttr>Fv`, `func_00321460` -> `__ct__17igRef<9igAttrSet>Fv`) need an
  exact constructor; the compiler's copies carry exactly those names. Tried with one split,
  reverted (the copies' C bodies stay).
- Constructor blockers: the game's 8-way unrolled `others`/`heads` clear (2.3 has no unroller,
  same as `__ct__8UnkStageFv`), and loads at 0x18450/0x18458/0x18460 through a materialised
  address (`lui; ori; addu; lw 0(v0)`) where ours uses `lui at` with a negative offset.
- Destructor blocker: an empty loop (v1 from 8 while < 11, three nops) after the obj98 release.

Gates: equiv WARN and behav HIT on both bodies, only for the copies' names, the unroll, the dead
loop and a stale a1 (0x18448) at one release call. They need config/gate_known.txt entries.

Next, in order:
1. Orchestrator: gate_known entries for the four fingerprints (or a ruling).
2. The 0x184xx address form (member struct at 0x18460 with an inline constructor?).
3. The destructor's dead loop.

Scripts: build/scene1/s2.py (member types), s3.py (guarded bodies from b1.txt), chk.py,
docs1.py; block b1.txt.
