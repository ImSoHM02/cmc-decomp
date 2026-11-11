# alch1169lo chain hand-off (alchemy_1169E0 below 0x160000; after alch331)
Scripts: `build/alch331/` (apply.py, guard.py with R set; rename331.py the batch; docs331.py;
block files p5c.txt, c5c.txt, p60.txt, n5c.txt). One try of the unit takes about 60 to 90 s.
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 160000` (smallest first).

Done in alch331: rename batch (igMemoryPoolInfo/igMemoryPoolContextInfo 0x5C
`igResult (igRegistry*, const char* section)`, 0x60 `igResult (igRegistry*, int section)`,
igNamedPoolTable 0x5C `void (int, igMemoryPool*)`); exact bare: igMemoryPoolInfo::vfunc60,
func_00155C00. Guarded: igMemoryPoolInfo::vfunc5C (null-default `b join` puzzle),
igMemoryPoolContextInfo::vfunc5C (EXACT, waits on a ruling about its unused igRef local).
Not done: func_0015FBB0/FD50 retype (needs casts at alch330's two callers; see proposed-names
alch331); igMemoryPoolInfo 0x64 stays `()` (its body uses only this).

Open targets, in order
1. igMemoryPoolContextInfo::vfunc60 (0x159C60, 274 lines). Shape read from the asm: registry
   default and fail; `if (section == -1)` look up D_003F0360; `count = func_00165FC0(registry,
   section)` (unsigned, `sltu`); igRef locals key 0x8C, value 0x88, info 0x84 (declared in that
   frame order); loop i: `if (!func_00166020(registry, section, i, &key)) break;`
   func_001661C0(registry, section, key name, &value, D_00427ED0, 0) else continue; skip unless
   value && value->_length; `info = func_00159850(this, keyname)` (igRef assign, addref);
   if NULL `info = igRef(igMemoryPoolInfo::instantiateFromPool(func_00160E30(this)), take-over)`,
   created = 1; `if (info->vfunc5C(registry, value name) == D_0042B270)`: name empty (an inline
   `_name` getter with D_0042F108 default, read twice) -> func_0015EC00(info, keyname); handle name
   non-empty and `func_00159910(this, handle) != info` -> func_00159760(this, found);
   then `if (created) func_00159750(this, info)`. Return D_0042B270. Prototypes all missing.
2. func_0015DCC0: one more idea in its row, then leave it.
3. igIGBFile readers func_00149F10 / func_00149C60 / func_0014A140; func_0013BD80.
4. igCallStackTable vfunc74/vfunc68; then Target 3 candidates (100-256 instructions).
Skip: func_0013D250, func_00135590, func_00147B10, the brief's Skip list, every hard-functions
row (new: the two vfunc5C rows above).
Read: matching-log "## alch331"; hard-functions rows vfunc5C__16igMemoryPoolInfo...,
vfunc5C__23igMemoryPoolContextInfo..., func_0015DCC0.
