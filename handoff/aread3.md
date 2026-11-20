# aread3 hand-off (alchemy_1C9820 readability)

- Done: a file comment, a shared comment above the morph and blend loops, and a comment above
  every function of `src/alchemy/alchemy_1C9820.c` (meta boilerplate through aread2's
  `addcomments.py`, the rest through `build/aread3/comments3.py`, a key-to-comment table that
  only matches lines ending in `{` or `INCLUDE_ASM`; an earlier version matched prototypes).
  `build/aread3/listbare.py FILE` lists functions with no comment above them (guarded
  `INCLUDE_ASM` lines after `#else` show up and are fine). Handbook 2.6 has an aread3 bullet.
- No renames. Candidates for a later lane, proven by body and the handbook but with no
  original name known: the igMetaField family slots 0x54 (the type's instance), 0x5C (value
  size), 0x64 (alignment), 0xD8 (parse from a string), 0xDC (print to a pooled string).
- Checked against the jump table: `func_001D4290`'s blocks are laid out in reverse case order
  (case 0 last), so a set octant bit takes `_min`. Read a switch's table before describing cases.
- Open: `func_001DC0A0` is an approximate slerp (polynomial weights); the tables' values were
  not read.
- Next Alchemy unit for this treatment: the orchestrator picks it.
