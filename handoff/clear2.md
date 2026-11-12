# clear2 hand-off (null-tested byte clear with explicit_zero_data on)

Construct: `T x[n]; new (x) T[n]();` (one struct: `S s; new (&s) S[1]();`), then the element
stores. The placement `operator new[](size_t, void*)` is inline in `include/alchemy/placement.h`
(included in alchemy_1169E0, alchemy_1911B0, alchemy_1DDC30). Ruling asked; see matching-log "## clear2".

Done (bare, exact): igPsx2Semaphore `vfunc54` (1169E0), `func_001C3BE0` (1911B0), `func_00225B90` (1DDC30).

Open, in order:
1. igAttrPool `vfunc30` (alchemy_1027D0): no draft. `igMetaObject* metas[4]; new (metas) igMetaObject*[4]();`
   plus inline getClassMeta-style getters (row in hard-functions.md).
2. igPsx2File `vfunc54`: not looked at; find its local and apply the construct.
3. igPointSpriteExt `vfunc78` (1911B0): guarded, clear matches, 25 diff left (arm 1 i/index/j registers,
   `add.s` operand order); row in hard-functions.md.

Avoid: class-type value-init (`new (&s) S()`, `: S()`, member `: s()`) clears nothing in 3.0b52;
`S s = S();` clears a temporary and copies it.
Register lever seen in func_00225B90: loop counters declared at function level, order mattered
(`int count; int j;`).
Scripts: build/clear2/sc.sh (scratch compile), flagcmp.py, rng.py (run with the venv python).
