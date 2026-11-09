# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch230 (from `87c942b`). See matching-log "## alch230".
## Done this lane
- igEventTracker 0x84, 0x88, 0xA4 exact and unguarded. Lever: `int type = record.getType();` (new inline
  accessor `igEventRecord::getType() const`, ruling wanted) before the tests, then
  `record._type != 3 && type != 8 && type != 2 && type != 7`. The accessor load is not CSE'd with the field read.
## Open targets (in order)
- igEventTracker 0x8C (0x142C70): not 0x88's sibling. It takes a string parameter (a1 kept in s3, passed to
  `strstr`), calls `_field58->vfunc5C()` (this+0x58) and bails out when it returns 0, then walks `_hashIndex`
  like 0x84; for records not of type 3 it walks a null-ended pointer list at record +0x48, calls slot 0x98 with
  many arguments (a 0xFF-byte buffer at sp+0x70), skips names equal to `D_00429D10` (`strcmp`), and when
  `strstr(buffer, name)` hits it sets `_type = 3`, clears record +0x40/+0x44 and calls slot 0x60(record, -1).
  Header slots 0x5C/0x60/0x8C/0x98 are placeholders: retype them first.
- igEventTracker 0x78, 0x7C (both build a record).
- Record constructors 0x144FC0 / 0x145070 (see alch228 notes in matching-log), then rename `__ct__13igEventRecordF...`.
- igArenaMemoryPool / igStackMemoryPool 0xEC; then register work: igEventTracker 0x74, igLocationTable 0x64,
  igMemoryDictionary 0x70/0x78.
## Avoid
- Two reads of one field that MWCC should keep apart: a pointer local `igEventRecord* r = &record` stays in a
  register (worse); an accessor works, a field read twice does not.
- `continue` ifs with `t == 8 || t == 2 || t == 7` turn into a 7..8 range test.
- `char saved = *end;` in one line swaps registers in 0x9C-like loops: declare `char saved;` first.
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE` restores the source on exit; up to one variant per
  function per build (score several functions in one run). Put bodies for real with
  `python tools/lane/try.py put --guard UNIT FILE`. Dumps: `python tools/mwdump.py SRC FUNC`, then
  `tools/mwdump_read.py DIR --function N`.
- CPU: owner asked for `ninja -j1`, one build at a time, gates once at the end.
## Rows to read
- `docs/hard-functions.md` igEventTracker 0x74 row; matching-log "## alch228" for the record constructors.
