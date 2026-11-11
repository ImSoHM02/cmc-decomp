# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 200 > cands.txt`, then `rowcheck.py cands.txt 0 200` (decimal size
bounds) drops rows and other units. Copy the .py tools from build/alch295 (set R in apply.py,
dumpasm.py, guard.py, rowcheck.py, docs295.py). PS2 layer 23DC20..261EF0 is out.

alch295 (log "## alch295") made exact: func_001C2CC0, func_001C3C50, igPrimLengthArray1_1::
arkRegisterFields (1911B0), func_001CC450 (1C9820). Gates: build OK, 4/4, 8532 -> 8536.

Open targets, in order
1. Ruling pending: func_001C3C50's `void*` parameters cast to typed locals (register order).
   If refused, its next try is typed parameters plus some other ordering lever (29 diffs).
2. The 1C9820 morph loops (func_001C9A30, C9C90, C9FA0, CA240, CA510, CB1E0 ... CC100):
   func_001CC450 is now the template (unsigned count/first, `char* base + i * stride` cast to
   UnkMorphVertex*, helper getters, func_001CC640/C9F40-style weighted add, then a vertex array
   slot). Prototypes of helpers defined later in the file go with the block.
3. Rows: igVertexArray2Helper::vfuncB0 (alch295 row note: per-field byte copies through one
   `dst` pointer next), igPsx2VisualContext::vfunc15C (light70.py retype; untried this lane).
4. igVisualContext::vfunc41C (398 lines): `_customStates->setObject(i, obj)` after `find(NULL)`.
5. Next cands under 200 words: igPsx2VisualContext createRenderDestination, vfunc2F8, vfunc354,
   vfunc2A0 (112-120 bytes), igVisualContext::vfunc68, igTextureAttr::vfunc58.

What worked
- Twins: func_001B9200 -> func_001C2CC0, igPsx2LongList::arkRegisterFields -> igPrimLength
  ArrayList1_1 (string as `extern char D_...[]`, bss storage symbol defined like the twin's).
- Register order of parameters: typed locals made from untyped parameters, declared after the
  first local, moved them to the low s-registers (for a ruling).
- A `bool` call argument loaded with `lbu` sits in the delay slot only when the callee's
  parameter is `int`.

Avoid
- try.sh's restore can fail with "Device or resource busy"; check `git diff --stat` after each
  try and delete build/try/UNIT.c.orig once it equals the source.
- Shell heredocs or several steps in one command (refused): write scripts with Write.

Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies
incl. func_00116670/166F0/16770/16960; func_00103A30; igVec*MetaField vfuncDC; vtable
ctors/dtors, instantiateVtable; func_001B0420; igVec `__as__`; func_001DB710/7E0;
func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68; igPsx2VisualContext vfunc100;
func_001D8250, func_001DC0A0; igVertexArray2Helper::vfuncAC; func_001C7DE0).
