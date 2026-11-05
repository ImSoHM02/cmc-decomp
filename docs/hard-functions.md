# Hard functions

Open functions that a lane couldn't match within the attempt cap, the fakematch list, and the original-code stand-ins. The next lane on a function starts from its row.

**Row rules.** These are what kept the last project's file usable; it reached 837 KB because solved rows stayed and rows grew into lane diaries.
- One row per function, or per family of identical twins.
- About 600 characters at most. The full lane history goes in `docs/matching-log.md`, and the row points to it (`log: SL123`).
- Every row has three parts: **tried** (the levers and the forms), **the diff showed** (words left, their kind, what the dump says), **next** (one concrete step).
- When a function becomes exact, move its row to `docs/hard-functions-done.md` in the same commit, with the lever in one line.
- Status words: `open`, `parked` (waiting on a new tool or idea), `retired` (an orchestrator ruling with its reason; it reopens only with new evidence), `stand-in` (linked from the original's code).

## Open

| Unit | Function | Left (words, kind) | Tried | The diff showed | Next | Status |
|---|---|---|---|---|---|---|

## Fakematches (accepted with evidence)

| Unit | Function | Construct | Evidence | Ruling (date) |
|---|---|---|---|---|

## Original-code stand-ins

| Unit | Function | Budget (words) | Why the C can't match | Ruling (date) |
|---|---|---|---|---|
