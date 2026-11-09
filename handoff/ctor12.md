# ctor12 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor12"; `handoff/ctor11.md` for the survey groups.

## Done (each byte-identical on a full build; all EXACT in try.sh on the first attempt)
- 1169E0: `__internalObjectList(igMetaObject*, int)` (`_data` from the object's pool slot 0xC4,
  16 bytes; `_count = 0`), `igMetaField(igMetaObject*, int)`, `igMetaObject(igMetaObject*, int)`
  (member stores in the asm order; `_fieldName = NULL` / `_name = NULL` / `_poolName = NULL` are
  the igStringRef `operator=(const char*)` inline). One commit per class.
- 1911B0: `igVisualContext::igVisualContext() {}` (empty body: igContext's implicit constructor,
  the igRef members, the two igMatrix44f and the igRef<igVertexArray2>[16] array give the code).
  0x199AD0 named `__ct__23igRef<14igVertexArray2>Fv` in `config/symbol_addrs.txt` and its stub
  dropped: our C emits the copy there.
- 1169E0: igObject's `igObject()` and `igObject(igMetaObject*, int)`; the count word gets a
  `_countBits` bitfield view (23-bit count, 1-bit flag, 8-bit pool index) in igObject.h's union.
- survey.py rerun: 52 open copies, none right after a C caller.

## Open, in order
1. igVertexArray2's ivt (0x192800) and its copy 0x1928D0: still blocked by 0x109260's name (the
   `_internalBuffer` destructor call goes there; see ctor9-ctor11 rows). Skipped per brief.
2. The 36 end-of-class copies and the 20 after asm/template owners (ctor11's table): research lane.

## Scripts (build/ctor12/, gitignored)
`apply.py UNIT BLOCKS` (replace INCLUDE_ASM lines with try.sh blocks, unguarded), `split.py BLOCKS`
(one file per block, for per-class commits), `fb.sh` (full build), `b1.txt`-`b3.txt` (the blocks).
