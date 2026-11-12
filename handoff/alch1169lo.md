# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch421)
Scripts: `build/alch421/` (alch416's and rename41's .py with R set in apply.py and guard.py;
opdiff.py reads `build/try/alchemy_1169E0.chk`). Blocks start with `//== NAME`. One try ~45 s.
Edit blocks with small Python scripts (`fix1.py`..`fix8.py`) or the Edit tool (macro lines end
in a backslash: heredoc Python mangles them, use `chr(92)`).

Done in alch421 (matching-log "## alch421")
- igEventTracker `vfunc60` (encoder): guarded at 1091 vs 1093, equiv NOTE only; block
  `build/alch421/v60a.txt`; row in hard-functions.md. What worked: the signed varint as
  `if (v < 0) { end = -1; sign = 0x40; } else { end = 0; sign = 0; }` and
  `for (;;) { *p = v & 0x7F; v >>= 7; if (v == end) { if ((*p & 0x40) != sign) {...} break; }
  *p |= 0x80; p++; } p++;` (continuation out of line as the target); bool inlines for every
  filter/flag test (new header members `isNotificationTypeOn`, `isDetachingAllocations`);
  `unsigned int flags` declared before `int group`; `p++` (length byte) inside each case;
  `_flags |= 2;` before `int arg = 0; int file = -1;`; `buf[1] = (char)length - 2;`;
  grow test via `_eventRecords->setCapacity(cap * 2, sizeof(char))`.
- Left in vfunc60: (1) the `_x10` varint runs on a copy of p in a2 in the target; (2) the
  target re-reads `_count` inside setCapacity (draft keeps the first read).

Open targets, in order
1. vfunc60 left items (row): grow test with a `records` local next (operand order tried: no change).
2. igEnvironmentMapShader2 `vfuncB8` (alchemy_1DDC30, 84 instr; base version): C8, BC, C4 with
   manager; `_configured = true`; with `_envMapTexture` an igAttrList from instantiateFromPool,
   func_00161B00 appends, `_applyType` = 2, func_00211920 / func_00114410 as in the Psx2
   vfuncC4, four appends. Template: rename41's Psx2 `vfuncB8` (`level > 2`).
3. igVertexArray2Helper `vfuncEC` (alchemy_1911B0) per its row: first the float loop written out
   with its own typed locals and the `(unsigned char)` mask (block `build/alch421/ec6.txt`).
4. igEventTracker `vfunc90` (1176, the formatter), per alch416's notes in the matching log.
Skip: the alch421 brief's skip list; allocator family; func_00155FA0, func_00157810.
