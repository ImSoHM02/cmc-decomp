# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2 exact. Read `docs/matching-log.md` "## alch34" and "## alch31".

## Open targets, in order
1. igPsx2PointSpriteExt 0x88..0xA8 (`0x1BF410`..`0x1BF780`). Shape and slot map are in "## alch34". Work order: give igVertexArray 0x6C, 0x70, 0x9C..0xA8, 0xC4 their signatures (read igPsx2VertexArray1_1's own bodies for them; its header overrides are `()` placeholders too), then igPointSpriteExt 0x88..0xA8 (`(int index, T* value)`, parents at `0x1A6B60`..`0x1A6F10`, renaming their `...Fv` symbols and `INCLUDE_ASM` lines), then the six-plus-three bodies. 0xA0..0xA8 (`0x1BF5F0`, `0x1BF730`, `0x1BF780`) are not read yet.
2. PNG read callback `0x1B03B0`: waits for lane alch33 (igFile slot 0x64 as `(void* buffer, int size, int count)`).
3. igImage 0x54 body (`0x19FC70`, `vfunc54__7igImageFP7igImageb`): large copy, now has its signature.
4. By size: `python build/alch34/lsown.py 8 160 P2` (and `ig`, `-`). After each batch `tools/unguard_loop.sh alchemy_1911B0 build/report.json`.
5. Earlier rows: `func_001A3680`, `func_001A8090`, `func_001A4030`; field setups for igVisualContext, igPrimLengthArray1_1, igPsx2VisualContext, igPsx2VertexArray1_1.

## What worked
- Copy alch34's scripts file by file into `build/<lane>/` (never the folder: `gates.sh` and `report_start.json` are the lane's own), `sed -i 's/alch34/<lane>/g'`, refresh `clean.c` from the unit, `t/targets.py 100000`.
- Small renames: edit the unit in place with sed, write `syms_X.txt`, `t/applysyms.py syms_X.txt` (read all output), then gates. A rename whose C caller is in the same unit: replace the call and drop the `extern "C"` line.
- Overrides calling the parent through an intermediate class (`igFileImage::vfunc54(other, flag)`) resolve to igImage's symbol and are exact.
- `bool` parameters pass through untouched (no `andi`) when forwarded to a `bool` parameter.

## Avoid
- `getMeta` definitions in C outside `NON_MATCHING`; the instantiateVtable bodies.
- Never run gates while editing the unit.
- Compound shell commands with `$(...)` or heredocs into python are refused by the worktree guard: write scripts with the Write tool and run them in a separate call.

## Half-done
Nothing uncommitted. No gate proposals this lane.
