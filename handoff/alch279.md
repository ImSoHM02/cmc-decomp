# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `build/alch333/remain.py`
(copy from worker_tools/alch337 or alch333; bare INCLUDE_ASM left with instruction counts and G/R tags).
Copy the .py/.txt tools (apply.py, guard.py: set R; shift.py compares a try.sh -v listing with an offset).
PS2 layer 23DC20..261EF0 is out.

alch337 (log "## alch337"): igVisualContext::vfunc438 exact and linked (1408 bytes). Lever: the format word
as the file-local `struct igVertexFormat { unsigned int _value; }` (top of alchemy_1911B0, next to igPngSigBits),
assigned through the member (`igVertexFormat format; format._value = *source->vfunc5C();`): two `&=` on the
member stay separate store/reload steps; a plain unsigned int merges them. Copy-initialising the struct
from a cast pointer copies through lwc1/swc1 (wrong). Components via `operator[]` give the hoisted pointers.

igPsx2VisualContext::vfunc438: guarded, 55 diff (block build/alch337/p438d.txt). Three open points in its
row; point (3), the `&out` store through v1, looks like the original's single asm block with "r"(&out)
and the sw lines inside: an owner/orchestrator question (VU0 rule keeps sw in C).

Open targets, in order
1. func_001D43A0: row's next step (reference-parameter copy of `_min`).
2. func_001A3C90 (217), igPsx2VisualContext::vfunc1B4 (215): no rows.
3. func_001DC8D0 (213, colour pack, 7-case jtbl): its clamp bounds D_004373E0/F0 are zero in the file
   (statics set at run time); find their initialiser first.
4. func_001C7750 (guarded; row), func_001B6630 (row).
igVertexArray2Helper::vfuncD8 is a slot-signature gap (proposed-names): skip until renamed.

What worked
- The struct-member format word (above); scoped `for (int v ...)` counters; `int index`, `int weights =
  (unsigned char)(...)` for s6/s7 in the Psx2 copy.
- Earlier: reference-parameter inlines; shared case bodies; reverse compare order for sparse switches.

Avoid: heredocs, `python -`, shell chains, `sed` with a variable in a worktree command (refused).
Skip: as alch319's hand-off and the alch322/325/329/333/337 brief Skip lists.
