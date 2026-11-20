# harvest1 hand-off (open work from the hand-offs)

Done: `tools/openwork.py` reads `handoff/*.md` and the "waits for"/"a later lane" rulings, extracts symbol
proposals (`OLD -> NEW`, `could be`), field proposals (`Type.field -> name`, `0xNN ... \`name\``,
`field name \`x\``) and the placeholders and named functions on open-target lines, checks each against
`symbol_addrs.txt`, `renames.tsv`, the sources and the objdiff report, and writes `docs/open-work.md`
(about 2 s). `docs/building.md` "Open work from the hand-offs" says when to regenerate it.
State at 4c7b80be: 13 symbol and 15 field proposals open, 542 target functions open, 122 proposal lines quoted.
Hand check of 24 entries: 21 right. Known misses: a prose `X -> Y` that is not a proposal
(fieldren1 `texts -> layouts`), a ruling that names a function only as an example
(`ai_add_effect_moves`), proposals written without an arrow or backticks (left in the quoted list).
Open, in order:
1. The merge decides whether `merge.sh` runs openwork.py after unitdoc.py.
2. Targets from read/bigname lanes that are matched but unnamed count as closed (per brief);
   a `--naming` switch could keep them open for naming lanes.
3. Mode detection is by lead words; a hand-off shape it misses shows up as a missing proposal,
   so check `--tsv` output when a new kind of lane starts writing hand-offs.
