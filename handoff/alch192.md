# alch195 hand-off (chain alch11v)

Read `docs/matching-log.md` "## alch195" (and "## alch192" for the earlier levers). Blocks in `build/alch195/`
(`b1`-`b5.txt`); tools as triage1's (`build/tools-shared/worker_tools/triage1/t1169.tsv` is stale: many of its
`named-plain` rows are now C; check `grep -c "INCLUDE_ASM.*NAME)"` first).

Done, exact and linked: igShaderFactory/igIniShaderFactory 0x58 (renamed `...FPCc`, typed
`igRef<igStringObj> vfunc58(const char* name)`), igCallStackTracer 0x5C (igArkCore 0x50 now `_symbolTable`),
igStackMemoryPool 0xB4, igCallStackTable 0x5C, igStandardQueue 0x28/0x2C, igPsx2IopRpcConnection 0x2C.

Open targets in 1169E0, smallest first:
1. `vfunc94__11igMediaFileFv` (68 bytes): 14 diffs after three tries; see its `hard-functions.md` row.
2. `vfunc190__17igArenaMemoryPoolFv` (24): tail call into `D_00470B60` slot 0x30 passing a1 on. Declare the
   class of the static object at `0x470CC8` (vtable `0x45E430`, base `0x45E850`, ctor `0x18AC00`; game-engine.md
   alch76 bullet), find slot 0x30's argument from its caller, then rename (`...Fv` becomes the typed name).
3. `vfunc28__22igPsx2IopRpcConnectionFv` (80): `_sifData = func_00160BA0(this, 0x28)` then a 24-byte SemaParam
   local copied from `D_003F06C0` (.data of this unit) for `CreateSema`; needs an orchestrator convention for
   local aggregate initializers held in asm data.
4. `__nw__8igObjectFUiP12igMemoryPool` (64), `__nw__8igObjectFUiiP12igMemoryPool` (68),
   `vfunc28__12igPsx2ThreadFv` (88), `vfunc64__16igCallStackTableFv` (96), `vfunc24__20__internalObjectListFv` (96).

Skip (signature lane): `vfunc54__12igMemoryPoolFv` (reads a2).

What worked: `if (x && f()) return true; return false;` where `return x && f();` gives `sltu`; an early
`if (!flag) return total;` where the wrapping `if (flag) {}` gave `beqz`; one combined `||` guard for
igCallStackTable 0x5C; `igRef<T> value = NULL;` where the target does the addRef test on the null local.
Needs a ruling: igStackMemoryPool 0xB4 declares `unsigned int ptr;` before `entry` and assigns it after
(register order a1/a2). No half-done work in the tree.
