# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: build/alch316/rc.txt
(instruction counts). Copy the .py/.txt tools from worker_tools/alch325 (apply.py, guard.py: set R; the
newer scripts find the worktree themselves). PS2 layer 23DC20..261EF0 is out.

alch325 (log "## alch325"): exact igPsx2VisualContext::vfuncBC, func_001B05C0, igPsx2ImageConvert::vfunc58,
igImage::vfunc7C. Slot 0x58 of igImageConvert now returns igImageConvertFunc; igImage/igPsx2Image slot 0xA8
and func_001A2180 return bool. vfunc58's `case X: break;` arms wait on a ruling.

Open targets, in order
1. igPsx2VisualContext::vfunc438 (208; VU0 macro code: vmulx/vmula/vmadd, lqc2, qfsrv, prot3w in inline
   asm per the owner's VU0 exception; igVisualContext::vfunc438 is its larger twin).
2. func_001D43A0 (200, float-heavy), igPsx2Image::vfuncA0 (typed), then on up rc.txt.
3. func_001C7750 (guarded; row: switch order), func_001B6630 (row), vfunc110.

What worked
- Shared case bodies (`case 0x10: case 0xF:`, `case 7: case 8: default:`) where the target falls from
  one case's first store into the next block; a value set in both arms of an if rather than before it.
- Nested switches with cases in reverse compare order (MWCC compares last-first) on the first try.
- `andi 0xFF` on a slot or helper result: the callee returns bool; an unmasked pointer test: the slot
  returns the pointer type.
- Stack slots: locals declared later get lower addresses; move a declaration after an igRef to swap.
- An apparent `if (!name) return` can be igStringRef's own null test: check where the null path goes.

Avoid / dropped
- func_002603E0 pointer parameter; func_001BF7D0 packet as int (see alch322's notes).
- Heredocs, `python -`, multi-step shell chains.
Skip: as alch319's hand-off and the alch322/alch325 briefs' Skip lists.
