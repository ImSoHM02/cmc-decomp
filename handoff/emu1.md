# emu1 hand-off: the emulator launcher

Done: `docs/matching-log.md` "## emu1"; usage in `tools/emu/README.md`.

## State
- PCSX2 v2.8.2 portable is installed in `build/tools-shared/emu/pcsx2-v2.8.2/` (main checkout), with `launch.ps1`, `PCSX2.ini.template` and `README.md` next to it. Reinstall or install elsewhere with `py -3 -I tools/emu/fetch_pcsx2.py` (verifies SHA-256 `7dfc829c...00b4`).
- Run: `& build/tools-shared/emu/launch.ps1 -Scratch F:/dcw/work/<task>/emu -Game <image> -Seconds <n> [-ShotAt s,...] [-Elf <rebuilt.elf>] [-Bios <file>]`. Shots land in `<scratch>/shots/tNNNs.png`.
- Tested: boot to the memory card prompt, shots non-black, process ended by the job, lock refuses a second launcher, killing the launcher ends the emulator.

## Open
1. `-Elf` (a rebuilt ELF with the disc mounted) is wired but not run: no fresh rebuilt ELF was in scope for this lane.
2. Nothing gets past the "Create new system save data?" prompt (about 24 s). A `-State <p2s>` option (PCSX2's `-statefile`) would let checks start from a saved point.
3. PINE memory reads and writes (opcodes 0-7) are a few lines on top of `Invoke-Pine` if the equivalence checkers want RAM snapshots.
4. Owner decision: the launcher calls `LockSetForegroundWindow` for the run, a desktop-wide lock that any click or Alt press lifts. It is what stopped the 0.5 s focus grab seen once without it.
