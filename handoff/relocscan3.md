# relocscan3: data_43DB24's invented labels, SDK entry points, D_00200001, g_bit_masks

- data_43DB24: script blobs D_00441AA0 (`size:0xB5D0`, battle_pick_side_script's records) and
  D_0044D070 (`size:0xC070`, s32 offset table) and __clz_tab D_00440720 (`size:0x100`); 30
  invented labels are `invented_` bans (SDK strings, jtbl_004401E0, the blobs). The word
  `D_0044494C` in "INVALID" (data_43AF20) is a number. Unused labels left: 7, all structural.
- D_0028B740/880/97C (and new D_0028B780, the syscall 0x54 handler in D_003FE928) are
  `type:alabel`: hand-written functions in sdk.s, out of undefined_syms_auto.txt.
- D_00200001: a lui/addiu pair on two registers; MIPS_NONE lines plus a ban. D_0044197A: folded
  into `g_bit_masks + 0x2` by `size:0x8`. D_003B3960 is gone (cdraft19's fold).
- reloc_scan: default 1 maybe -> 0; --reverse 1 (D_00416E50, unchanged); --outside 64 -> 59.
- Open, in order:
  1. --outside's byte and halfword labels (D_003F8C4A ... D_00424BB2, D_0043F979): many are named
     in C (alchemy_23DC20.c, game_2AFC10.c, game_38C400.c, game_3A63C0.c), so a fold needs C
     edits; the rest need their table's `size:` from the code users.
  2. D_50AB80 is crt0's `_end` (main_BSS_END; _start clears .bss to it, InitHeap starts there):
     a rename row `_end` and the link script defining it, not an absolute.
  3. func_002791DC/208/228 (alabels in _start, loop targets) sit in undefined_funcs_auto.txt the
     same way: `type:label` would define them locally.
  4. tools8's open 1 (split_rename.py in place for a middle line) not started.
- Scripts: `build/relocscan3/labelrefs.py` (relocscan2's), `ctx.py` (label context and the raw
  words that invented it), `peek.py` (words of the original ELF).
