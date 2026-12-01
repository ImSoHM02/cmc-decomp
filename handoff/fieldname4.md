# fieldname4 hand-off (placeholder fields: actor and card info)
Rows: `config/renames.tsv` block `# fieldname4, 2026-12-02` (6 field rows), test-applied, OK build,
`--check` clean, scores unchanged. Named: ActorBase 0x15A `gain`, 0x15C `expGain`; CardData 0x0C `value` ->
`gain` (it feeds the actor's 0x15A, not 0x158); ActorInfo 0x12 `scale`, 0x15 `evolvesLeft`, 0x16 `effectCard`.
CardForm pad 0x04 became `power` (the source of ActorBase 0x168) in card.h.
Commented, no role settled: ActorSelection 0x08/0x09 (read for actor codes 0xF9/0xFA, no store found but the
actors_init clear), ActorBase 0x13A/ActorInfo 0x0A (write-only copy pair), 0x135 (card byte 0x00, status
glyph index), 0x137 (3 or 10, no reader), 0x15D-0x15F (card bytes 0x12-0x14 scaled by level, multipliers in the
tile/cell bonus code).
Next, in order: CardData 0x0E (pad0E; the source of the actor's `value`) as a field once the `gain` row has
applied (doing it before the merge would clash with the old `value` name); CardForm 0x0A (start of
evolvesLeft); ActorInfo 0x00, 0x14, 0x1D, 0x20/0x22 (intlist values game_385700); then board.h, placement.h.
Method that worked: `build/fieldname4/infofind.py BASEOFF OFF` lists asm loads/stores at OFF from a register
loaded by `lw BASEOFF(...)` (e.g. `0x130 0xA` for info fields reached through the actor).
Handbook 7.1 has the card-derived field list; Corrections has the CardData 0x0C row.
