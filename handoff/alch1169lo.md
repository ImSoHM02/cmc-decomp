# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch392)
Scripts: `build/alch392/` (apply.py, guard.py, addrow.py with R set; mvrow.py moved a row and
wrote log lines). One try of the unit takes about 50 s.

Done in alch392 (matching-log "## alch392")
- func_0013CEF0 (800 bytes): exact first try. Asks a ruling: `igStringRef key(name);` in a
  bare `{ }` block so it is released right after the `func_0013AE30` call, plus the casts to
  the unit's int-list find (`(igIntList*)(igStringRefList*)names`, `(const int*)&key`).
- igObjectDirEntry vfunc60 (984 bytes): exact. The return re-reads the element through the
  `list` igRef while the loop reads through the raw `entries` pointer (two bases, no CSE
  merge); `igObjectDirEntry* entry;` declared C89-style after `int i;`.

What worked
- When the target re-reads an element the C reads twice, look for two different base
  variables (an igRef and its raw copy) before trying accessor or local tricks.

Open targets, in order
1. func_00173680 (284 instr): smallest igMallocBlockHeader writer. It writes the third header
   word's top byte as four fields (bit 24, bit 25, bits 26-30, bit 31): add them to
   `igMallocBlockHeader` (additive) first; needs igArenaMemoryPool's fields at 0x30/0x50 (ld),
   0x58, 0x64, 0x68, 0x8C and slots 0x18C (hidden result at sp+0x6C) and 0x1A0.
   Then igArenaMemoryPool vfuncF0, igMallocMemoryPool vfuncD4/vfuncE4.
2. func_00136910 (408), func_00135FF0 (460): not started.
3. func_0015E830: row (3 tries used). Next per row: `func_0015E660` with a struct return
   (hidden slot at 0x1A4) and the refill as a take-over assignment.
4. func_00160060: row; `int` helper return was worse (106). Next: a `short& limit` out-param.
5. func_0016F880 (187) row; func_00170FC0/func_00173C80 (left).
Skip: igMediaFile vfunc54 (null-tested byte-clear loop: ruling clear1, clear lane's domain).
Avoid: `_isLarge == 1 && _isFree` in func_0016F880; an `isRegistering()` getter in E830 (no change).
