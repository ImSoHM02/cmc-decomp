# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. PS2 layer 23DC20..261EF0
is out. Tools: copy the .py files of build/alch408 (or worker_tools/alch404) and set R in
apply.py, guard.py, getnm.py, dumpasm.py, putnm.py, unguard.py with the Edit tool. Run them with
`py -3`. guard.py and apply.py take the unit as `alchemy/alchemy_1911B0` (no `src/`). Write
edit scripts with the Write tool and run them as their own command (a heredoc chained with
other steps is refused by the worktree guard).

alch408 (log "## alch408"): nothing linked.
- igPsx2VisualContext `vfunc78` (0x1B4840) guarded at 16 diff, 686 vs 686 (block
  `build/alch408/v78_16.c` in that lane). Everything is right but one load per display-mode
  arm: the sym igRef's pointer is hoisted into the config null test's delay slot (`lw v1`), the
  target loads it after the join as `lw v0`. Read its row first; it lists the levers (C89 order
  for s4..s0, `||` range test, clamps, nested ifs for the video mode, a bool local for the
  `andi 0xFF`, the static inline `setDisplayMode` taking the two igRefs by const reference).
  Tried without effect: explicit name locals in the arms (191, jal delay slot lost), getString
  in the call args (145), a helper taking `const char*` (199). Next: an mwdump of the helper.

Open targets, in order (instruction counts)
1. igPsx2VisualContext `vfunc78`: the last load, from its row (one dump, then leave it).
2. igVertexArray2Helper `vfunc54` (872, 0x1A92C0): not looked at.
3. igVertexArray2Helper `vfuncEC` (988, 0x1ACBA0), then the older list: igGeometryAttr1_5
   `vfunc88`, igVertexArray2 `vfunc54`, `func_001A0950`, `func_001D5100`, igPointSpriteExt `vfunc78`.
4. igParticleArray `vfunc68` and igTgaLoader `vfunc54` from their rows.

Skip: the brief's skip list and every function with a hard-functions row (except items 1 and 4).
Avoid: heredocs, `python -`, shell chains and `for` loops, `sed -i` with a variable.
Rows to read: `vfunc78__19igPsx2VisualContextFv`, `vfunc68__15igParticleArrayFUiUiPif`,
`vfunc54__11igTgaLoaderFP11igStringObjP7igImage`.
