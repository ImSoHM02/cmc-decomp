# sig30 hand-off (signature lane, from 31b52d8)

## Done
- `include/alchemy/igOsServices.h`: class of `D_00470B60` (object 0x470CC8, vtable 0x45E430), slots
  0x08..0x74, typed from callers (list in matching-log "## sig30"; facts in game-engine.md). The
  unit-local class in alchemy_1169E0 is gone; vfunc190 stays exact. igArenaMemoryPool.h vfunc190
  comment updated.
- `D_0047C420` probe: anonymous structs in an anonymous union are silently accepted by
  3.0.3-020716 but their members are unreachable (undefined identifier). Named structs in an
  anonymous union compile to the same code as the per-unit structs (`build/sig30/probe.c`).

## Open, in order
1. Ruling needed: unify `D_0047C420` as one struct with `union { struct {...} s; struct {...} r; }`
   per register slot (every access respelled `p->s._88`), or leave the per-unit views. If accepted,
   trial 241750 + 251940 at 0x088/0x090 first (layout table in `handoff/sig29.md`).
2. igArenaMemoryPool 0x188 `void* (void* address, int size)` and 0x18C
   `igResult (void* address, int size)` (forward to igOsServices 0x28/0x2C): header placeholders,
   for an alchemy lane that owns that header.
3. Split declarations from `decls.py` (run it with the worktree path as argv[1]), most callers
   first: `D_00470AA0` (igMemoryPool* in 3 alchemy units; game 317E20 `igObject*`, 32E630
   `void*`), `D_00470910` (igResource*; 1DDC30/2AB7A0 `void*`, 317E20 `UnkPoolHolder*`),
   `D_00437420`, `D_00470B30`, `D_00470C80`.
4. sig24 items 3-4 unchanged.

## Avoid
- Anonymous structs (members not visible in this compiler). Shell loops and heredocs (the guard).

## Scripts (build/sig30/)
- osslots.py (every virtual call through D_00470B60 in asm/, with context), probe.c/probe.sh
  (compile one file with the PS2-layer flags and objdump it).
