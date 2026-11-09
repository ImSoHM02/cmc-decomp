# ctor5b hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor5b"; `handoff/ctor5.md` for the igPsx2VisualContext recipe;
hard-functions rows of `vfunc318__19igPsx2VisualContextFi` and `func_00317FB0`.

## Done
- `config/gate_known.txt` func_00321470 refingerprinted (f7aaea1084dc -> fb02e425e557): with
  relocations to `__destroy_arr` fingerprinted as `func_00100200` the checker gives the old
  fingerprint (`build/ctor5b/oldname_fp.py`), so the finding is the same.
- `vfunc318`: `._ptr` stack reads (`build/ctor5b/ptr.py vfunc318`) give back the old 11 diffs
  (case 0's s0/s1 swap only). `stack = _projMat;` through the conversion operator gives 22.

## func_00317FB0 (game_317E20)
- The 0.03% drop is not the `__destroy_arr` rename: ctor5 named 0x10A4D0
  `__dt__23igRef<14igVertexArray2>Fv`, so the expected object's call names the template, ours
  still calls `func_0010A4D0` (cc.py stub alias, same address).
- The target's ref is a temporary: func_00202E40 returns an igRef through the hidden result
  pointer (sp+0x9C), func_00278FC0 (`lw v0,0(a0)`, an out-of-line accessor) reads it, the
  destructor runs with -1 right after func_001A8930. Probe script `build/ctor5b/fb_ref.py`
  (declarations returning/taking `igRef<igVertexArray2>`; one `if` on the full expression).

## Next
- fb_ref.py gave 169 diffs (the game inlines the temporary's destructor; the target calls
  0x10A4D0 with -1): not kept. The 0.03% drop against main stays until the orchestrator rules
  it a rename (same address) or 0x10A4D0's naming changes.
- Other assembly ivts in alchemy_1911B0 (igVertexArray2 line ~1231, igPointSpriteExt,
  igCustomStateCollection, igPsx2UserUCodeExt; copies 0x19BB30-0x19BCB0): not started.
  igVertexArray2's ivt (0x192800) inlines the member constructors and calls the member
  destructors out of line; the 0x0C member's is `__dt__20igRef<11igLightAttr>Fv` (0x109260)
  while the header has `_internalBuffer` as `igRef<igObject>`: settle that first.

## Scripts (build/ctor5b/)
`oldname_fp.py` (equiv_check with the old callee name), `known_fix.py`, `ptr.py NAME`,
`mkblk.py UNIT NAME OUT` (try.sh blocks file from a guarded body), `case0.py`, `v318var.py`,
`row318.py`, `fb_ref.py`.
