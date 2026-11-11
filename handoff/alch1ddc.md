# alchemy_1DDC30 hand-off (after alch307)
Scripts: `build/alch307/` (apply.py, guard.py, cands2.py, rowcheck.py with
`units = ("alchemy_1DDC30",)`, docs307.py; blocks f1.txt func_00202AD0, g1..g4.txt
func_0020B8F0, e2.txt func_00208650). Set `R` with Edit in each script you use.
Done in alch307: func_00208650 (220 bytes) exact, guard removed (count as if/else);
func_00202AD0 (388 bytes) exact first try. func_00201B60's prototype now takes igAttr*.
Guarded: func_0020B8F0, 30 diffs, registers only; read its hard-functions row.

Levers that worked
- A ternary `count = list ? list->_count : 0;` that leaves a register swap: write it as
  an if/else with both assignments (func_00208650).
- `int last = list->_count - 1;` before indexing where the target has `addiu -1; sll`
  rather than a folded `-4(v0)` offset (func_0020B8F0; also used at two other places).
- igVertexArrayLock pattern (func_001A6FF0, slot 0x64 lock, 0x68 unlock) as in
  igGeometryAttr1_5::vfunc7C; `min->x > v->x` gives `c.le.s min,v; bc1t`.
- mwdump (`py -3 tools/mwdump.py src/alchemy/alchemy_1DDC30.c FUNC --out build/LANE/dN`
  on a guarded body, then `tools/mwdump_read.py`): shows each local's vreg and colour.

Open targets, in order
1. func_0020B8F0: pool/stack s-register swap (row). Two tries at most.
2. func_00202C60 (120 instr): twin of func_00202AD0 over an unknown attr class (meta
   D_0046EFE8, checked by func_0020CCA0): igRef from func_00202E40, func_001A8930(ref, 1, 0)
   -> igVertexData, `igDynamicCast<igVec3fList>(data->_data)`, loop from field 0x20 to
   0x20 + slot 0x88(); needs a view struct for the class (ruling).
3. Candidates from `py -3 build/alch307/cands2.py 256 > build/alch307/cands.txt` then
   `py -3 build/alch307/rowcheck.py build/alch307/cands.txt 100 256` (instructions):
   igGroup::vfunc40, func_002143F0, func_00214D40, func_0021E930,
   igEnvironmentMapShader2::vfunc24, igIniShaderFactory::vfunc54, func_002018D0, ...
   func_0022D670 is a 64-bit key search with unsigned long->float conversions: later.

Skip: as alch252's hand-off, plus func_00219930.
Read: matching-log "## alch307"; hard-functions row for func_0020B8F0.
