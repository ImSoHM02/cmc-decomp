# relocscan1: false and missing references in data

- `tools/reloc_scan.py` lists data objects whose symbol words are probably numbers (default),
  numbers that are probably pointers (`--reverse`, every `.ctor` piece included) and the split's
  symbols outside every section (`--outside`). Run it after `configure.py --split`.
- Fixed: 45 number tables marked `can_reference:False` in `config/symbol_addrs.txt`
  (data_3FE1E4 0x800-step tables, `D_00409800` among them; data_416C18; data_43DB24 from
  0x43F0C8; `g_card_cell_rules`); labels for the 13 `.ctor` targets in init_45B6E0 and the type
  records at 0x425190, 0x425210, 0x4253F0; `config/ignored_addrs.txt` bans 0x00FFFFFF and
  0x10000000 upwards (snd_voice_song_fill's `%lo(D_20000001)` is now a constant).
- Open, in order:
  1. Labels invented from numbers stay (D_00407000, D_00409800 ... at 0x800 multiples inside
     data_3FE1E4's tables): find the tables' real starts from their code users, then `size:` or
     `ignore:true` the invented ones.
  2. VU1 microcode objects (`vu1_entry_*`, 8 rows of `reloc_scan`) hold symbol words; their names
     come from `config/vu1_symbols.txt` (`tools/vu1_symbols.py`): add `can_reference:False` there.
  3. `D_003FE928` (0x5A, func_0028B210, 0x5B, ...): read its user before marking.
  4. `--outside`: `D_00200001`, `D_0028B740/880/97C` in the SDK, `D_003B3960` (a fold, like
     fold_003B3970), `D_50AB80` (end of bss?), and the byte labels inside objects (D_003F8C4A ...).
- Docs: `docs/building.md` "Numbers and pointers in data", `docs/toolchain.md` 12 "Data words".
