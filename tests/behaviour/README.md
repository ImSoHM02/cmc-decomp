# Behaviour scenarios

A scenario is an emulator check kept in the repository, so that a runtime comparison between the original game and our C is done once and can be run again whenever the C changes. A `NonMatching` function reaches the `runtime` equivalence level in `docs/hard-functions.md` when a scenario that runs it gives the original's results; its row then names the scenario (`equivalence: runtime (tests/behaviour/NAME)`). Handbook facts about what the player sees can cite a scenario as their evidence.

No scenario exists yet, and `tools/behaviour_run.py`, which will run them, is still to be written. This file fixes the format and the runner's interface so that both can be built against it.

## What a scenario folder holds

Each scenario is a folder `tests/behaviour/<name>/`, named in lower case with hyphens after what it checks (`boot-to-title`, `card-create-save`).

| File | What it holds |
|---|---|
| `README.md` | What the scenario checks; the functions it runs (current symbol names) and the handbook sections it supports; what it needs first (a memory card another scenario creates, for example); how long it runs. |
| `input.txt` | The input, as a script of timed pad events starting from power-on (one line each: the second or frame, the pad, the buttons held), or the name of the earlier scenario whose end state it starts from. |
| `probes.txt` | What to read and when, one probe per line (format below). |
| `expected.txt` | The original's results, one line per probe: the probe's name and the value or hash. Values and hashes only. |

A scenario starts from power-on, or from the memory card an earlier scenario leaves in its scratch folder; the runner runs that scenario first. It never starts from a save state, since a state is a full RAM image of the game.

### Probes

`probes.txt` has one probe per line, `#` lines being comments:

```
NAME  AT  read  SYMBOL[+OFFSET]  SIZE
NAME  AT  frame
```

- `NAME` is the probe's name in `expected.txt`.
- `AT` is the time of the read: seconds from the start (`30s`) for now, or a frame number (`f1800`) once the runner can count frames. A probe read by time needs a value that holds still for a while around that time (a settled menu, a loaded table), since two runs never line up to the frame.
- `read` reads `SIZE` bytes (1, 2, 4, 8, or a larger block, printed as its SHA-1) at a symbol plus an offset. Use a symbol name and not an address: a build with the guarded C bodies compiled moves functions and data, so the runner looks each symbol up in the map of the ELF it is running.
- `frame` hashes the frame the emulator shows at that time (its SHA-1); the image itself is never kept.

## Running a scenario

```
python tools/behaviour_run.py tests/behaviour/<name> [--build ELF] [--original] [--update]
```

This is the interface the runner will have; none of it runs yet.

- The runner runs the scenario twice: on the original executable from the owner's disc image, and on our ELF (`--build`, default an ELF linked with the guarded C bodies compiled, that is with `NON_MATCHING` defined; `configure.py` has no such target yet, and the runner's lane adds it). `--original` runs the original only.
- It prints one line per probe, `OK NAME` or `DIFF NAME original=... ours=...`, then a count, and exits 1 on any `DIFF`. `--update` writes the original's results to `expected.txt` instead; that is how a new scenario gets its expected values.
- It takes the emulator launcher's path from the environment variable `DC_EMU_LAUNCHER` (default `build/tools-shared/emu/launch.ps1`) and the disc image from `DC_GAME_IMAGE`, so no path on the owner's machine is written in the repository.

The runner starts the emulator only through the project's launcher, `tools/emu/launch.ps1` (its README is `tools/emu/README.md`). The launcher already keeps the run inside the project's rules: a scratch user dir, the display window minimized on monitor 2 without focus, sound off, no controller input, PINE on 127.0.0.1 only, one instance at a time, and the emulator in a job object that ends with the launcher. A scenario run uses:

- `-Scratch <work>/emu`, `<work>` being the runner's own scratch folder outside the repository, cleared by the launcher;
- `-Bios` from `DC_EMU_BIOS` (the launcher reads that variable when `-Bios` is not given);
- `-Game` from `DC_GAME_IMAGE`, and `-Elf <our ELF>` for our build, with the disc still mounted;
- `-Seconds` from the latest probe plus a margin;
- the probes through PINE on 127.0.0.1 (`-PineSlot`). PINE reads memory by address, which the runner takes from the ELF's map.

The launcher still lacks three things a scenario needs, which the runner's lane adds to it: playing `input.txt` (today nothing presses buttons, so an empty memory card stops the game at its "create system save data" prompt about 25 seconds after boot), memory reads at given times (today the launcher uses PINE only to request shots), and a `-Scenario <dir>` option that runs a scenario's probes and writes their results to the scratch folder.

## What is never committed

Save states, RAM dumps, memory card images, frame images, screenshots, emulator logs that quote game memory, BIOS dumps and anything else taken from the game or the console. They are game data, and they stay in the run's scratch folder, which is deleted with the task. A scenario folder holds only text written by people and the values and hashes in `expected.txt`.
