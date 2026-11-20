# rentool1 (2026-11-20): rename.py takes template members, asks clang about fields, and sorts out its old refusals

- Template members: a row may name `name__<len><Template<args>>F...` (`getElementMeta__35igTNonRefCountedObjectList<6igAttr>Fv`); template class bodies count as classes, so a template's instances, its body and its base form one family. The 77 `getElementMeta` rows from `tools/anames.py --element-meta` are appended to `config/renames.tsv` (block `# rentool1, 2026-11-20`, lane column anames2). Test apply: 77 new, split and build OK, files reverted.
- Fields: when an access stays untyped and clang is available, `tools/fieldref.py` settles it; `RENAME_NO_CLANG=1` keeps the old resolver alone. `UnkActorBase.cost` and `ScriptState.value` (as scratch rows `build/rentool1/two.tsv`) are refused without clang and apply with it (28 edits). `fieldref.py --compare`: 48/48 rows agree (32 same spans, 16 gone).
- The 268 refusals of `--apply --dry-run` at a16dce39:
  - 242 applied member families (`vfunc60__...` to `readFromContext__...` and the like). The family check took the new name in the family's own classes for a clash. Fixed: an applied family's top is found through its new name, and only a base above it counts.
  - 2 applied chains: `D_0046E270`/`D_0046E230` to `__vt__13UnkTimedTrack`/`__vt__12UnkAnimTrack` (now `TimedTrack`/`AnimTrack`). Fixed: any mangled new name follows the later type rows.
  - 1 field row on a type's old name: `UnkFileReq.unk0C` (now `FileReq.data`). Fixed: the row follows the type row.
  - 1 applied row refused for a duplicate: read42's `func_00326690` -> `stage_light_get_transform`. Fixed; namefill5's second row for it (`light_get_transform`) is now stale.
  - 21 stale, printed as `stale:`: 5 type rows whose names folds removed (UnkBoardView, UnkCamSlot, UnkCardScale@game_37E970, UnkObj2B2860, UnkObj2B2B40); 15 field rows on fold4's BoardView, UnkBoard2C, UnkBoard2E7 and the Board views of 2BFB00 and 2CB350; namefill5's duplicate.
  - 1 real, unapplied: `UnkBank@game_2B7750` -> `Image2DBank`, refused because game_337FF0 has its own local `Image2DBank` (its view of the same `g_image2d_bank`). Fixed: a unit row is refused only when the new name is in its own unit or `include/`. Applied in the test, build OK.
  - Malformed: none.
- After the fixes, `--apply` on the tree: 0 refused, 22 stale (read41's pending `UnkCamStrip` row, folded by fold7, joins them), 78 new rows; `--check`: 0 old names left.
- Open: a stale type row cannot be told from a new row whose names are both misspelt; a lane checks that its own rows are not stale. The fieldref fallback runs only on rows that still have untyped accesses: it does not cross-check every row.
