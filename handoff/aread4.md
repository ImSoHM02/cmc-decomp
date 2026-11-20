# aread4 hand-off (alchemy_1027D0 readability)

- Done: a file comment and a comment above every function of `src/alchemy/alchemy_1027D0.c`.
  Meta boilerplate through aread2's `addcomments.py`; attribute slots and setters by pattern and
  a key-to-comment table (`build/aread4/comments3.py` + `hand4.py`); `setters.py` rewords the
  one-line setter comments that proselint flags as restating the name.
- Rows (`config/renames.tsv`, block `# aread4`): igAttr slot 0x58 `apply` and 0x60
  `readFromContext` on igAttr and all 49/50 overrides (generated from `symbol_addrs.txt` by
  `build/aread4/rows.py`), and igMaterialAttr 0x7C/0x80/0x84/0x88 `setDiffuse`/`setEmission`/
  `setAmbient`/`setSpecular`. Comments already say "Slot 0x58 (apply)"; after the rename the
  slot numbers can stay.
- Not named, role still open: igAttr 0x54/0x64/0x70 (empty everywhere here), 0x68 (frees what
  the attribute holds in the context) and 0x6C (forwards to 0x58; igGeometrySetAttr's only builds
  the render list), igViewportAttr/igColorMaskAttr 0x78, igStencilFunctionAttr 0x84/0x88.
- Not read: `func_00113D50` (asm; three traversal callers in alchemy_1DDC30 and 0x114410 mode 2),
  and when the ark core runs the functions queued with `0x15E080` (two of them drop this file's
  singletons, so probably at shutdown).
- Handbook 2.5 has a "Defaults and sharing (aread4)" bullet.
