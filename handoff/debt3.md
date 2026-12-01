# debt3: lane IDs in docs (S14) and the lint's lane list

The lint now finds lane IDs that appear only inline: `lane_ids()` also reads the ruling log's
openings, and the lane regex adds the families (alch, rename, sig, avname, bigname, cdraft,
typename, read, aread, game, igref, debt, lint, standards). A lane ID followed by a file extension
(`ps2layer.h`) is a file name. Whole-tree S14: 980 under the old list, 1,658 under the new one,
661 at the end (181 of them source comments in src/alchemy and include/alchemy that debt2's list
could not see; none in the files this lane could touch).

Docs: a script moved lane prefixes, lanes in parentheses beside other text, "the LANE merge" and
scratch paths under build/LANE/ into one `log:` anchor per table row or line, and `(lane X)` into
`(log: X)`. A cell or line it would break (a wrapped line ending mid-sentence, an open code span,
six hard-functions rows whose kind hardkind.py reads from a scratch file name such as `t4.txt`) was
left as it was. hardkind kinds and fnindex states and levels are unchanged.

Left (S14 lines): hard-functions 212, compiler-id 59, game-engine 55, proposed-names 40, building
30, toolchain 24, game-structs 22, recut-study 12. They are lanes inside sentences ("game4's
voices", "alch372 2 builds, alch376 3 builds"), which need a hand rewrite each. The three
game_312140 comments now say what the asm shows; the rest of each reading is marked unverified.
