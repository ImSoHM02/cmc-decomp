# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. PS2 layer 23DC20..261EF0
is out. Tools: copy the .py files of worker_tools/alch398 (or build/alch401 in this branch) and set
R in apply.py, guard.py, getnm.py, dumpasm.py, unguard.py with the Edit tool. Run them with `py -3`.

alch401 (log "## alch401"): nothing linked. igTgaLoader `vfunc54` (0x1B1760, 2496 bytes) is
guarded at 94 diff, 622 vs 622 (from 586 on the first build). Its row in hard-functions.md lists
what is right and the four places left (clut/colour-map start s0/s1 swap, header byte schedule,
`slti at` for `kind >= 7`, case 5 registers) and the `if (opaque) opaque = 0;` ruling question.
The block is the guarded body in src (getnm.py pulls it back out as a //== block).

What worked on this function
- 2-byte header words as `unsigned short` locals filled through `((unsigned char*)&w)[i]`: a
  union local pads to 4 and grows the frame by 48.
- Address-taken scalars and spilled scalars both took slots in reverse of declaration order;
  the header struct and the three shorts did not (check each group against the target).
- `int kind` for the table byte (an unsigned char adds `andi 0xFF`); header fields copied to
  locals right after the read so they load with the other header bytes.
- C89 `int i;` first in a switch-case block set the counter to the target's register.
What did not move the s0/s1 swap: declaration order of clut/mapStart, init order, a late
`igClut* clut = NULL;`. Writing height[1] before topDown made it worse (98).

Open targets, in order (instruction counts)
1. igTgaLoader `vfunc54`: next is an mwdump of the colouring for s0/s1 (clut vs map start),
   then `kind > 6` or the compare folded near the flags load.
2. igParticleArray `vfunc68` (636, 0x1A4D80): not looked at.
3. igPsx2VisualContext `vfunc78` (688, 0x1B4840): registry reads with string externs, returns
   an igResult through a0. Long but flat.
4. igVertexArray2Helper `vfunc54` (872, 0x1A92C0): not looked at.
5. `cands_range.py alchemy/alchemy_1911B0 1911B0 1C9820 500 1200`, smallest first.
6. Older: igGeometryAttr1_5 `vfunc88`, igVertexArray2 `vfunc54`, `func_001A0950`,
   `func_001D5100`, igPointSpriteExt `vfunc78`.

Skip: the brief's skip list and every function with a hard-functions row (except item 1).
Avoid: heredocs, `python -`, shell chains and `for` loops, `sed -i` with a variable.
Rows to read: `vfunc54__11igTgaLoaderFP11igStringObjP7igImage`, `vfunc88__17igGeometryAttr1_5...`.
