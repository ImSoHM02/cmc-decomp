# softtriage hand-off (written by softtriage2)

Verdicts are in `docs/soft-triage.md`: skip what it lists while the finding and the code stay.
Every name in the current `SOFT` list (150 lines) now appears there.

## Done
- softtriage1: stack counts, loads and stores across a call, indirect reads, narrow-parameter
  compares, today's units.
- softtriage2: every group the first hand-off left:
  1. `v0 at return` and stores on one side (9 functions).
  2. Compares on one side (13).
  3. Number formatters (5): the digit loop is rotated; both inlines read in full.
  4. `?alt` arguments (16).
  5. Argument order at an indirect call (5): all leftover registers.
  6. Others (22), plus 7 more names no list had.
  Also read against the whole assembly: `func_002FA000`, `func_002DD1C0`, `func_003C1CE0`,
  `func_0036F750`; second readings of `func_003C3730`, `func_003C2790` agreed with their rows.
- Sweeps: struct copies through a `padNN` type (only `UnkBattleSide`, already fixed); `u8`
  counters in inclusive loops (only `func_002F8E10`, fixed).

## What found bugs
softtriage1: `v0 at return`, `store ... only in the original`.
softtriage2: one, a `compare ... lt` against `lt and(0xff, ...)` only in one side:
a `u8` counter where the game counts in `s32` and masks only at the index.
Leftover registers at an indirect call, `f0 at return` on integer handlers, `ltu` against `lt`
on zero-extended values and masks' places were never a bug.

## Left, in order
1. Nothing is left from the lists. A new `SOFT` line after a merge: read it as above.
2. By the finding and a twin only, if a second reading is wanted: `func_003168A0`,
   `func_00364ED0`. `func_003701D0`: only `case 15` was read by hand.

## Real differences not fixed
None known.

## Gates
`handoff/softtriage2-gate-proposals.txt` has one `## REPLACE`: `func_002F8E10`'s new fingerprint.
Until it is applied the gate shows one `WARN`.

## Tools
`build/softtriage2/`: `view.py UNIT FUNC [c|a]`, `raw.py FUNC`, `ours.py UNIT FUNC`,
`items.py FILE REGEX`, `chk.sh UNIT FUNC`, `left.py` (SOFT names not in the doc), `padcopy.py`,
`incl.py`. They are gitignored. Run them with the venv's `python.exe`.
