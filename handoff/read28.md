# read28 hand-off (game_300F70 names)

Rows: `config/renames.tsv` block `# read28, 2026-11-20` (sound queue handlers, layer2d unit
texts, BattleMgr/BattleObj and their functions). Every function has a comment.
Left unnamed (asm, purpose open): `func_00300FB0`, `func_00301730`, `func_00301DB0`,
`func_00302900`, `func_00302FC0`, `func_00303620` (sound commands); `func_00303B00`,
`func_00303C40`, `func_00303D40`, `func_00303F90`, `func_003041B0` (sound/camera);
`func_003066B0`, `func_00306850` (object message processor); the four `return 1` sound
handlers; `func_00309B00` (scale helper). `func_00304A20` is named by role only.
Struct proposals (byte-neutral, for a code-change lane):
- fold `UnkObj306310` and `UnkObj306490` into `UnkMgrObj` (BattleObj): changed 0x30, flags
  0x38, msgNum 0x3C, layer 0x3F, scale 0x78, rgba 0xB8, alpha 0xBD, text 0x1A4, keys 0x13A8,
  actor 0x13B0, dx/dy 0x13B4/0x13B8;
- `UnkKeyList`/`UnkKeyNode` are `IntList`/`IntNode` (game_341B00 destructors);
- `UnkSlots1400` is `Layer2D`, `UnkFlags30` is `Layer2DUnit` (dirty at 0x30);
- `UnkSong300` (D_0049BF34) and `UnkVolume300` are the same 0x4C voice-set record.
