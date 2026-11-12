# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. PS2 layer 23DC20..261EF0
is out. Tools: copy the .py files of build/alch411 (or worker_tools/alch408) and set R in
apply.py, guard.py, getnm.py, dumpasm.py, putnm.py, unguard.py with the Edit tool. Run them with
`py -3`. putnm.py replaces a guarded body: `putnm.py alchemy/alchemy_1911B0 "FIRST LINE" BLOCK`.
try.sh writes each differing function side by side to build/try/UNIT.chk; `grep "^!!"` on it
lists the differing lines.

alch411 (log "## alch411"): nothing linked.
- igTgaLoader `vfunc54` (0x1B1760): guarded draft 72 -> 10 diff, in the source. Read its row: the
  levers (C89 `kind` first, init order, `bool opaque`, the bottomUp line after the byte copies,
  case 9's `v &=`/`v |=` select, `row++, line += bytesPerRow` in the for increment). Left: the
  clut create (target passes v0 as `this`, copies to s0 after the argument moves), case 5's
  width/counter t1/t0 swap, the last call's spilled texFormat reload order. The never-read
  `opaque` flag needs a ruling before it can link (ask the orchestrator first).
- igPsx2VisualContext `vfunc78`: one dump done (sym pointer bound at code selection) and two
  variants; left at 16. Don't spend more on it.
- igVertexArray2Helper `vfunc54` (0x1A92C0) and `vfuncEC` (0x1ACBA0): `Fv` names but the bodies
  read argument registers; in proposed-names for a signature batch. Skip until renamed.

Open targets, in order (instruction counts)
1. igTgaLoader `vfunc54`: an mwdump for case 5's two temporaries, after the ruling on `opaque`.
2. igParticleArray `vfunc68` from its row (326 diff; rate vectors on the stack).
3. The older list: igGeometryAttr1_5 `vfunc88`, igVertexArray2 `vfunc54`, `func_001A0950`,
   `func_001D5100`, igPointSpriteExt `vfunc78`.

Skip: the brief's skip list, the two igVertexArray2Helper slots above, and every function with a
hard-functions row (except items 1 and 2).
Avoid: heredocs, `python -`, shell chains and `for` loops, `sed -i` with a variable.
Rows to read: `vfunc54__11igTgaLoaderFP11igStringObjP7igImage`, `vfunc68__15igParticleArrayFUiUiPif`.
