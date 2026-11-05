# mwccgap pastes this in front of every function it assembles (tools/cc.py).
# splat's asm is already scheduled, so the assembler must not reorder or use $at.
# Same approach as decomp-kit's templates/ps2/include/mwccgap.inc (CC0).
.include "macro.inc"
.set noat
.set noreorder
