# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `build/alch333/remain.py`
(bare INCLUDE_ASM left with instruction counts and G(uarded)/R(ow) tags). Copy the .py/.txt tools from
worker_tools/alch333 (apply.py, guard.py: set R; splice438.py joins a head file with a draft's tail).
PS2 layer 23DC20..261EF0 is out.

alch333 (log "## alch333"): igPsx2VisualContext::vfunc438 guarded, 132 diff (block build/alch333/p438k.txt;
row in hard-functions.md lists six open points). GCC-style `asm("..." : : "r"(x))` with `vf` names compiles
inside C and MWCC schedules its lines; the `sw` lines are C.

Open targets, in order
1. igVisualContext::vfunc438 (larger twin, plain floats; same format/loop prologue): match it first, then
   reuse its loop shape for the Psx2 one (row's next steps: `"r"(&out)` operand on the qmfc2 block).
2. func_001D43A0: row's next step (reference-parameter copy of `_min`).
3. igVertexArray2Helper::vfuncD8 (205), func_001DC8D0 (213), vfunc1B4 (215), func_001A3C90 (217): no rows.
4. func_001C7750 (guarded; row), func_001B6630 (row).

What worked
- Two masks on an address-taken local stay separate store/reload steps only with a code statement between.
- Scoped loop counters (`for (int v = 0; ...)`) vs one shared counter change s0/s1 colouring.
- Earlier: reference-parameter inlines; jump table plus outlier in `default:`; shared case bodies;
  reverse compare order for sparse switches; `case X: break;` (alch325 ruling).

Avoid: heredocs, `python -`, shell chains, `sed` with a variable in a worktree command (refused).
Skip: as alch319's hand-off and the alch322/325/329/333 brief Skip lists.
