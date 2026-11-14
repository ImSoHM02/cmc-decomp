# alchemy_1DDC30 large functions (after type5)

Band: `cands_range.py alchemy/alchemy_1DDC30 0 FFFFFFFF 80 700 --root WT`, smallest first.
Scripts: `build/alch470/` (cands_range.py, fam.py, put_bare.py NAME BODYFILE), `build/type5/`
(b15.txt = func_002253A0's block; c4.txt = func_00203400's best block; shift1.py N compares the .chk
with the right column shifted). Run try.sh, py and git as separate plain commands; `try.sh ... -v`
prints the side-by-side diff (always in build/try/alchemy_1DDC30.chk). Put a block in with
`try.py put UNIT BLOCKS` (venv python; `#nm` line or `--guard` for a guarded one). A try of this
unit takes about 40 s; the full build about 1 min.

Done: alch466 three exact (1892 bytes); type1 `func_002234B0` (1304); type2 `func_00224CF0` (1704);
type3 `func_00223E80` (1272). Guarded: `func_00201FF0` (25 diff), igAnimationCombiner `vfunc58` (300),
`func_00203400` (3 diff, type5).

type5 (matching-log "## type5"):
- `func_002253A0`: 0xAC is igImage. b15 is EXACT once igImage slots 0x68/0x6C are declared
  `(unsigned int)`, but their bodies (alchemy_1911B0, 0x1A3960/0x1A3970) mask with `andi 0xFFFF`,
  so `FUs` stays. Waits for a ruling (row): `FUi` with `_px = (unsigned short)x;` in the bodies, or
  asm. Unsigned node fields change nothing.
- `func_00203400`: prototype typed (`bool`, parent `igNode*`); guarded at 3 lines, only the spilled
  `setBoundingBoxes` byte's slot (0xA0, target 0xAF, right below the igRef tag bytes). Levers that
  worked: `igVolume* existing = node->_bound;`, `igTransformSource* input` above the `_target`
  test, `w >= a` for a materialised bool. Avoid a `bool set = setBoundingBoxes;` copy (24 lines).
- `func_00202500`: alch466's b1 is 144 lines (154 vs 147): the target keeps viewInverse (a3) in
  `s3` and billboard in `s2` (the draft gives billboard `s3`), and `position += origin` must keep
  the sums in registers for the direction (`position.set(x + ..)` or a sum temp is the next try).

Open targets, in order
1. `func_002253A0` after the ruling (b15 bare plus the slot retype), `func_00203400`'s slot (row).
2. `func_00201FF0` (25 diff) and igAnimationCombiner `vfunc58` (300 diff): read their rows.
3. `func_0022D270` (alch466 e1.txt), `func_00202500` (above).
4. `func_00205030`, `func_002281E0`, `func_00218DD0`.
Skip: the brief's skip list; every function with a hard-functions row.
