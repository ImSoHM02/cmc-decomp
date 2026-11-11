# alchemy_1DDC30 hand-off (after alch336)
Scripts: `build/alch336/` (apply.py, guard.py with R set; docs1-3.py write rows and log lines;
twinfind.py). Copy them, then set R with the Edit tool.

Done in alch336
- func_002143F0 (408 bytes) exact: igGroup child removal by index returning `igRef<igNode>`,
  with a new inline `int igGroup::getChildCount() const` (const keeps its `_childList` read
  apart from the later direct read). igGroup.h now includes igNodeList.h; all units identical.
- func_00214590 (192 bytes) exact: removal by pointer (found flag + break, then 0x2143F0).
- New inline `igTNonRefCountedObjectStack<T>::push(T* item)` -> `push(T* const*)` (alch324
  find form): the pushed item goes to the frame and is re-read, as the target does.
- Guarded with rows: igCommonTraversal::vfunc54 (18 diff), func_00201A90 (7 diff), both the
  push's count vs index/stack colouring; func_00214650 (null test hoisted out of the loop).

Levers that worked
- A const inline getter where the target re-reads the field after the getter's read.
- Open-coded registerClass checks (`if (!X::_Meta || !X::_Meta->isRegistered())`).
- `long time = vfunc60();` before a store through an igRef field (load after the call).

Open targets, in order
1. func_00201A90 / igCommonTraversal::vfunc54 rows: the inline push's `count` must colour
   before the caller's index and stack locals (target index s0, stack s1, count s2). Declaration
   order and a non-template member did not move it; needs a colouring dump (mwdump).
2. func_00214650 row: keep the null test in the loop condition (while loop, or count re-taken).
3. func_0022AC30 row (s1/s2 swap; brief: one try with an inline `append(T*)` member; the new
   push did not touch it, its package is not spilled).
4. cands_range 100-256: func_002018D0, func_001FDFB0, func_001FECE0, igShaderData::vfunc5C,
   func_002082C0, ...; igEnvironmentMapShader2 vfuncC4/C8/A8/B8.

Skip: as alch332's list (alch252's list, func_00219930, func_0022D670, func_0021E480,
func_00222F90, func_002194F0, igGroup::vfunc40, func_0020B8F0, func_00225B90, func_0021CA90)
and every row.
Constructs for a ruling: the push pair on igTNonRefCountedObjectStack; the const getChildCount
and igGroup.h including igNodeList.h; `(igGroup*)group->vfunc58(j)` in func_00214650.
