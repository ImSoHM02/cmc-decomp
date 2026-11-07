# Hand-off: regs1

Branch tip: the commit "Docs: regs1's rows and levers" on top of `92c2a57`; gates clean (`build OK`, 4/4, 6 better, 0 worse, 4472 -> 4478).

## Open targets, in order
1. `func_0031FF90`, `func_003200A0` (`game_31DE60`): `--sim --k 25` gets the parameters' saved registers right but not `v37`/`v41` (`v37`/`v39`). Next: `--sim --k 25 --target ...`.
2. `func_00321D60`: `mask` must number above `attr` (sim). Next: `mask` in an inner block.
3. `func_00349C20`, `func_00349090`, `func_0035F250`, `func_0031C5A0`, `func_002BB350`: dumped for `--k 25` only. It changes nothing on the last three and doesn't reach the game's registers on the first two. No `--target` search yet.
4. The flag family (`func_002B8B50`, `func_002B9210`, `func_002B9280`, `func_002B9300`, `func_002B9580`, `func_002BB730`, `func_002C2990`): see the row; looks like a compiler difference unless a two-definition local keeps `li 1; movz`.
5. `func_002E09D0`, `func_002FBB50`: `v0` blocked before `li r2, 1` in the game; no source lever found. `func_002D1530`: `v1` blocked with no visible user.

## What worked
- Read `.end r2`: `void` keeps `$v0` live back to the last call. A leaf with `$v0` temporaries returns a value (`func_0032E000`). `voidscan.py` lists candidates. It finds four others: `func_0032C250` (difference 7), `func_00341CB0` (difference 4), `func_003D4AC0` (a gate-known loop), and `func_00341E40`, not looked at. The return type is untested on all four.
- `--sim --target` first: it names which number must move, then the source question is narrow.
- Local reuse changes numbering: `s = a << 8; s = b | s;` (`func_002F7D10`); `bits = field; bits |= x;` coalesces into the argument (`func_002B85F0`).
- Check an exact sibling before guessing, but `func_00321C30`'s `index = table[index]` form was worse on `func_00321D60`.

## Avoid
- Named flags `bool`/`s32 v = c ? 1 : 0`: copy propagation removes them, no change.
- `--what renum` alone for `func_002E09D0`: the difference is in liveness of `r2`, not in numbering.

## Half-done work
None in `src/`.

## Scripts (worktree `build/regs1/`; copied to `build/tools-shared/worker_tools/regs1/`)
- `cf.py UNIT FUNC [--show]`: ninja the objdiff object, compare the function with the expected object. Trailing `game nop` lines are padding.
- `var.py UNIT FUNC FILE [--keep N]`: try bodies split by `===`; restores the source unless `--keep`.
- `dumpv.py UNIT FUNC FILE N [read args]`: dump one variant through `--src-override`.
- `k25.py UNIT:FUNC ...`, `show.py FUNC ...`, `voidscan.py`, `dropna.py FILE FUNC`.

## Rows to read
`docs/hard-functions.md`: `func_002B8B50`, `func_002E09D0`, `func_002FBB50`, `func_002D1530`, `func_0031FF90`. `docs/matching-notes.md` section 4, the regs1 lines.
