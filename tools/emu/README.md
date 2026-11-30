# Emulator launcher

`launch.ps1` runs a portable PCSX2 v2.8.2 on a throwaway user dir, so behaviour checks can boot the game (or a rebuilt ELF) without touching anyone's own PCSX2 install or settings. It is the only way this project runs the emulator.

## Setup

You need Windows with Windows PowerShell 5.1, Python 3.12 or later (`py -3`), 7-Zip's `7z` or `7za` on the PATH, and two monitors (see "Monitors" below). You also need:
- `<bios>`: a BIOS dumped from your own PlayStation 2 console (the runs so far used a USA v2.00 BIOS, `ps2-0200a-20040614.bin`). The project never supplies or downloads one; PCSX2's documentation describes how to dump it.
- `<image>`: your own disc image of the game (the one `tools/extract.py` checks).
- `<work>`: a scratch folder of your own, outside the repository, for the runs' files.

```
py -3 -I tools/emu/fetch_pcsx2.py
```

This downloads `pcsx2-v2.8.2-windows-x64-Qt.7z` from the official GitHub release, checks SHA-256 `7dfc829ca1994cc1045ac49f05e39b6cf968b72e6a374c40e05c2a2b4ac200b4` (the digest on the release page), unpacks it into `build/tools-shared/emu/pcsx2-v2.8.2/` with 7-Zip and copies the launcher, the settings template and this README next to it. It fetches nothing else. You supply your own BIOS dump and game image.

## Use

From Windows PowerShell 5.1:

```
& build/tools-shared/emu/launch.ps1 -Scratch <work>/emu -Game <image> -Bios <bios> -Seconds 40 -ShotAt 15,30
```

| Option | Meaning |
|---|---|
| `-Scratch <dir>` | Scratch folder. The launcher clears `PCSX2/`, `bios/` and `shots/` in it, then writes everything there. |
| `-Game <file>` | Disc image (`.iso`, `.zso`, ...). |
| `-Seconds <n>` | Run time. The launcher then ends the emulator. |
| `-Bios <file>` | BIOS dump, copied into `<scratch>/bios/` for the run. Without `-Bios` the launcher takes the environment variable `DC_EMU_BIOS`, and stops if neither is set. |
| `-Elf <file>` | Boot this ELF instead of the disc's own (passed as `-elf`), with the disc still mounted. |
| `-ShotAt <s,...>` | Seconds after start at which to save an in-app screenshot. Turns on PINE. |
| `-WindowX`, `-WindowY` | Position stored for the display window. Default 2080,100; must be on a secondary monitor or the launcher refuses to start ("Monitors"). |
| `-PineSlot <port>` | PINE port on 127.0.0.1, default 28011. |
| `-Pcsx2 <exe>` | Another `pcsx2-qt.exe`. Default: `pcsx2-v2.8.2/` next to the script. |

Outputs in the scratch folder:

- `launch.log`: the command line, every change in the emulator's visible windows (handle, minimized or not, rectangle, title), shots, the stop, and a `violations:` count;
- `pcsx2.log`: the emulator's own log;
- `shots/tNNNs.png` with the `tNNNs.p2s` save state each was taken from;
- `PCSX2/`: the scratch data root (settings, memory cards, save states, cache).

## How it keeps to the project's rules

- **User dir:** `-datapath <scratch>` makes `<scratch>/PCSX2` the data root. The settings come from `PCSX2.ini.template`, so memory cards, save states, cache and logs all land there. The launcher refuses to run if a `portable.ini` or `portable.txt` sits next to the exe, because that would move the data root into the shared tool folder. PCSX2 writes NVRAM and MEC files next to the BIOS, which is why the BIOS is copied into the scratch folder first.
- **Window:** the process starts with `SW_SHOWMINNOACTIVE`, so the display window opens minimized and inactive. Its stored geometry (`DisplayWindowGeometry`, a Qt `saveGeometry` blob the launcher builds) puts it on monitor 2 if it is ever restored. The main window stays hidden (`-nogui`, `HideMainWindowWhenRunning`). Every 250 ms the launcher lists the process's visible windows. Any window found on monitor 1 is minimized at once and counted as a violation.
- **Focus:** Qt activates the window when it shows it. The launcher calls `LockSetForegroundWindow` for the run and, if the focus still lands on the emulator, hands it back to the previous window and logs a violation. A user's click or Alt press lifts that lock, as Windows always does.
- **Sound:** muted, `Null` output backend.
- **Input:** SDL, XInput and DInput input sources are off, so the emulator never reads a controller.
- **Network:** PINE listens on 127.0.0.1 only, and only when `-ShotAt` is given. Achievements, Discord presence and the update check are off.
- **Captures:** a shot is a save state requested over PINE. PCSX2 stores a `Screenshot.png` of the current frame inside the `.p2s`, and the launcher extracts it. Nothing captures the screen. This works with the window minimized.
- **One at a time:** the launcher holds `build/tools-shared/emu/launch.lock` (opened exclusively) for the whole run. A second launch fails until the first ends.
- **Stopping:** the emulator runs inside a job object with kill-on-close. At the end, or if the launcher dies, Windows ends the job's processes, and only those. Nothing is stopped by name.

## Monitors

The launcher is written for a machine with two monitors, where the emulator's window must stay off the primary one. Before it starts the emulator, it lists the screens (primary first) and checks that the point `-WindowX`,`-WindowY` lies inside a screen that is not the primary. If it doesn't, the launcher stops with `(X,Y) is not on a secondary monitor; refusing to start` and runs nothing. So on a machine with one monitor it does not run at all; a different `-WindowX`/`-WindowY` must be a point on your second monitor (the default, 2080,100, assumes a second monitor to the right of a 1920-pixel primary).

## Limits

- The window poll runs every 250 ms. A window that flashed for less than that would not be logged.
- If the launcher itself is killed, the job still ends the emulator, but the foreground lock stays until the next click or Alt press, and an unheld `launch.lock` file stays behind (harmless: the next run reopens it).
- With an empty scratch memory card the game stops at its "create system save data" prompt, about 25 s after boot. Nothing presses buttons. Getting further needs a save state to start from (PCSX2's `-statefile`), which the launcher doesn't offer yet.
