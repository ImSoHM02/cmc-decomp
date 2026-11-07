# Hand-off: game24

Both units are C in `config/main.yaml`; every function not listed exact is `INCLUDE_ASM` or a
`#ifdef NON_MATCHING` body, and the full build is byte-identical. Exact: 25 of 64 in `game_3239B0`,
16 of 64 in `game_2FC0B0`.

## Open targets, in order
1. `game_2FC0B0`, not written, short first: `func_002FCF60`, `func_002FE830`, `func_002FEC40`,
   `func_002FF370`, `func_002FF500`, `func_002FF750`, `func_002FFBC0`, `func_00300B60`; large
   `func_002FD1B0`, `func_002FD830`, `func_002FDDB0`, `func_002FED90`, `func_002FFC60`, `func_00300430`;
   `func_002FD6E0` is the DMA ring copy with a loop.
2. `game_3239B0`, not written: `func_003239B0`, `func_00323E30` (constructor, known difference 11),
   `func_003240D0`, `func_00324990`, `func_00324DA0`, `func_00324E50`, `func_00324F70`, `func_003259B0`, `func_00325B90`, `func_00326210`, `func_003270B0`,
   `func_00328830`, `func_00328AE0`, `func_00328E70`, `func_00328FD0`, `func_0032A8F0`, `func_0032ACF0`,
   `func_0032B020`; large `func_00327370`, `func_00329340`.
3. Rows `open (game24)`, quickest first: restore `func_002FF9E0`'s first spelling (row); `func_002FDBD0`
   with the `>= 2` arm first; `func_002FC0B0`'s operand order.

## What worked
- Whole batches from m2c read against the asm: 41 exact in 16 minutes.
- `setVec4(igVec4f &v, x, y, z, w)` inline: arguments read last to first gave the `f2, f1, f0` loads and
  made `func_0032A6F0` exact. Repeats in `func_00328EF0`.
- `setLight(state, attr)` inline over `state->_light = attr` keeps the state in `s0` instead of `+0x10`:
  `func_003250C0` and `func_00325530` exact.
- `if (ptr) igObjectRef::release(ptr)` for members the destructor releases by hand, `member.~igRef()` for
  the last one, which has the `addiu; beqz` test (`func_00323F90`).
- `s32 id = arg0 & 0xFF;` used three times gave `slti` (`func_002FDD20`).
- Switch cases in source order 0, 1 give `beq 1` first (`func_003254E0`, `func_00325810`).

## What to avoid
- `mkhdr.py` declares `s32 f(void)` for every function; a body with other parameters is then a C++
  overload and gets mangled. `build/game24/undecl.py` (run by `it.sh`) writes the real prototypes.
- `q.py` needs every C unit's expected object: after a yaml change, build both units once with ninja.
- `apply.py --exact` keeps anything with a float literal guarded; `build/game24/unguard.py` unguards
  exact functions without strings.
- The harness refuses long compound commands and shell heredocs with quotes: use the Write tool.

## Half-done work
- The sound tables at `D_0049BB80` want one object (row); this should clear five data-symbol findings.
- `func_00326970`'s body is the local-zero spelling for a ruling.
- `func_002FE6B0`: the operation gate shows ours with one more 0x2850 and one fewer 0x1428; read its ternaries against the asm before accepting the proposal.
- `func_002CE5B0` (`game_2CB350`, not this lane) warns on a changed fingerprint: see the report.

## Rows and files
- `docs/hard-functions.md`: rows marked `open (game24)`.
- `handoff/game24-gate-proposals.txt`: proposed `config/gate_known.txt` lines.
- Scripts in `build/game24/` (not tracked): `it.sh`, `fd.sh`, `apply.py`, `undecl.py`, `unguard.py`, `q.py`.
