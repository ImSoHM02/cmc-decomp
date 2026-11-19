# toolchain1 hand-off

`docs/toolchain.md` (about 55 KB) summarises builds, flags, patches, codegen rules and tools from compiler-id, matching-notes, contributing, game-engine 8, building, the gates README, recut-study, soft-triage, the hard-function legend and the GameCube lessons. Nothing was compiled; no fact was re-measured.

Docs that disagree (not resolved here):
- 3.0b52 saved-register order: MN 4 "Saved-register order of two locals (reread2)" says assignment order decides; MN 4 "Alchemy, 3.0b52" (refs1) and GE 8.2 (alch184) say declaration order decides and assignment order alone does not; MN 4 colour9 (3.0.3, same allocator per dump303) says the first declared is coloured first, which is the 2.3 direction.
- PS2 layer threshold: compiler-id's opening table says `-sdatathreshold 0`; `config/cflags.txt` and GE 8.2 (alch60) say 1.
- Alchemy flags: compiler-id's opening table lacks `,bottomup` and `-prefix`; `configure.py` `ALCHEMY_FLAGS` says `-O4,p` while every Alchemy line in cflags uses `-O4,s`.
- `config/cflags.txt` header comment names the default game build `...-lc-bh`; `configure.py` `RECONSTRUCTED` is `...-al3`.
- `docs/building.md` "Compilers" still says 3.0b38 for Alchemy and `2.3-991202-ra_sd` for the game; GE 8.1 says the game build is "being identified" and Alchemy has "the 3.0-3.0.3 shape"; GE 2.1 and `docs/alchemy-classes.md` say the layout checks compile with 3.0b38.
- MN 2 known differences 4 and 5 say the dividefix/padloop port is "not adopted"; compiler-id "Adopted (cpatch4)" and the build use it.

Second pass: recheck the rows still tagged with closed differences (`hard-kinds.tsv`: 29 cite 7, 14 cite 9); re-verify the "Rows" column of section 5.11 after the next hardkind run; add the ee-gcc version and SDK library versions if a lane reads them; a 3.0-011126 and 3.0b38 mwdump profile; per-flag probes of `-sdatathreshold` on 2.3 data; whether 3.0.1/3.0.3 have bottom-up on by default.
