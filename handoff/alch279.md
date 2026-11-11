# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 200 > cands.txt`, then `rowcheck.py cands.txt 0 200` (decimal size
bounds) drops rows and other units. Copy the .py tools from build/alch297 (set R in apply.py,
dumpasm.py, guard.py, rowcheck.py, scan.py, gen*.py). PS2 layer 23DC20..261EF0 is out.

alch297 (log "## alch297") made 27 morph loops exact in alchemy_1C9820 (0x1C9C90 .. 0x1CED40,
all but 0x1C9820/0x1C9A30). Gates: build OK, 4/4, 8540 -> 8567.
Open targets, in order
1. Ruling pending: the pair-size loops copy the pair into a local before `func_001A6FA0` and
   slot 0xD4 (`igVec2f size = pair;`), which stands for a by-value `igVec2f` argument.
2. func_001C9820, func_001C9A30 (row): rotated loop and inlined helpers. The helpers' out-of-line
   copies sit after their first caller in reverse call order, so they look like inline functions.
   Next: make the getters/weighted adds inline above 0x1C9820 in one block, then gates.
3. igVertexArray2Helper::vfuncB0 (row, alch297 note): byte order right now; only the hoisted
   `addiu a3,sp,109` addresses of the address-taken local are left (80).
4. Cands under 200 words, untried: igPsx2VisualContext createRenderDestination (render
   destination pool at 0x364: count/free stack/0x30-byte records, like the CLUT list),
   vfunc354, vfunc2F8, vfunc2A0, igVisualContext::vfunc68, igTextureAttr::vfunc58.
5. igPsx2VisualContext::vfunc15C, igVisualContext::vfunc41C (later).

What worked
- One loop by hand, then a generator (`build/alch297/gen8.py`) for the family: 14 of 14 exact
  first try. `scan.py UNIT NAMES` prints each loop's call/slot/stack sequence to pick the variant.
- Locals declared in stack order (highest first): position, then size/pair, then colour.
- Helpers defined later in the file (or only under NON_MATCHING) need a prototype in the block.

Avoid
- Shell heredocs or several steps in one command (refused): write scripts with Write.
- try.sh's restore can fail ("Device or resource busy"); check `git diff --stat` after each try.

Renames for a later batch: igPsx2VisualContext::vfunc2A0 is `Fv` but takes a1..t3 and a stack
argument (eight parameters).

Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies
incl. func_00116670/166F0/16770/16960; func_00103A30; igVec*MetaField vfuncDC; vtable
ctors/dtors, instantiateVtable; func_001B0420; igVec `__as__`; func_001DB710/7E0;
func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68; igPsx2VisualContext vfunc100;
func_001D8250, func_001DC0A0; igVertexArray2Helper::vfuncAC; func_001C7DE0).
