# alch11v meta-field hand-off (after sig20, alchemy_1169E0)

Read `docs/matching-log.md` "## sig20" (and "## alch194", "## alch195"). Scripts: `build/sig20/rn.py PAIRS`
(sig17's, pairs file `build/sig20/p1.txt` as the example), `build/sig20/vtfix.py diag` (output path set to
`build/sig20/`); blocks `build/sig20/b1`-`b3.txt` with `tools/lane/try.sh UNIT BLOCKS --keep`.

Done by sig20: igMetaField slots typed and renamed with every override (19 symbols): 0x74/0x7C/0x80
`void (igObject* object)`, 0xD4 `igStringRef (igObject*, int)`; 0xE0 and 0xE4 provisional (header comments
say so). Bodies exact: igCompoundMetaField 0x74/0x7C/0x80, igMetaField 0xD4, igRefMetaField 0x7C/0x80
(`void* field = (char*)object + _offset;` before the `memset`), igObjectRefMetaField 0x80.

Open, in order:
1. The rest of the slots just typed: igObjectRefMetaField 0x74 and igObjectRefArrayMetaField 0x74/0x80
   (release/rebuild loops, `func_00159640`/`func_00160E30`), igMemoryRefMetaField 0x74
   (`func_0015B640`), igMetaField 0xE0/0xE4 and igRefMetaField 0xE0/0xE4 (big; check the 0xD8 arity
   first: the base 0xE4 passes a fourth argument in a3 to 0xD8).
2. `vfunc54__12igMemoryPoolFv`: body is `if (D_00470A90) return D_00470A90(this, a1, a2); return a2 == 4;`
   (D_00470A90 a hook in this unit's .bss, no setter found). Find a caller of pool slot 0x54 for a1's
   type, then rename (`bool vfunc54(X, int)`).
3. `vfunc190__17igArenaMemoryPoolFv`: forwards a1 to `D_00470B60`'s slot 0x30 (class at 0x470CC8,
   vtable 0x45E430); not started.
4. Rows: igStringMetaField 0xA8, igRawRefMetaField 0x9C (unchanged, see hard-functions.md).
5. The vfuncDC sprintf family (hard row alch57).

Avoid: heredocs and `cmd > log; echo` compound commands are refused by the harness; write files with
the Write tool and run each command plainly. No half-done work in the tree.
