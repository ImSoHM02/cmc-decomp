# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. PS2 layer 23DC20..261EF0
is out. Tools: copy the .py files of build/alch404 (or worker_tools/alch401) and set R in
apply.py, guard.py, getnm.py, dumpasm.py, unguard.py with the Edit tool. Run them with `py -3`.
guard.py and apply.py take the unit as `alchemy/alchemy_1911B0` (no `src/`).

alch404 (log "## alch404"): nothing linked.
- igParticleArray `vfunc68` (0x1A4D80) is guarded at 326 diff, 575 vs 633. Control flow is right
  through the first loop. The gap: the target keeps each rate vector (v*t at sp 0x128, colour
  delta at 0xB0, size delta at 0x120) in memory, with &.y/&.z held in a0/a3, and reloads .x/.y;
  the a*t*t products stay in registers. Ours keeps all in registers (frame 0x100 vs 0x150).
  Tried without effect (327): `vel[k]` via operator[], a `scaleVec(out&, in, s)` static inline,
  a file-local by-value `operator*`, a `for (k < 3)` loop (not unrolled). Next: a member method
  on the vector writing through `this` (Alchemy-style `scale`), then the stack slots.
- igTgaLoader `vfunc54`: one mwdump done (row updated). Our s0 is the row data pointer r55, a
  `dmove` copy of a call result, coloured first; the clut r39 gets s1. Declaring
  `unsigned char* line;` first (C89) fixed s0/s1: 75 to 72, now guarded so. Left: `kind` and
  the header short at 0x178 swap s1/s2, and the header byte schedule. Next: dump that pair.

Open targets, in order (instruction counts)
1. igPsx2VisualContext `vfunc78` (688, 0x1B4840): not started. Registry reads through
   func_0023DA10/DA20 with string literals (externs), returns igResult through a0; m2c draft
   in tools-shared/m2c/alchemy/alchemy_1B2120/func_001B4840.c.
2. igVertexArray2Helper `vfunc54` (872, 0x1A92C0): not looked at.
3. igVertexArray2Helper `vfuncEC` (988, 0x1ACBA0), then the older list: igGeometryAttr1_5
   `vfunc88`, igVertexArray2 `vfunc54`, `func_001A0950`, `func_001D5100`, igPointSpriteExt `vfunc78`.
4. igParticleArray `vfunc68` and igTgaLoader `vfunc54` from their rows.

Skip: the brief's skip list and every function with a hard-functions row (except item 4).
Avoid: heredocs, `python -`, shell chains and `for` loops, `sed -i` with a variable, and a
`sed` on a shell variable path (the worktree guard refuses it).
Rows to read: `vfunc68__15igParticleArrayFUiUiPif`, `vfunc54__11igTgaLoaderFP11igStringObjP7igImage`.
