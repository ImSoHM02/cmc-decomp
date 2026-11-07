# names2 hand-off

Done: targets 1 and 2, and most of 3. Gate: 68 better, 0 worse, 5273 -> 5341, byte-identical. Read `docs/matching-log.md` "## names2" for the forms. Target 4 not started (15-minute mark).

## Open targets, in order
1. **`tools/cc.py` `dead_strip`, not started.** Goal: name `func_00103040` `__dt__11igStringRefFv` with no second copy at `0x104B10`. Not tried, so this is a reading only: `known()` keeps a weak code symbol when its name is in `unit_funcs`, and naming the `.s` file puts it there. `dup` holds only the names from `asm_stub_aliases` (files that keep a `func_` stem because of `<`). Next: add to `dup` a weak function whose name also has an `INCLUDE_ASM` line in the unit. Check first with `nm` what the object holds, one or two symbols of that name, and whether the undefined-reference branch at the end of `dead_strip` is right for that case. Keep the full build byte-identical.
2. **`igTextureCubeAttr` (`handoff/alch12.md` section 2), not started.** `func_001054E0` and `func_00105460` have `<` in their names (`igRef<igImage>`), which C cannot spell, and `game_317E20` uses them. Needs names1's "ruling or tool" first. `func_00105300` is the base destructor shape: it stores `__vt__13igTextureAttr`.
3. **Field setups, about 35 left.** `build/names2/gf.log` lists each with its reason (rerun `gen_f.py` after `t/targets.py 3000 > build/names2/targets.txt`).
   - igNode, igAnimationCombinerBoneInfo: a setter call plus a byte store on the same field.
   - igGeometry: 48 lines against 84, not read.
   - Setters still refused: `func_0013F9F0` (address of a local default), `func_001465F0`, `func_0014DDE0`, `func_0013C700`, `func_001D7C70`, `func_001D7E90`, `func_001254C0`.
4. **`instantiateVtable` of the seven classes:** still assembly. They want out-of-line destructors, as alch14 read. Not a name problem.
5. M0335/M0337/M0339/M0342 and the ungrouped functions, as `handoff/alch14.md` says.

## What worked
- `gen7.py UNIT THUNK CLASS...` for a class's family. `func_001DDC30` and `func_001027D0` are the two thunks. Put, `ninja build/objdiff/src/alchemy/UNIT.c.o`, `chk.py BLOCKS UNIT`, `dropnm.py UNIT CHK_OUTPUT`, then one gate. No block needed a second try except the three field misses.
- A symbol file change costs one full rebuild, about 2 minutes. Batch renames and generate from the regenerated `asm/`.
- Two object references only: `fieldk.py CLASS` gives one local per field, which fixes alch14's `meta`/`first` swap.
- Metas still unnamed: `ren.py` prints them (igFile, igImage, igMemoryFile; the `ss*` classes are the game's).

## Avoid
- The harness refuses compound commands that use a shell variable for a tool path, or `for` loops or `-C` around git. Spell paths out and run git on its own.
- `gen_f.py` assumes the tail store is `_abstractProxy`; igPsx2EnvironmentMapShader's is `_writeProxy` (0x40). Read the offset before trusting a new tail.
- One gate-run dip on an untouched file can be the compiler: `func_002D4DB0` gave two outputs from one source. Rebuild once before reading it.

## Half-done
Nothing uncommitted. `handoff/names2-gate-proposals.txt` holds three lines the orchestrator must apply, or the gates stay red: the `_Meta__8igCamera` rename moved them. `func_0036E510` (equiv and behav) and `func_0036EA00` reference the symbol, and the fingerprint includes it.
