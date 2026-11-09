# setupfast hand-off (lane setup reuses the main checkout's build)

Done: `tools/lane/reuse_build.py` (new) and two calls to it in `tools/lane/setup.sh`; notes in
`docs/building.md` "## Lanes" and `docs/matching-log.md` "## setupfast".

## How it works
- `pre` (before `configure.py`, first run only: skipped when the worktree has `asm/` or
  `.ninja_log`): every tracked or untracked-unignored file with the same bytes as the main
  checkout's copy gets that copy's mtime; every other file gets the current time. Then the
  split's outputs (`asm/`, `assets/`, `linker/`, `build/split.stamp`, `build/split.log`,
  `config/undefined_*_auto.txt`), the objects under `build/{asm,src,objdiff,expected}/` and
  `.ninja_log`/`.ninja_deps` are copied with their mtimes. Copies, never hard links: tools
  rewrite outputs, and a hard link would let a lane write the main checkout's files.
- `post` (after `configure.py`): `build.ninja` names tools by absolute path, so each log
  hash is rewritten only if it equals ninja's hash (rapidhash, log v7, ninja 1.13) of the
  worktree's command with the main checkout's root in its place. Other entries stay, so
  ninja rebuilds them ("command line changed"). Another log version: left alone (full build).

## When it falls back
- A source that differs from the main checkout (or is new) is newer than every output:
  its users rebuild. A changed split input re-splits (configure.py's own stamp check), which
  rebuilds every asm object.
- An output stale in the main checkout (older than an input there, or missing from its log,
  or built with another command) is rebuilt in the lane too.
- A compiler or flag change (cpatch5-style) changes the command, so the hash check fails
  and those objects rebuild.
- No `.ninja_log` or `asm/` in the main checkout: full build, as before.

## Open
- The main checkout's `.ninja_log` (2026-11-09 11:50) has 176 entries, none for
  `build/objdiff/` or `build/expected/`, so every lane still builds those 180 edges (about
  30 s of the 40-65 s). Building the main checkout's default target (or running gates there)
  after a merge would let lanes reuse them too.
- A build running in the main checkout while a lane sets up: an object finished after the
  log was copied has the old entry, whose mtime is older than its newer input, so it is
  rebuilt; not tested.
- `tools/compiler_fp/elfmin.py` differs between the main checkout's working tree and
  `2aaf291` (an uncommitted edit there); it is not a build input.
