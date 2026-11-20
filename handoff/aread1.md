# aread1 hand-off (Alchemy readability, alchemy_238790)

Done: every function in `src/alchemy/alchemy_238790.c` has a comment, and the unit has an opening comment.
The handbook (2.4) has three new aread1 bullets, `docs/alchemy-classes.md` one note, and `config/renames.tsv`
block `# aread1` has eight rows: the interfaces' slot 0x58 is `update`, slot 0x54 is `getValueMetaField`.
`rename.py --apply --lane aread1 --dry-run` touched 8 files (headers, 1DDC30, 238790) with no refusals.

How: `build/aread1/addcomments.py FILE` writes one-line comments above the meta boilerplate
(instantiateVtable, registerClass, arkRegister, getClassMeta, getStaticMeta, getMeta, instantiateFromPool,
arkRegisterFields from its `names[]`). It skips any function that already has a comment, so it can be
reused on other Alchemy units. Base names come from `X::arkRegister`; `func_0015F280`/`func_0011F6F0` map to
igObject/igObjectList. Add a mapping for other `func_` bases. `build/aread1/manual.py` holds the hand-written ones.

Left open (not named, on purpose):
- igDataPump slots 0x34 (empty) and 0x40 (re-finds `_destMeta` after load): both come from igObject's
  placeholder slots, so a name would rename the whole igObject family. Name them when igObject's 0x34/0x40 are known.
- `func_0023DA10/20/30`: registry thunks (int, string, bool) to 0x166100/0x1661C0/0x1668A0. The class
  is unknown (hard-functions row 118). They could become `ig_registry_*` under namefill3 once the targets are named.

Next unit candidates: small Alchemy units with many boilerplate members, where addcomments.py does most of the work.
