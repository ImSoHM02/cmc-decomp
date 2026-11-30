# tools/emu/launch.ps1: runs the portable PCSX2 v2.8.2 on a scratch user dir.
# Usage and rules: tools/emu/README.md. Windows PowerShell 5.1.
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)][string]$Scratch,
    [Parameter(Mandatory = $true)][string]$Game,
    [Parameter(Mandatory = $true)][int]$Seconds,
    [string]$Bios = $env:DC_EMU_BIOS,
    [string]$Elf = '',
    [int[]]$ShotAt = @(),
    [int]$WindowX = 2080,
    [int]$WindowY = 100,
    [int]$PineSlot = 28011,
    [string]$Pcsx2 = ''
)
$ErrorActionPreference = 'Stop'

Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
using System.Text;
using System.Collections.Generic;

public static class EmuHost {
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    struct STARTUPINFO {
        public int cb; public string lpReserved; public string lpDesktop; public string lpTitle;
        public int dwX, dwY, dwXSize, dwYSize, dwXCountChars, dwYCountChars, dwFillAttribute, dwFlags;
        public short wShowWindow, cbReserved2; public IntPtr lpReserved2, hStdInput, hStdOutput, hStdError;
    }
    [StructLayout(LayoutKind.Sequential)]
    struct PROCESS_INFORMATION { public IntPtr hProcess, hThread; public int dwProcessId, dwThreadId; }
    [StructLayout(LayoutKind.Sequential)]
    struct JOBOBJECT_BASIC_LIMIT_INFORMATION {
        public long PerProcessUserTimeLimit, PerJobUserTimeLimit; public uint LimitFlags;
        public UIntPtr MinimumWorkingSetSize, MaximumWorkingSetSize; public uint ActiveProcessLimit;
        public UIntPtr Affinity; public uint PriorityClass, SchedulingClass;
    }
    [StructLayout(LayoutKind.Sequential)]
    struct IO_COUNTERS { public ulong a, b, c, d, e, f; }
    [StructLayout(LayoutKind.Sequential)]
    struct JOBOBJECT_EXTENDED_LIMIT_INFORMATION {
        public JOBOBJECT_BASIC_LIMIT_INFORMATION Basic; public IO_COUNTERS Io;
        public UIntPtr ProcessMemoryLimit, JobMemoryLimit, PeakProcessMemoryUsed, PeakJobMemoryUsed;
    }
    [StructLayout(LayoutKind.Sequential)]
    public struct RECT { public int Left, Top, Right, Bottom; }

    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode)]
    static extern bool CreateProcess(string app, StringBuilder cmd, IntPtr pa, IntPtr ta, bool inherit,
        uint flags, IntPtr env, string cwd, ref STARTUPINFO si, out PROCESS_INFORMATION pi);
    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode)]
    static extern IntPtr CreateJobObject(IntPtr a, string name);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool SetInformationJobObject(IntPtr job, int cls, ref JOBOBJECT_EXTENDED_LIMIT_INFORMATION info, int len);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool AssignProcessToJobObject(IntPtr job, IntPtr proc);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool TerminateJobObject(IntPtr job, uint code);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern uint ResumeThread(IntPtr thread);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool CloseHandle(IntPtr h);
    [DllImport("kernel32.dll")]
    static extern uint WaitForSingleObject(IntPtr h, uint ms);

    delegate bool EnumProc(IntPtr hwnd, IntPtr lp);
    [DllImport("user32.dll")] static extern bool EnumWindows(EnumProc cb, IntPtr lp);
    [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
    [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
    [DllImport("user32.dll")] public static extern bool IsIconic(IntPtr h);
    [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
    [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetWindowText(IntPtr h, StringBuilder s, int n);
    [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
    [DllImport("user32.dll")] public static extern bool ShowWindowAsync(IntPtr h, int cmd);
    [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
    // 1 = LSFW_LOCK, 2 = LSFW_UNLOCK. Works only while this process may set the foreground;
    // any user click or Alt press lifts it anyway.
    [DllImport("user32.dll")] public static extern bool LockSetForegroundWindow(uint code);

    public static IntPtr Job, Proc;
    public static int Pid;

    // Starts the command suspended inside a kill-on-close job, then resumes it.
    // show: the STARTUPINFO show command (7 = SW_SHOWMINNOACTIVE).
    public static int Start(string cmdline, string cwd, short show) {
        Job = CreateJobObject(IntPtr.Zero, null);
        if (Job == IntPtr.Zero) throw new Exception("CreateJobObject failed " + Marshal.GetLastWin32Error());
        var info = new JOBOBJECT_EXTENDED_LIMIT_INFORMATION();
        info.Basic.LimitFlags = 0x2000; // JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE
        if (!SetInformationJobObject(Job, 9, ref info, Marshal.SizeOf(typeof(JOBOBJECT_EXTENDED_LIMIT_INFORMATION))))
            throw new Exception("SetInformationJobObject failed " + Marshal.GetLastWin32Error());
        var si = new STARTUPINFO();
        si.cb = Marshal.SizeOf(typeof(STARTUPINFO));
        si.dwFlags = 0x1; // STARTF_USESHOWWINDOW
        si.wShowWindow = show;
        PROCESS_INFORMATION pi;
        // CREATE_SUSPENDED | CREATE_UNICODE_ENVIRONMENT
        if (!CreateProcess(null, new StringBuilder(cmdline), IntPtr.Zero, IntPtr.Zero, false, 0x4 | 0x400,
                IntPtr.Zero, cwd, ref si, out pi))
            throw new Exception("CreateProcess failed " + Marshal.GetLastWin32Error());
        if (!AssignProcessToJobObject(Job, pi.hProcess)) {
            int e = Marshal.GetLastWin32Error();
            TerminateProcessSafe(pi.hProcess);
            throw new Exception("AssignProcessToJobObject failed " + e);
        }
        ResumeThread(pi.hThread);
        CloseHandle(pi.hThread);
        Proc = pi.hProcess; Pid = pi.dwProcessId;
        return Pid;
    }
    [DllImport("kernel32.dll")] static extern bool TerminateProcess(IntPtr h, uint code);
    static void TerminateProcessSafe(IntPtr h) { TerminateProcess(h, 1); CloseHandle(h); }

    public static bool Exited(uint ms) { return WaitForSingleObject(Proc, ms) == 0; }

    // Ends every process in the job (only ours) and waits for the process.
    public static bool Stop() {
        TerminateJobObject(Job, 1);
        bool gone = Exited(10000);
        CloseHandle(Job); Job = IntPtr.Zero;
        return gone;
    }

    // One line per visible top-level window of the process: handle, iconic, rect, title.
    public static List<string> Windows(out bool onPrimary, int primaryRight, int primaryBottom) {
        var lines = new List<string>();
        bool hit = false;
        uint want = (uint)Pid;
        EnumWindows(delegate (IntPtr h, IntPtr lp) {
            uint pid; GetWindowThreadProcessId(h, out pid);
            if (pid != want || !IsWindowVisible(h)) return true;
            RECT r; GetWindowRect(h, out r);
            bool iconic = IsIconic(h);
            var t = new StringBuilder(256); GetWindowText(h, t, 256);
            if (!iconic && r.Left < primaryRight && r.Right > 0 && r.Top < primaryBottom && r.Bottom > 0) {
                hit = true;
                ShowWindowAsync(h, 7); // SW_SHOWMINNOACTIVE
            }
            lines.Add(String.Format("hwnd=0x{0:x} iconic={1} rect=({2},{3})-({4},{5}) title=\"{6}\"",
                h.ToInt64(), iconic, r.Left, r.Top, r.Right, r.Bottom, t));
            return true;
        }, IntPtr.Zero);
        onPrimary = hit;
        return lines;
    }

    public static bool ForegroundIsOurs() {
        IntPtr h = GetForegroundWindow(); uint pid;
        GetWindowThreadProcessId(h, out pid);
        return pid == (uint)Pid;
    }
}
'@

function Log([string]$msg) {
    $line = '{0:HH:mm:ss.fff} {1}' -f (Get-Date), $msg
    Write-Host $line
    Add-Content -LiteralPath $script:LogFile -Value $line -Encoding UTF8
}

# Qt QWidget::saveGeometry() blob, format version 3.0 (Qt 6.3+), base64.
function Get-QtGeometry([int]$x, [int]$y, [int]$w, [int]$h, [int]$screenIndex, [int]$screenWidth) {
    $ms = New-Object System.IO.MemoryStream
    $put32 = { param($v) $b = [BitConverter]::GetBytes([int32]$v); [Array]::Reverse($b); $ms.Write($b, 0, 4) }
    $put16 = { param($v) $b = [BitConverter]::GetBytes([uint16]$v); [Array]::Reverse($b); $ms.Write($b, 0, 2) }
    $rect = { param($l, $t, $r, $b) & $put32 $l; & $put32 $t; & $put32 $r; & $put32 $b }
    & $put32 0x1D9D0CB; & $put16 3; & $put16 0
    & $rect ($x - 8) ($y - 31) ($x + $w + 7) ($y + $h + 7)   # frameGeometry
    & $rect $x $y ($x + $w - 1) ($y + $h - 1)                # normalGeometry
    & $put32 $screenIndex
    $ms.WriteByte(0); $ms.WriteByte(0)                       # not maximized, not fullscreen
    & $put32 $screenWidth
    & $rect $x $y ($x + $w - 1) ($y + $h - 1)                # geometry (3.0)
    return [Convert]::ToBase64String($ms.ToArray())
}

# PINE request: u32 total size, opcode, args. Reply: u32 size, u8 result (0 = ok), data.
function Invoke-Pine([byte[]]$body) {
    $c = New-Object System.Net.Sockets.TcpClient
    try {
        $c.Connect('127.0.0.1', $PineSlot)
        $s = $c.GetStream(); $s.ReadTimeout = 15000
        $req = [BitConverter]::GetBytes([uint32]($body.Length + 4)) + $body
        $s.Write($req, 0, $req.Length)
        $hdr = New-Object byte[] 4; $n = 0
        while ($n -lt 4) { $k = $s.Read($hdr, $n, 4 - $n); if ($k -le 0) { throw 'PINE closed' }; $n += $k }
        $len = [BitConverter]::ToUInt32($hdr, 0) - 4
        $rest = New-Object byte[] $len; $n = 0
        while ($n -lt $len) { $k = $s.Read($rest, $n, $len - $n); if ($k -le 0) { throw 'PINE closed' }; $n += $k }
        return , $rest
    } finally { $c.Close() }
}

# Saves a state through PINE and pulls the screenshot PCSX2 stores inside the .p2s.
function Save-Shot([int]$slot, [int]$t) {
    $states = Join-Path $script:Data 'sstates'
    $asked = (Get-Date).ToUniversalTime().AddSeconds(-1)
    $r = Invoke-Pine ([byte[]](0x09, $slot))
    if ($r[0] -ne 0) { Log "shot t=$t`s: PINE save state failed (result $($r[0]))"; return }
    $want = '*.{0:d2}.p2s' -f $slot
    $deadline = (Get-Date).AddSeconds(20)
    $lastLen = -1
    while ((Get-Date) -lt $deadline) {
        Start-Sleep -Milliseconds 500
        $f = @(Get-ChildItem -LiteralPath $states -File -ErrorAction SilentlyContinue |
               Where-Object { $_.Name -like $want -and $_.LastWriteTimeUtc -ge $asked })
        if ($f.Count -eq 0) { continue }
        $f = $f[0]
        if ($f.Length -ne $lastLen) { $lastLen = $f.Length; continue }   # wait until the size settles
        $dst = Join-Path $script:Shots ('t{0:d3}s.p2s' -f $t)
        Copy-Item -LiteralPath $f.FullName -Destination $dst -Force
        Add-Type -AssemblyName System.IO.Compression.FileSystem
        $zip = [System.IO.Compression.ZipFile]::OpenRead($dst)
        try {
            $e = $zip.Entries | Where-Object { $_.Name -eq 'Screenshot.png' } | Select-Object -First 1
            if (-not $e) { Log "shot t=$t`s: no Screenshot.png in $($f.Name)"; return }
            $png = Join-Path $script:Shots ('t{0:d3}s.png' -f $t)
            [System.IO.Compression.ZipFileExtensions]::ExtractToFile($e, $png, $true)
            Log "shot t=$t`s: $png ($((Get-Item $png).Length) bytes)"
        } finally { $zip.Dispose() }
        return
    }
    Log "shot t=$t`s: no new $want in $states"
}

# ---- paths and checks
$here = $PSScriptRoot
if (-not $Pcsx2) {
    foreach ($c in @((Join-Path $here 'pcsx2-v2.8.2\pcsx2-qt.exe'),
                     (Join-Path $here '..\..\build\tools-shared\emu\pcsx2-v2.8.2\pcsx2-qt.exe'))) {
        if (Test-Path -LiteralPath $c) { $Pcsx2 = (Resolve-Path -LiteralPath $c).Path; break }
    }
}
if (-not $Pcsx2 -or -not (Test-Path -LiteralPath $Pcsx2)) { throw 'pcsx2-qt.exe not found: run tools/emu/fetch_pcsx2.py or pass -Pcsx2' }
if (-not $Bios) { throw 'no BIOS: pass -Bios <file> or set DC_EMU_BIOS' }
foreach ($p in @($Game, $Bios)) { if (-not (Test-Path -LiteralPath $p)) { throw "missing: $p" } }
if ($Elf -and -not (Test-Path -LiteralPath $Elf)) { throw "missing: $Elf" }
$template = Join-Path $here 'PCSX2.ini.template'
if (-not (Test-Path -LiteralPath $template)) { throw "missing: $template" }
$exeDir = Split-Path -Parent $Pcsx2
foreach ($m in @('portable.ini', 'portable.txt')) {
    if (Test-Path -LiteralPath (Join-Path $exeDir $m)) { throw "$m next to pcsx2-qt.exe would override -datapath; remove it" }
}

# ---- lock: one emulator at a time on this machine (released when this process ends)
$lockPath = Join-Path $exeDir '..\launch.lock'
try {
    $lock = [System.IO.File]::Open($lockPath, 'OpenOrCreate', 'ReadWrite', 'None')
} catch { throw "another launch.ps1 holds $lockPath" }

try {
    # ---- fresh scratch dir
    New-Item -ItemType Directory -Force -Path $Scratch | Out-Null
    $Scratch = (Resolve-Path -LiteralPath $Scratch).Path
    $script:Data = Join-Path $Scratch 'PCSX2'   # -datapath D makes D\PCSX2 the data root
    if (Test-Path -LiteralPath $script:Data) { Remove-Item -Recurse -Force -LiteralPath $script:Data }
    $script:Shots = Join-Path $Scratch 'shots'
    if (Test-Path -LiteralPath $script:Shots) { Remove-Item -Recurse -Force -LiteralPath $script:Shots }
    New-Item -ItemType Directory -Force -Path (Join-Path $script:Data 'inis'), $script:Shots | Out-Null
    $script:LogFile = Join-Path $Scratch 'launch.log'
    Set-Content -LiteralPath $script:LogFile -Value '' -Encoding UTF8
    $lock.SetLength(0); $lb = [Text.Encoding]::ASCII.GetBytes("$PID $Scratch"); $lock.Write($lb, 0, $lb.Length); $lock.Flush()

    # ---- monitors: Qt lists the primary screen first, then the others in system order
    Add-Type -AssemblyName System.Windows.Forms
    $screens = @([System.Windows.Forms.Screen]::AllScreens | Sort-Object { -not $_.Primary })
    $primary = $screens[0].Bounds
    $idx = -1
    for ($i = 0; $i -lt $screens.Count; $i++) {
        if ($screens[$i].Bounds.Contains($WindowX, $WindowY)) { $idx = $i }
    }
    if ($idx -lt 1) { throw "($WindowX,$WindowY) is not on a secondary monitor; refusing to start" }
    foreach ($s in $screens) { Log "screen $($s.DeviceName) primary=$($s.Primary) bounds=$($s.Bounds)" }
    $geom = Get-QtGeometry $WindowX $WindowY 640 480 $idx $screens[$idx].Bounds.Width

    # ---- settings
    # PCSX2 writes NVRAM/MEC files next to the BIOS, so it gets a scratch copy, never the owner's folder.
    $biosDir = Join-Path $Scratch 'bios'
    if (Test-Path -LiteralPath $biosDir) { Remove-Item -Recurse -Force -LiteralPath $biosDir }
    New-Item -ItemType Directory -Force -Path $biosDir | Out-Null
    $biosFull = Join-Path $biosDir (Split-Path -Leaf $Bios)
    Copy-Item -LiteralPath $Bios -Destination $biosFull -Force
    $ini = (Get-Content -LiteralPath $template -Raw)
    $ini = $ini.Replace('@GEOMETRY@', $geom).Replace('@PINESLOT@', "$PineSlot")
    $ini = $ini.Replace('@PINE@', $(if ($ShotAt.Count) { 'true' } else { 'false' }))
    $ini = $ini.Replace('@BIOSDIR@', (Split-Path -Parent $biosFull)).Replace('@BIOSFILE@', (Split-Path -Leaf $biosFull))
    Set-Content -LiteralPath (Join-Path $script:Data 'inis\PCSX2.ini') -Value $ini -Encoding UTF8

    $q = { param($s) '"' + $s + '"' }
    $cmd = (& $q $Pcsx2) + ' -batch -nogui -nofullscreen -fastboot -datapath ' + (& $q $Scratch) +
           ' -logfile ' + (& $q (Join-Path $Scratch 'pcsx2.log'))
    if ($Elf) { $cmd += ' -elf ' + (& $q (Resolve-Path -LiteralPath $Elf).Path) }
    $cmd += ' -- ' + (& $q (Resolve-Path -LiteralPath $Game).Path)
    Log "cmd: $cmd"

    # Qt activates the display window when it shows it. If this launcher inherited the right to
    # set the foreground window (from the shell the owner may be using), the child inherits it
    # too, so lock foreground changes for the run and hand the focus back if it moves anyway.
    $prevFg = [EmuHost]::GetForegroundWindow()
    $script:FgLocked = [EmuHost]::LockSetForegroundWindow(1)
    Log "foreground lock: $($script:FgLocked)"
    $pidStarted = [EmuHost]::Start($cmd, $exeDir, 7)   # SW_SHOWMINNOACTIVE
    Log "started pid $pidStarted in a kill-on-close job"

    $t0 = Get-Date
    $pending = @($ShotAt | Sort-Object)
    $slot = 1
    $lastWin = ''
    $violations = 0
    while ($true) {
        $el = ((Get-Date) - $t0).TotalSeconds
        if ([EmuHost]::Exited(250)) { Log "pid $pidStarted exited by itself at $([int]$el)s"; break }
        $onPrimary = $false
        $wins = [EmuHost]::Windows([ref]$onPrimary, $primary.Right, $primary.Bottom)
        $cur = $wins -join ' | '
        if ($cur -ne $lastWin) { Log "windows: $(if ($cur) { $cur } else { 'none visible' })"; $lastWin = $cur }
        if ($onPrimary) { $violations++; Log 'VIOLATION: a window of ours was on monitor 1; minimized it' }
        if ([EmuHost]::ForegroundIsOurs()) {
            $violations++
            $back = $false
            if ($prevFg -ne [IntPtr]::Zero) { $back = [EmuHost]::SetForegroundWindow($prevFg) }
            Log "VIOLATION: our window has the focus; handed back: $back"
        }
        if ($pending.Count -and $el -ge $pending[0]) {
            try { Save-Shot $slot $pending[0] } catch { Log "shot t=$($pending[0])s failed: $_" }
            $pending = @($pending | Select-Object -Skip 1)
            $slot = ($slot % 9) + 1
        }
        if ($el -ge $Seconds) { break }
    }
    $gone = [EmuHost]::Stop()
    Log "stopped pid $pidStarted (job terminated); process gone: $gone"
    if (Get-Process -Id $pidStarted -ErrorAction SilentlyContinue) { Log "WARNING: pid $pidStarted still listed" }
    Log "violations: $violations"
    Log "outputs: $Scratch (shots\, pcsx2.log, PCSX2\)"
} finally {
    if ([EmuHost]::Job -ne [IntPtr]::Zero) { [void][EmuHost]::Stop() }
    if ($script:FgLocked) { [void][EmuHost]::LockSetForegroundWindow(2) }
    $lock.Close()
    Remove-Item -LiteralPath $lockPath -ErrorAction SilentlyContinue
}
