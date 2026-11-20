# gatefp1: known-finding fingerprints that survive renames and folds

Fingerprint scheme 2 in `tools/mipsfn.py` (`canon_text()`, `code_key()`, `KnownFindings.fingerprint()`):
names the linked build places are written as addresses in the finding's text and in our code's
relocations, `%hi`/`%lo` addends are read as one full addend, relocated fields are cleared, and the
instructions count as a sorted list (fold15 reordered two loads). Scheme 1 (`fingerprint_v1()`,
`code_of()`) is still accepted; all 134 function entries of `config/gate_known.txt` moved to scheme 2
(data_check's one entry has the same fingerprint in both). `tools/README-gates.md` "Known findings"
and `docs/building.md` describe it; `equiv_check --selftest` has a case for a folded and a renamed label.

Replay (`build/gatefp1/replay.py UNIT FUNCTION [OLD_OBJECT] [--rename NAME]`): the pre-fold15 sources
of `script_op_set_attacker_card` and `script_op_415750_15`, and renames of `actor_set_card` and
`g_board_actors`, all stay KNOWN on scheme 2 (scheme 1 WARNs on each).

Open: a rename of a local static without a `renames.tsv` row, or a C change that moves the code,
still moves the fingerprint (by design). `cvt`, `free`, `index` and other short SDK names in a text
are written as addresses too; harmless while those names stay.
