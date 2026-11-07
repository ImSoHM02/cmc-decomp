# alch11 chain hand-off (alchemy_1169E0), last lane alch20

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 see `docs/matching-log.md` "## alch20". No misses in the source and no hard-functions rows.

## Open targets, in order
Run `build/tools-shared/venv/Scripts/python.exe build/alch20/t/targets.py 100000 > build/alch20/targets.txt`, then `ls2.py MIN MAX`, on a restored unit with no gate running (a symbol change regenerates the split and the `.s` files vanish meanwhile).
1. Slots at 48 bytes and up, by size: `ls2.py 48 48`, then 64, 80. `ls2.py` prints the owner, the resolved slot declaration and the body, and skips template members.
2. Left at 16 and 32 bytes, unowned, each needing a class or view:
   - `func_00135570`, `func_00135580` (`igArkCore`, 0x394 and 0x398), `func_0015AB70`, `func_0015AB90` (slots 0xC4 and 0xF4 of the pool at 0x30 of `D_00470908`), `func_001691E0` (0x40 of it).
   - `func_00136F70`, `func_00136FC0`, `func_00136FD0`, `func_0013DA40`, `func_00159750`, `func_001681C0`: a jump to a list function on a member; class unread.
   - `func_0015CA30`..`func_0015CA50` (`func_0015C970`, method byte in `a3`) and `func_0015CFF0`..`func_0015D010` (`func_0015CF50`): igMetaField copy and alike helpers; read the two callees first.
   - `func_00137620`, `func_00137630`, `func_0014D260`, `func_0014D270`, `func_001558C0`, `func_0016C4C0`, `func_0016C4D0`, `func_0016CE90`, `func_0016CEA0`: one-field setters, plain or inline classes.
3. Slots left at these sizes:
   - `igMetaField::vfuncCC` (`func_0015D270`): `vfuncC8((char*)object + _offset, 1)`, but `igStringMetaField::vfuncCC()` is written with no argument: change both, then its symbol.
   - `igMetaField::vfuncD4` (`func_0015CE80`), `vfuncDC`: hidden return value, `this` in `a1`. `vfuncAC` (`igMemoryRefMetaField`, `func_0015B9F0`) and `vfuncA4` (`func_0015CF30`) not written.
   - `igObjectDirEntry` 0x58, 0x64 (`func_001619F0`, `func_00161350`), a counted store. `igContext::vfunc54` (`func_00139D60`) is an empty body under a `bool` declaration: read the subclass first.
   - igArenaMemoryPool 0x88 (`func_0017C180`), `func_0017C340`, `func_0017C320`: `_arenaState` at 0xC is really a pointer to the arena state (0x7EC, 0x7F0, 0x808). Header decision needed.
   - `igProgramFile` 0x6C returns an `igResult` by the hidden pointer, while igFile's 0x6C is `int`: read igProgramFile's parent, it is `igObject`, so its own line can change.
4. `D_0042B278` slots of classes not yet read: `ls2.py 16 32 | grep D_0042B27`.
5. The older list: 11 at 11 instructions, compare-and-call (`func_0018C8E0` is a template member, so check); 9 `sscanf` parsers at 13; 15 at 20, 16 at 25, 7 at 28; `instantiateFromPool` at 13; two-argument constructors; `func_0018AC00` plain class.

## Leave
- Template members (`igTDataList<T>` 0x44 and 0x54, `igTObjectList<T>` 0x58, names with `<` in `config/symbol_addrs.txt`): they come with the unit's template instantiations and belong to the data move.
- M0009 `igRef<T>` copies unless `dtsolve.py` marks them `L`.

## What worked
- `build/alch20/`: `ls2.py`, `try1.sh BLOCKS DECL`, `t/sig.py SPEC`, `t/applysyms.py syms_X.txt`, `ren2.py OLD=NEW` (a signature change after a name went in), `drop.py BLOCKS NAME`.
- Most classes do not declare the override though the vtable has it: a slot written for one needs an `add` line in the `.sig` (`Class|SLOT|decl|add`). "undefined identifier vfuncNN" or "declaration syntax error" means this.

## Avoid
- `igMemoryPool` 0x84 and 0x9C take `unsigned long` (`sd a2`). Read one sized store before typing a slot family, or the names need redoing.
- Never run gates while editing the unit, and don't read `asm/nonmatchings` while a gate runs after a symbol change.

## Half-done
`build/alch20/h3.c` with `h3.decl` and `h3.sig`: 49 blocks, all exact in `try1.sh` (igFile and igMemoryFile meta functions, `operator delete`, allocator thunks, `func_0015DB30` and other igMetaObject accessors, constant returns). Not committed: the link failed with "multiple definition" in the vtables and undefined references, because `h3.sig`'s `add` lines put `vfunc28` on igCompoundMetaField, igDependencyMetaField and igMemoryDescriptorMetaField. Drop those three blocks and `h3.sig`, rerun, gate. The allocators need `extern "C"` declarations of `malloc`, `calloc`, `realloc` and `free`: `<stdlib.h>` has no C guard. No gate proposals: 0 WARN, 0 HIT.
