# tools9: LINKED in the gates, crt0's _end, split_rename for middle lines

- Gates: equiv_check, behav_check and defuse_check print a `config/linkcheck.txt` function as
  `LINKED` (summary count, hidden by `--no-detail`, no exit 1); `--object` runs don't read the
  list. linkcheck.sh also flags a LINKED line; `LINKCHECK_TRYCHECK` stands in for trycheck.sh.
  Tests: `python tools/linkcheck_test.py` (11), `equiv_check.py --selftest` (KnownFindings).
- `_end`: `D_50AB80 = 0x0050AB80; // defined:True` keeps it out of undefined_syms_auto.txt;
  tools/split.py assigns it after `main_BSS_END = .;`. Row `D_50AB80 -> _end` is pending: the
  merge's rename.py edits src/alchemy/alchemy_1169E0.c (tested here and reverted: in place, OK).
  func_002791DC/208/228 are `type:label` (local labels in sdk.s).
- split_rename.py: added lines anywhere (kept lines must keep their order); a rename also
  rewrites linker/main.ld's `NAME = .;` lines.
- Open: `D_0046E800` (the .bss start `_start` clears from) has no name yet; LINKED lines are
  not in tools/README-gates.md (not in this lane's files).
