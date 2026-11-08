# alch14 chain hand-off (alchemy_1DDC30), after alch44

Read `docs/matching-log.md` "## alch44", then "## alch40". Rows: hard-functions "near misses" (alch38) and "slot 0x20".

## Open targets, in order
1. **Small module functions still asm** (from `lssm.py 0 56`, skipping `sw zero,0(a0)` bodies):
   - `0x2281D0`: `func_00200C80(manager, sorter->_8->_C)`; igSorter's 0x08 is `_pad08` in its header, so name the field first (add a member, don't rename).
   - `0x21CE00`: `obj->_74->_data[index]`; find the owner from the caller `0x2098A0` (elements of a node's 0x1C list).
   - sret `igRef` getters: `0x202E40` (`_C`), `0x21E160` (`_10`), `0x21B260` (string ref of `list->_data[0]`), `vfunc58__15igShaderFactoryFv` (returns a null ref; signature from its override `0x2158F0`: sret, a1 with 0x20, a2).
   - `0x204BB0` (bit `index` of a byte at 0x40 when `index < 8`), `0x227E60` (`_C ? func_0022EA60(b, _C) : 0`), `0x208110` (strcmp callback over `->_8` with a default string `D_003F0408`), `0x1FF4A0`.
2. **By size:** `build/alch44/lssm.py MIN MAX` after `build/alch44/t/targets.py 100000 > build/alch44/targets.txt`.
3. **Near misses:** `0x2375B0`, `0x22DD10` (rows); `vfunc20__18igAttrStackManagerFi` (slot 0x20 row).
4. Template `_Meta` getters `0x238360`..`0x238550`: ruled to stay asm.
5. igActor's slot 0x8C body (`vfunc8C__7igActorFP17igCommonTraversal`, `0x209200`) is now typed; its body is still asm.

## What worked
- A slot whose arguments are known: change the header line, rename the mangled name in `config/symbol_addrs.txt` and the `INCLUDE_ASM`, then re-run `configure.py` (re-splits, about a minute) before building. Return types don't change mangled names.
- Callers in other units (`grep -rn func_X asm/nonmatchings`) give the owner and argument types fast; `.word func_X` in a data table marks a callback.
- `putm.py FILE`, `cmp.py NAME...`, `fin.py` as before.

## Avoid
- `_count++` push spellings (row "igCommonTraversal's time stack").
- Explicit member template instantiation (3.0b52 refuses it).

## Half-done
Nothing uncommitted. No gate proposals.
