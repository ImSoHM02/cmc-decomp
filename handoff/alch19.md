# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7 exact. Read `docs/matching-log.md` "## alch85" and "## alch82".

## Open targets, in order
1. `func_001A3750` (alpha doubler, next to the exact `func_001A36D0`): the blocks file is `build/alch85/b3.c` in alch85's worktree (copy the switch, case 7 first). Only miss: the target zero-extends (`andi 0xFF`) before `nor` in the `~a << 1` arm. Tried: `unsigned char alpha` local, and `~pixels[3] << 1` directly. Next: `if (a & 0x80) a = ~a;` then one `<< 1`, or an `int` local with `(unsigned char)` on the `~` operand only if the codegen shows it.
2. `func_001A0890` (192): `bool (igImage* image, IG_GFX_TEXTURE_FORMAT format, igImageConvert** converter)`: calls `(*converter)->vfunc58(_order, _pfmt, format, _px, _py)`, then the 0x10001 / `_pClut->_0C > 16` checks. Needs igImageConvert's pure slot 0x58 typed (and igPsx2ImageConvert's 0x58, body `func_001B7F70`, symbol rename): check its C callers first.
3. `vfunc70__7igImageFv` (192): sets `_pfmt`, unless uninterpreted calls `func_001A2F10(fmt, 7 out pointers)` and copies to 0x40, 0x48, 0x1C, 0x20, 0x24, 0x28, 0x54, then `func_001A27B0(this, _pfmt, _px, _py, &a, &b, &c)` and `_pz = b`. Stack slots 0x2C..0x4C: guess the local order from the offsets. No other C caller of igImage 0x70 found; slot retype to `(IG_GFX_TEXTURE_FORMAT)`.
4. `vfunc64__19igPsx2VisualContextFv` (144): blocked on igContext's placeholder 0x64, whose empty body `igContext::vfunc64()` is in `alchemy_1169E0.c` (another unit): retype both together (`igDriverDatabase*`) when that unit is free.
5. `vfunc404__19igPsx2VisualContextFv` (160): needs `igPsx2TexEntry` fields 0x14, 0x20, 0x24, 0x34 (object, slot 0x64), 0x48, 0x51 and `D_003F3930`.
6. Write-by-size: copy `build/alch85/lsown.py`, `sa.py`, `t/` (replace the lane name), run `t/targets.py 100000 > build/<lane>/targets.txt`, then `lsown.py 0 100000`. Almost no owned functions are left; the rest are module functions (`igImage`/`igClut` helpers around `0x19E000`-`0x1A4000`).

## Skip
- `vfuncA0__20igExternalImageEntryFv` (igRef release lines through `func_0015F5D0`), and the alch82 skip list: `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`/`0x1BE960`.., converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`...

## What worked
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep`; a slot retype needs the `symbol_addrs.txt` name, the `INCLUDE_ASM` name and `configure.py --split` before the try.
- Register puzzles in loops: block-top declarations in the target's register order (`func_001A3580`).
- Switches: MWCC tests the cases in reverse source order.
- `tools/unguard_loop.sh UNIT build/<lane>/report.json` after the gates.

## Half-done
Nothing uncommitted. No gate proposals.
