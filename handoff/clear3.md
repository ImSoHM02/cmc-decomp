# clear3 hand-off

Chain: clear (placement array value-initialisation, ruling clear2). Compiler 3.0b52, unit flags.

Open targets, in order
1. igPsx2File `vfunc54` (alchemy_1169E0), guarded, 7 diff: only the open-retry tail is left
   (target `slt at,v0,zero` / `beqz at` with the `_fileHandle` store in the delay slot; ours
   `sw` then `bgez`). Row in `docs/hard-functions.md` (`vfunc54__10igPsx2File`).
2. igAttrPool `vfunc30` (alchemy_1027D0), guarded, 15 diff: v0/v1 swap between each stored meta
   and the next `_Meta` test. Row `vfunc30__10igAttrPoolFb`.
3. igPointSpriteExt `vfunc78` (alchemy_1911B0), guarded, 20 diff: arm 1 i/j registers and
   the `add.s` operand order in arms 1 and 3. Row `vfunc78__16igPointSpriteExt`.
4. igMediaFile `vfunc54` (alchemy_1169E0, 1136 bytes), not started: no m2c draft, 21 calls;
   clears a 0x200-byte local with the loop (`char buf[0x200]; new (buf) char[0x200]();`).

What worked
- The construct gives the target's clear in all three functions tried.
- `ok && i < 0x100` (not `ok == true`) gives the target's `sltu`/`xori` bool test.
- Declaring a block-local pointer at function level moved it to the target's s-register.

What to avoid
- Operand order of float adds in C makes no difference (vfunc78, tried twice by lanes).
- `new (storage) T[n]()` used through its returned pointer: much worse (87).
- Reading fields again instead of locals in vfunc78 arm 3: 366.

Scan: `build/clear3/scanloop.py` (not committed) found no further bare functions with the loop
in the non-PS2 Alchemy units beyond the four above.

Blocks: `build/clear3/a30*.txt`, `p54e-h.txt`, `v78c-e.txt` (worktree, not committed).
