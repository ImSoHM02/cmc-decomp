# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `build/alch329/remain.py`
(bare INCLUDE_ASM left in these units with instruction counts and G(uarded)/R(ow) tags; rc.txt is stale).
Copy the .py/.txt tools from worker_tools/alch329 (apply.py, guard.py: set R; the newer scripts find the
worktree themselves). PS2 layer 23DC20..261EF0 is out.

alch329 (log "## alch329"): exact igPsx2Image::vfuncA0 (628 bytes), igPsx2VisualContext::vfunc110 (664 bytes).
func_001D43A0 guarded with a row (body matches, only s1/s2 = &_min.y/&_min.z and the frame differ).

Open targets, in order
1. igPsx2VisualContext::vfunc438 (199; VU0: vmulx, lqc2, vmula/vmadd, mtsab/lq/qfsrv unaligned load into
   vf17, qmfc2/prot3w with `sw` between them, which is C under the owner's rule). Loop shape: per position,
   blend over `_vdata` weights (slots 0xBC index byte, 0xB0 weight), matrices at `_0x54 + index * 64`.
   Note the target stores the blended vector at sp+0xA8 but passes sp+0x98 (the copy) to slot 0x6C: an
   original bug, keep it. igVisualContext::vfunc438 is its larger twin.
2. func_001D43A0: row's next step (reference-parameter copy of `_min`).
3. igVertexArray2Helper::vfuncD8 (205), func_001DC8D0 (213), vfunc1B4 (215), func_001A3C90 (217): no rows.
4. func_001C7750 (guarded; row), func_001B6630 (row).

What worked
- Reference-parameter inlines (`addVec(r, a, b)`, an extend helper) give the target's address registers
  for a struct read several times (t1/t0 = &c.y/&c.z); `igVec3f v; v.set(d, d, d); v.x *= m...` gives
  the `mov.s` copies.
- A jump table plus one outlier: `default: if (x == 0x1000) {...}`; ternaries `p ? p : NULL` for the
  `beqz; nop; b; move zero` shape; `if (ok) {...} return ok;` for a single exit; literal case values
  passed to calls where the target loads constants.
- Shared case bodies, reverse compare order for sparse switches, `case X: break;` (alch325 ruling).

Avoid: heredocs, `python -`, shell chains. Skip: as alch319's hand-off and the alch322/325/329 Skip lists.
