# alch11v meta-field hand-off (after alch200, alchemy_1169E0)

Read `docs/matching-log.md` "## alch200" and "## sig20". Blocks `build/alch200/b1.txt`, `b2.txt` with
`tools/lane/try.sh alchemy/alchemy_1169E0 BLOCKS --keep`, then `bash build/LANE/gates.sh` and
`tools/unguard_loop.sh`.

Done by alch200: igObjectRefMetaField 0x74 and igObjectRefArrayMetaField 0x80 exact; new prototype
`func_00159640(const char* name)` returning `igMemoryPool*` (the pool-name lookup).

Open, in order:
1. igObjectRefArrayMetaField 0x74 (11 diffs, registers only): see its hard-functions row; next try
   `igObject* value; igMemoryPool* pool; int i;` declared at the top in that order.
2. igMemoryRefMetaField 0x74: same pool shape as igObjectRefMetaField 0x74 (`_poolName` at 0x4C),
   `count = (_memSize + size - 1) / size` with `unsigned short size = _memType->vfunc5C()`, then
   `func_0015B640(&result, this, object, count, pool)` with a hidden result at sp+0x4C. Type
   `func_0015B640` first (game_32E630 declares it differently).
3. igMetaField 0xD8 arity (the base 0xE4 passes t0 as a fourth argument), then 0xE0/0xE4 and
   igRefMetaField 0xE0/0xE4.
4. `vfunc54__12igMemoryPoolFv`, `vfunc190__17igArenaMemoryPoolFv`: owned by the signature lane (sig21).
5. Rows: igStringMetaField 0xA8, igRawRefMetaField 0x9C; the vfuncDC sprintf family (row alch57).

What worked: the pool lookup as `if (name && name[0]) { pool = lookup; if (!pool) pool = owner pool; }
else pool = owner pool;` (the target duplicates the `func_00160E30` call, so write both arms).
Avoid: heredocs and compound `cmd > log; echo` commands in the foreground; run the gates in the
background with an EXIT marker. No half-done work in the tree.
