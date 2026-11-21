# tools8: rename.py's unqualified-call check, removed data lines, typedef and template overloads

- `--check` lists an unqualified `obj->old(` / `obj.old(` / bare `old(` left with an applied member
  row's old member when the object's class resolves into the row's family and no class of its
  chain declares the old name (`unqualified_left()`). Fields typed `igTDataList<...>*` now resolve
  to the template. On main's tree (768bba14): 0 found; all 1425 typed calls of applied old
  members are on classes that still declare that `vfuncXX` (`build/tools8/left_calls.py` lists them).
- split_rename.py: a removed `NAME = 0xA;` or `// size:N` data line goes back to D_A in place when
  the asm has a code `%hi`/`%lo`/`%gp_rel` reference to NAME, none with an addend, no jump table,
  and (sized) a label at A+N that stays. Typed lines still split. Tested: `g_bit_masks` removed,
  in place (10 asm files), then `configure.py --split`: 0 files changed, `diff -r -q` of asm/,
  linker/, build/split/ and both undefined files empty; restored.
- Overloads: a parameter with the new name (and its uses in that inline body) is no member
  (avname5's igVertexArray 0x64 `lock`, igSemaphore 0x7C `wait`, main's igLongTimer 0x6C `reset`:
  dry-run applies all three); a call in an inline body is no declaration.
- `param_sig` spells typedefs from the class header and its includes, and template parameters
  from the row's instance name. Template types (`igRef<T>`) and `const` on a typedef'd pointer
  still refuse.
- docs/toolchain.md: CodeWarrior mangling section; splat's labels for removed data lines.
- Tests: `python tools/rename_test.py` (18 cases). Open: an added symbol line in the middle of
  symbol_addrs.txt (not at its end) still splits in full (restoring `g_bit_masks` did).
