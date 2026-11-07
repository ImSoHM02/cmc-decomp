# alch11 chain hand-off (alchemy_1169E0), last lane alch23

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45 (see `docs/matching-log.md` "## alch20", "## alch23"). No misses in the source and no hard-functions rows.

## Open targets, in order
Tools: copy `build/alch23/` from the alch23 worktree (alch20's scripts with paths changed: `ls2.py`, `try1.sh BLOCKS DECL`, `drop.py`, `ren2.py`, `t/sig.py`, `t/applysyms.py`, `t/targets.py`). Refresh `targets.txt` first: `python build/<lane>/t/targets.py 100000 > build/<lane>/targets.txt`, on a restored unit with no gate running.
1. By size: `ls2.py 48 48`, then 64, 80 (owner, resolved slot declaration, body; skips template members).
2. Arena getters: `func_0017C180` (igArenaMemoryPool 0x88, `unsigned long`, `lwu` at 0x808 of the state), `func_0017C340` (0x7F0), `func_0017C320` (0x7EC / 2, signed). `_arenaState` is now `struct igArenaState*`, incomplete: these need the struct's members (a header decision; the two non-virtual ones have no owner read yet).
3. `igContext::vfunc54` (`func_00139D60`): only `jr ra`, but igVisualContext overrides it as `bool vfunc54(int)` and callers use the result. A `bool` body with no `return` needs a ruling; ask before writing it.
4. Left at 16 and 32 bytes, unowned (each needs a class or view): `func_00135570`, `func_00135580` (`igArkCore` 0x394, 0x398); `func_0015AB70`, `func_0015AB90`, `func_001691E0` (pool at 0x30 of `D_00470908`); `func_00136F70`, `func_00136FC0`, `func_00136FD0`, `func_0013DA40`, `func_00159750`, `func_001681C0` (jump to a list function on a member); `func_0015CA30`..`func_0015CA50`, `func_0015CFF0`..`func_0015D010` (read `func_0015C970`, `func_0015CF50` first); one-field setters `func_00137620`, `func_00137630`, `func_0014D260`, `func_0014D270`, `func_001558C0`, `func_0016C4C0`, `func_0016C4D0`, `func_0016CE90`, `func_0016CEA0`.
5. Slots: `igMetaField::vfuncD4` (`func_0015CE80`), `vfuncDC` (hidden return, `this` in `a1`); `vfuncAC` (`igMemoryRefMetaField`, `func_0015B9F0`); `vfuncA4` (`func_0015CF30`); `igObjectDirEntry` 0x58, 0x64 (`func_001619F0`, `func_00161350`, counted store); `igProgramFile` 0x6C (hidden `igResult`; its parent is `igObject`, so its own line can change).
6. `D_0042B278` slots: `ls2.py 16 32 | grep D_0042B27`. Older list: compare-and-call at 11 instructions, `sscanf` parsers at 13, `instantiateFromPool`, two-argument constructors, `func_0018AC00`.

## Leave
- Template members (0x18D160-0x18D550, `igTDataList<T>`, `igTObjectList<T>`, names with `<`) and `igRef<T>` destructor copies: data move.
- `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, and the `vfunc28` of igCompoundMetaField, igDependencyMetaField, igMemoryDescriptorMetaField: defining them makes the compiler write the class's vtable (multiple definition at link). Data move.

## What worked
- Most classes do not declare the slots their vtable overrides: add an `add` line in the `.sig` (`Class|SLOT|decl|add`), but not for a class whose vtable is still in the data split (link failure).
- Slot signature changes across 16 headers moved no score outside the unit (gate run about 2.5 minutes).

## Avoid
- Never run gates while editing the unit; don't read `asm/nonmatchings` while a gate runs after a symbol change.
- `try1.sh` compiles only the unit: a clean `try1.sh` can still fail to link (vtables). Gate before committing.
