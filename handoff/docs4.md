# docs4 hand-off (recovery-test doc gaps)

Done: one statement of the scope and the `-al3` game compiler (`docs/contributing.md` "Goal", `docs/toolchain.md` section 1; compiler-id and mwcc_patch point there); "How changes are accepted" with the process words; community rules; recon's full disc SHA-1 and Phase 0 outcomes; prerequisites and the emulator README's placeholders and one-monitor behaviour; one route for names; `tools/merge_overrides.py` tracked.

Open, in order:
1. `tools/progress.py` line 291 still writes "four byte patches and two passes" into the README: say "byte patches and ported passes (`docs/contributing.md` "Goal")".
2. `tests/behaviour/README.md` line 48 has a machine path for `-Scratch`: use `<work>/emu` as `tools/emu/README.md` does.
3. `tools/emu/launch.ps1`'s `-Bios` default is a machine path, and the launcher refuses to start with one monitor (README "Monitors"); a placeholder default and a one-monitor mode are tool changes for the owner.
4. Documented steps that still need gitignored scripts: `docs/matching-notes.md` 342 (now `tools/merge_overrides.py`) and 340 (`toolsfix4/vslots.py`), 118 (`regs1/voidscan.py`); `docs/toolchain.md` 103 and 141 (`flake2/repeat2.py`, `flake3/repeat3.py` for testing a patched compiler); ruling-log lines 485-565 (`rename12/slot.py`, `rename17/vtalign.py`, `alch293/rowcheck.py`, `gppool1/fbits.py`, `rename24/light70.py`, `alch297/gen8.py`, `alch334/slotfind.py`).
5. A plain `tools/alchemy_meta.py` run on `bd2a2172` rewrites four `ss*` headers and `docs/alchemy-classes.md`, and `merge_overrides.py --dry` then reports 201 overrides to insert in 93 kept headers: the tracked headers lag the generator.
