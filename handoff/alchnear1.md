# alchnear1 hand-off (Alchemy near-miss drafts, 99.74-99.99%)

Units: alchemy_1DDC30, alchemy_1169E0, alchemy_1911B0, alchemy_18D5C0, alchemy_251940.
Scripts: nearmiss7's set, copied to `build/alchnear1/` and edited for Alchemy
(`t.sh alchemy/UNIT TAG`, `chk.sh alchemy/UNIT FUNC`, `putbody.py`/`unguard.py` take `alchemy/UNIT`).
Builds of these units took about 20 s each in try.sh (alchemy_1169E0 included).

Done this lane (rows carry an `alchnear1` note):
- func_00168E40: 2 -> 1 diff (image compared on the left); kept guarded. Left: the `bne` operand order.
- func_00203400, func_0014B870, func_00202F60, vfunc54 igAnimationDatabase, func_002543B0: one try or a
  declsweep each, no change; the rows say what the frame or colouring needs.
- vfuncE8 igStackMemoryPool: see its row; the function-level `align`/`padding` with
  `padding = align - 1; padding &= align - (_stackPtr & padding);` in the checked loop puts align in s0 and
  coalesces padding with the mask as the target does (15 diffs, rotated temps only; declsweep: no order helps), in
  the row.

Needs a ruling (no try spent): vfunc12C igPsx2VisualContext is EXACT with a doubled `if (light)`
(row 456, block `build/alch122/b3.txt`); vfunc20 igPsx2VisualContext needs an earlier `stack` use (colour2).

Open targets, in order (not touched this lane): func_00135790 (stack slots: tags vs results),
func_001C8800 (frame +16 bytes), vfunc2B8 (operand order), func_00189B90 (append colouring),
vfunc78 igPointSpriteExt, func_001C3E40, readPad, vfuncB0 igVertexArrayHelper (argument loads),
vfunc20, func_00188020, func_0013E110, init igPsx2ControllerManager, func_0020C600, vfunc60/vfunc68/vfunc54
igTransformSequence1_5 (wait on vfunc54's row and the `(int)cycles & 1` ruling), func_001A2F10, func_00208A10.
Most rows already name an mwdump as the next step: the stack-slot ones (func_00203400, func_00202F60,
func_00135790, func_001C8800) likely share one answer in the frame pass.
