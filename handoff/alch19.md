# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10 exact. Read `docs/matching-log.md` "## alch82" and "## alch77".

## Open targets, in order
1. `vfunc1A4__19igPsx2VisualContextFRC7igVec4f` (slot retyped already): the 0x18C body plus a flags block. Target keeps `int* p = &material->_48` (material re-read after the copy), loads `old = *p`, puts `*p |= 1` first (any of x/y/z non-zero: `0.0f != color.x || ...`), else `*p = old & ~1`; then re-reads the material and `if (old != m->_48) m->_48 |= 2`.
2. `vfunc1C0__19igPsx2VisualContextFPv`: same setter family on the colour at 0x50 (208 bytes); retype the base's `vfunc1C0(void* arg)` to `(const igVec4f&)` only if no C caller passes a `void*` (grep first).
3. `vfunc404__19igPsx2VisualContextFv` (160): needs `igPsx2TexEntry` fields 0x14, 0x20, 0x24, 0x34 (object, slot 0x64), 0x48, 0x51 and the table `D_003F3930`.
4. `vfunc64__19igPsx2VisualContextFv` (144): five `func_0013C8F0(database, n, D_004355E8/F0/F8)` calls; the slot is igContext's placeholder 0x64, which would take an `igDriverDatabase*`: check igContext's other subclasses first.
5. `vfunc64__18igPsx2VertexStreamFv` (176), `vfunc48__20igPsx2VertexArray1_1Fv` (176): read, not written.
6. Write-by-size: copy `build/alch82/lsown.py`, `sa.py` (compact asm), `t/` (replace the lane name), refresh `t/targets.py 100000 > build/<lane>/targets.txt`, then `lsown.py 141 260 | grep -v " - "` lists named class methods by size.

## Skip
- `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`: three forms missed (direct, float locals 13 vs 14, `igVec2f v = *value` 20 vs 14). Target: lw table, both lwc1, then 0.5f built late, `x * c` operand order. Only an inline scale helper is left untried.
- As before: `func_001BD2E0` (row), `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`/`0x1BE960`.., the converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, `func_0015F5D0` lines, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`...

## What worked
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep`. A slot retype renames the symbol: edit `config/symbol_addrs.txt`, the `INCLUDE_ASM` name and the block's `//==` name, run `configure.py --split`, then try (otherwise "not found (base)").
- `tools/unguard_loop.sh` needs a report of the current source: run the gates after `--keep` and pass `build/<lane>/report.json` (with `report_start.json` renamed functions stay guarded as "not exact").
- Setters comparing a whole igVec4f: `igVec4f::operator==` (alch82, pending ruling).

## Half-done
Nothing uncommitted. No gate proposals.
