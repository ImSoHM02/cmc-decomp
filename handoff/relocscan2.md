# relocscan2: invented labels in data, VU1 microcode, D_003FE928

- data_3FE1E4's archive offset tables: D_004027B0, D_00406640, D_00406EF0, D_00407F00, D_00408DF0
  and D_0040BB00 have `size:` up to the next table g_archive_tables / g_archive_unpacked_sizes
  names; the 12 invented labels (0x403000 ... 0x412800, none named by code, C or data) are
  `ignore:true` in `config/ignored_addrs.txt`. D_003FE5A8 (0x330 bytes of code func_0028B268
  copies to 0x80075000) is `can_reference:False`. 26 false symbol words in data_3FE1E4 and 2 in
  data_43DB24 (`D_00407800 + 1`, `+ 3`) are numbers now.
- `tools/vu1_symbols.py` writes every VU1 entry `can_reference:False`. reloc_scan: 9 maybe -> 1.
- D_003FE928 stays: it is {syscall, handler} pairs for SetSyscall in func_0028B268, and
  func_0028B210 (a word copy, syscall 0x5A) is a real pointer. Its 0x0028B780 (syscall 0x54) is
  probably a pointer into the SDK's hand-written handlers, left a number (needs an SDK label).
- Open, in order:
  1. data_43DB24 has about 30 labels no code or data names (D_00440000, D_00450000, D_00457800 ...):
     same two-step fix once their tables' starts are read.
  2. `--outside` (64): D_0028B740/880/97C are `alabel`s in sdk.s and also absolute in
     undefined_syms_auto.txt; D_00200001, D_003B3960, D_50AB80 and the byte labels not read yet.
  3. tools8's open 1 (split_rename.py in-place for a middle line) not started.
- Script: `build/relocscan2/labelrefs.py R FILE [START END]` lists a data file's labels and users.
