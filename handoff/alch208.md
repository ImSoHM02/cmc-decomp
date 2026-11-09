# alch208 hand-off

Units `alchemy_1DDC30` and `alchemy_1911B0`. Read `docs/matching-log.md` "## alch208" and the hard-functions rows of
`func_00200C80`, `func_001FC970` and `func_0021D1D0`. Scripts in `build/alch208/` of the alch208 worktree (gitignored):
`b1.txt`..`b3.txt` (blocks for `tools/lane/try.sh alchemy/alchemy_1DDC30 BLOCKS`), `guard.py UNIT BLOCKFILE` (puts a
one-function block in as a guarded NON_MATCHING body), `row.py`, `hb.py` (one-off doc edits). Triage: alch206's `tri.sh`
and `small.py` in `build/tools-shared/worker_tools/alch206/`.

Done:
- `func_001FE350` guarded (exact only with a by-value `igTDataList::set`, which broke the linked
  `igCallStackTracer::vfunc58`; see its row, a ruling is wanted). Levers: `do { } while (i != count);` search,
  `int priority` read before it, `if (i <= base[bone])`. `set` keeps `const T&` and now tests `index >= 0`.
- `func_002317C0` exact: vertex position hash. Levers: three int locals read from the igVec3f's floats, the hash and
  `% 9991` in one expression, then `hash = hash < 0 ? -hash : hash;` (an `if` puts the `sll` in the delay slot).
  Prototype now takes `igVertexArray*` (and `func_00231A20`'s third parameter too).
- `func_00200C80` guarded, 69 diffs at 120/121: saved-register colouring only (row written).

Open, in order:
1. In 1911B0 `func_001B8BD0` (572), `func_001BEC20` (580), `func_001B34C0` (596).
2. `small.py` bare functions under 400 bytes, skipping the 8-12-byte vtable stubs.
3. `func_001FC970` (guarded body + proposed `gate_known` entry), then `func_0021D1D0`, `func_00200C80` (its row).
4. `func_001B40C0` (its row). Skip `func_00167BD0` callers, `vfunc80__6igNodeFP6igNode`, `findBinding`.

Avoid: editing the source while the gates run (try.sh copies and restores the unit). Heredocs, compound shell lines
and `for` loops are refused by the worktree guard; write scripts with the Write tool.
