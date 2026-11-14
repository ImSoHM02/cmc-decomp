# gamesmall hand-off (gamesmall3, 2026-11-14)

Chain: the game's untried 30-100-instruction functions. List them with
`build/gamesmall3/cands_range.py game/UNIT 0 FFFFFFFF 30 100 --root WT`, then screen them with
`build/gamesmall3/nopscan.py UNIT FUNC...` (a `nop` outside a delay slot: difference 33).
Read `docs/matching-log.md` "## gamesmall3" and "## gamesmall2".
Scripts in `build/gamesmall3/`: `t.sh game/UNIT TAG`, `place.py UNIT TAG FUNC`, `getblk.py`, `docs3.py`.

Worked: look for an Alchemy inline the game used before writing component code
(`igVec4f::set(...)` gave the all-loads-then-stores add; an `igPsx2VideoMode` local gave the
ctor's register-addressed stores); `x > 999` for `slti at`; named f32 locals in creation order for
the order of `lui`/`mtc1` argument loads; reused `size` local for a scheduled `ori`; split names
(`D_004906A8[]` as `UnkPlayer`, `D_0048FF30`) where the game's relocations name them; early
returns with the arm order the game lays out.
Full build: only 0x382508-0x38251B differs (func_003823D0, path-dependent, pathdep1).

Open targets, in order:
1. game_373860 func_00373C20 (UnkKeyItem init, ~40 stores; the double store at 0x94 and the
   0xB0 block look like inline constructors: find them first).
2. game_2C3500 func_002CB230 (guarded, row), then func_002C50E0, func_002C7200; game_2FC0B0 (4), game_2E7D50 (4), game_39B9F0 (4), game_2B2C00 (5): untried.
3. game_2A7270 func_002A9A00: the first `&= ~0xFF` goes through `ori 0x8474` into a register
   (two tries folded it); func_002AA4B0 (not looked at).
4. gamesmall2's list: func_002A9CD0, func_002A97E0, game_33D360 func_0033F3A0 (renames).
Avoid: difference 33 list in the log sections; func_003BA2D0 (difference 15, as func_003BA0B0).
