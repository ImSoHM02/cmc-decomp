# alch252 hand-off (class finding for skipped Alchemy functions)

Done (exact, unguarded): func_00134EF0, func_00135F90 (igArkCore; new fields 0x15, 0x54
`_eventTracker`, 0x75 `_failOnDllVersionMismatch` in include/alchemy/igArkCore.h), func_00138980
(igCharArrayMetaField default setter), func_00220BB0 (local view `UnkMorphNode`, invented).

How classes turned up
- Callers through a global: D_00470908 is the ark core (func_00134CD0/func_00134DA0 pass it).
- Traversal callbacks: func_00207370 copies 17 {meta, callback} pairs from D_003F6750; run
  `py -3 build/alch252/metamap.py` (copy from F:/dcw or this branch) for slot -> meta; callback k is
  the word at D_003F6750 + 8k + 4. Unnamed metas sit in the reverse-alphabetical _Meta block
  (`grep _Meta__ config/symbol_addrs.txt`), which bounds the class name.
- igOsServices (include/alchemy/igOsServices.h, sig30) owns vtable 0x45E430.

What worked
- `if (answer == 1) return; if (answer == 2) flag = 1;` for a `beq 1 / bne 2` tail (switch fails).
- A `char* data = (char*)p->_default;` local gives `addu base, index` (direct cast-index gives the
  other order).

Open targets, in order
1. func_001869F0: igOsServices slot 0x7C. Returns a 4-byte struct by value (hidden a0), calls
   `this->vfunc50(1, a2, a3)` (its own struct return into a stack temp), returns D_0042B270's value.
   Needs slot 0x50/0x7C typed in igOsServices.h (check no mangled definitions change first).
2. func_002247F0 (node class with meta D_00472D58, callback func_0020B170 -> func_00224A60 ->
   func_00224540 -> func_00224380): an UnkXxx view with an igNodeList* at 0x3C, same loop as
   func_00224760 without the NULL test; count read once before the loop.
3. func_0021CE00 (caller func_002098A0 = callback of meta D_00473010), func_0022B160, func_00225D90,
   func_00205670 (D_00473CA8 type), func_0016C0D0 - not looked at.
Avoid: same lists as handoff/alch239.md and handoff/alch241.md.
Rows: none new.
