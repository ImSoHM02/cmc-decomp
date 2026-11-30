# debt2: lane IDs and tool names in source comments (S14)

S14 lines in src/ and include/: 411 at 9c88e186 (385 lane IDs, 26 decompiler-draft citations), 3 at
the end; whole-tree S14 1,388 to 980 (the rest are docs). Every commit changes comment text only.
Left: the three draft citations in game_312140 (another lane had the unit open).

Shapes and what replaced them: a trailing `(laneid)` or `(laneid ruling)` tag dropped; `laneid:`
prefixes dropped; a comment holding only lane IDs deleted; `laneid row: name` (a rename lane's
row) written as `name: name`; `docs/matching-log.md "## laneid"` kept as the path alone; a reading
taken from a decompiler draft marked unverified (no matching body yet), since nobody has checked it
against the asm; attempt counts on unmatched bodies ("8 diffs") replaced by what differs.

Not done: the "unverified" readings are claims to check against the asm when each function is
matched. The lint's lane list misses some IDs (alch281, alch325, rename16, rename28 were fixed by
hand); it also flags `ps2layer` in a header's file name, which was reworded.
