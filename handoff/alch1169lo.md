# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch451)
Scripts: `build/alch451/` (alch449's set plus `apall.py BLOCKFILE NAME...`, which applies the
named `//==` blocks of a multi-block try file, each block running to the next marker).
try.sh takes several `//==` blocks in one file: batch two or three functions per try (2-3
minutes under `nice -n 19`; add `-v`, then grep `EXACT\|diff (\|!!`).
The lower half (below 0x150000) is the alch1169lower chain's.

Done in alch451 (matching-log "## alch451"), all exact and bare, full build OK
- igMallocMemoryPool `vfunc15C` (284 bytes) / `vfunc160` (108) with `UnkMallocCanShare` (twin
  of `UnkArenaCanShare`; same pending ruling alch449: if refused, both pairs go back together).
- `func_00180CF0` (ELF section-header dump, 372), `func_00185FE0` (page-map set range, 376),
  `func_00186280` (page-map free-run search, 384).

Open targets, in order
1. alch449's queued ruling test: igArenaMemoryPool `vfunc160` defined inline in its class and
   called from `vfunc15C` in place of `UnkArenaCanShare` (needs a header edit and a full build to
   see where the inline copy is emitted). Not tried yet. Same for the malloc pair.
2. `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 40 80`, largest first. Close
   neighbours worth a look: `func_00186160` (igOsServices slot between the two page functions),
   `func_00185ED0`, `func_00185920`/`func_00185940`.
3. `func_00158190` (row, 3 lines) and igMediaFile `vfunc54`'s row; igPsx2Thread vfuncA8/AC (row).
Skip: `__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130,
igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810, func_00156F10, func_00170FC0; every
function with a hard-functions row unless named above.
What works: a matched twin's shape; C89 declarations; register colouring follows declaration
order but not positionally: when only s-registers are permuted, reorder the declarations one
step at a time (func_00186280 took two reorders). A `||`/`&&` test turned into a 0/1 word
before the branch came from an inline helper `if (...) return 0; return 1;` returning int.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files. Long tries and
builds get moved to the background by the harness: wait for the notification.
