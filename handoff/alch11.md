# alch11 chain hand-off (alchemy_1169E0), last lane alch13

Done so far: alch11 75, alch13 63, all exact, no misses, so no hard-functions rows.
Read `docs/matching-log.md` "## alch13" and "## alch11" for the exact forms.

## Open targets, in order
1. Quick ones found last:
   - `arkRegisterFields__19igPsx2ThreadManagerFv`, `...21igPsx2CallStackTracerFv`: `_Meta->_writeProxy = igThreadManager::getClassMeta;` (0x40, parent's getClassMeta).
   - `arkRegisterFields__9igIntListFv`: the typed form; `func_001254C0` is `registerClass__14igIntMetaFieldFv` (`j func_0015E780` with its arkRegister). Name it, then add the class to `gentyped.py`'s run.
   - `func_00128E20` (`j func_0013FB80`), `func_00123E80` (`j func_0014DF50`) and the family they belong to: one-jump functions handed to `func_0015E080`; `func_0015E080` itself is a short tail call into `func_00136FD0`.
2. Field setups, 57 left: `fseq.py` prints each sequence. Every shape is proved already in alchemy_18D5C0 and alchemy_1027D0:
   - `field = (igObjectRefMetaField*)func_0015DB30(meta, first); if (!X::_Meta) { X::_Meta = func_00120590(D_00470908->_metaObjectPool); } field->_metaObject = X::_Meta; field->_construct = true;`
   - `func_0014CB20` int, `func_0016A420` string, `func_0013F9F0` int*, `func_0016DF50` uint, `func_0016E2D0` ushort, `func_001375E0` bool, `func_0016E130` ulong, `func_00138B10` char, `func_00169EA0` short: default-value setters over slot 0x84. Pass the value; the pointer one takes a local.
   - Prototype copies: `func_0015DB50(meta, "name")`, `indexOf`, `func_00160A90`, `func_0015DAA0`.
   - Next simplest: igEnumMetaField, igMemoryFile, igPluginRepository, igIntList, igCompoundMetaField, igQueue, igMemoryPoolContextInfo, igInfo. A symbolic reader of the assembly (registers to expressions, store order kept) would generate most of them; `sh.py -m NAME` prints the part between the table calls.
3. Two-argument constructors with work left: `__internalObjectList` (`0x14CB60`, `_data = pool->vfuncC4(0x10)`: give `igMemoryPool::vfuncC4` a signature through the sigbase flow), `igMetaField` (`0x15C280`) and `igMetaObject` (`0x15D470`), both with a counted string and `D_00470A60`, so `NON_MATCHING`; `igObject` (`0x15ED70`, bitfield clears, then a byte at 0x7 from the virtual at slot 0x154 of what `func_00152580` returns).
4. `func_0015F540`, igObject's own instance function (M0107 with 4 calls, `func_0015ED30`).
5. `func_0018AC00`, M0106 shape: parent `func_00185920`, vtable `D_0045E430`: find the class first.
6. M0009 belongs to `names1`: leave it. Then `genslots`' skips and the rest of the survey under "## alch10".

## What worked
- `build/alch13/t/`: alch11's set with lane paths, plus `gen106.py`, `ct3.py`, `gen107b.py`, `gentyped.py`, `gen2.py`, `app3.py`, `app4.py`, `sh.py`, `ctq.py`. The harness refuses compound commands holding `$PY`, for-loops over `sed`, or `git` after `;`: split them.
- `step.sh BLOCKS`, then `chk.py BLOCKS -v`: under a minute for a batch. Gates only after that (4 minutes with a symbol change), so one gate per batch.
- `chk.py` on a joined file of all blocks shows everything still exact after later header changes.
- A `T::T() {}` that misses by stores to members means those members are `igRef`/`igStringRef`, not plain pointers.

## Avoid
- A regex for `func_001...` in generated bodies also catches `func_0015DB70`: restrict it to the table line, or the unit gets illegal overloads (`app3.py` did this once).
- `genfields.py` prints factories as `D_001xxxxx`; fix them (`app3.py`) before `step.sh`.

## Half-done
Nothing uncommitted. No gate proposals: 0 WARN/HIT.
