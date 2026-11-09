# alch196 hand-off (chain alch11v; follows alch193)

Read `docs/matching-log.md` "## alch196". Unit `src/alchemy/alchemy_1169E0.c`, prototyped `func_` list
from `build/tools-shared/worker_tools/triage1/proto.py TSV alchemy_1169E0` (filter to names with an
`INCLUDE_ASM` line).

Done (alch196, exact and linked): `func_0015C6B0`, `func_0015DAA0`, `func_0015C570`, `func_0014CFB0`,
`func_0016A360`, `func_001469A0`. `igStringRef::operator=(const igStringRef&)` now exists (counted).
`func_0014CFB0` returns int.

Open, in order:
1. `func_0015DB70`: body exact (see the log) once `igMetaFieldFactory` takes `igMemoryPool*`; first fix
   the factory functions' prototypes (`func_0011EDB0`, `func_001252B0`, ...) that six units use uncast in
   `factories[]` initialisers, then change the typedef in igMetaObject.h. Run the full gates.
2. `func_0015C5E0(field, object)`: switch on `_resetMethod` (0 -> vfunc68, 3 -> vfunc6C, 2 -> vfunc70, all
   with object); needs `vfunc6C(igObject*)` in igMetaField.h (placeholder; other lanes may own it).
3. `func_001891E0(result, connection, rpcId)`: loop `sceSifBindRpc(_sifData, rpcId, 0)` (<0: D_0042B278)
   until `_sifData->serve` (0x24) is set, then `_dataMemory = func_00160BE0(connection, 0x20, 0x10)`;
   needs a sceSifClientData type.
4. `func_00136FE0`: passes a function pointer to `func_0014CFB0(list, igObject*)`; needs a ruling on the cast
   (`func_00136FD0` already has one).

Blocked (from alch190): `func_00160B00`, `func_00164010`, `func_001593A0`, `func_00164260`,
`func_0016BEE0`, `func_0015E2E0`, `func_00159600`. Skip `func_00160E30` and the igRef copies.

Levers that worked: null arm first in a capacity ternary (`data == NULL ? 0 : cap`) for the
fall-through-then-`b` shape; a count local held across the grow call with the store re-reading the field;
a returned post-increment when v0 keeps the old count. Earlier: kept-value arm first in clamps, one result
local with an `||` guard, `*(igObjectRef*)slot = v`.

No half-done work in the tree. Harness: compound shell commands are refused; run try.sh, gates and
scripts as single plain commands; write files with the Write tool.
