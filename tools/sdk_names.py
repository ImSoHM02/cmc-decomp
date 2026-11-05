#!/usr/bin/env python3
"""Name the Sony SDK 2.7 and newlib functions (0x2790B8-0x2A7270) from clean evidence.

    python tools/sdk_names.py            # write config/sdk_names.txt and print the counts
    python tools/sdk_names.py --check    # exit 1 if config/sdk_names.txt is out of date

The block stays in assembly; the names let game lanes read and declare their calls. Inputs are
the original executable (orig/SLUS_209.40) and the function starts splat wrote
(asm/**/*.s `glabel`, as tools/split_check.py reads them). The output is in symbol_addrs
format (`name = 0xADDR; // type:func size:0xN`) for the orchestrator to merge into
config/symbol_addrs.txt. Addresses already named there are left out.

Three kinds of evidence, each with its own section in the output:

  syscall  libkernl's stubs (`addiu $v1, $zero, N; syscall; jr $ra; nop`). Numbers map to
           names through ps2sdk's public ee/kernel/include/syscallnr.h and kernel.S
           (AFL 2.0), PCSX2's R5900 BIOS name table for numbers ps2sdk leaves out, and the
           alarm stubs' own use (see ALARM below). Stubs outside the main table belong to
           the kernel-patch objects, where the patched numbers (TLB, Copy) apply.
  string   a function whose own diagnostic string starts with its name
           ("sceMtapPortOpen: rpc error", "sceCdStPause call", "_x() is not ...").
  curated  CURATED below: names assigned by call structure, RPC server ids and function
           numbers, archive order and behaviour, each with a one-line evidence note. ps2sdk
           names are used where ps2sdk is the only clean source (fioOpen, padRead, mcOpen,
           SifLoadModule); Sony's own spelling is used only where a string in this binary or
           ps2sdk itself gives it (sceSifCallRpc, sceCdRead, sceMtapPortOpen).

No leaked SDK material and no symbol databases of unknown origin are used.
"""
import argparse
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

import rabbitizer

ROOT = Path(__file__).resolve().parent.parent
ORIG = ROOT / "orig" / "SLUS_209.40"
OUT = ROOT / "config" / "sdk_names.txt"
SYMS = ROOT / "config" / "symbol_addrs.txt"
BASE, FOFF = 0x100000, 0x80
SDK_START, SDK_END = 0x2790B8, 0x2A7270
GAME_START, GAME_END = 0x2A7270, 0x3D8748
STUB_TABLE = (0x282840, 0x2830E0)  # libkernl's main syscall stub table
GLABEL = re.compile(r"^glabel (\S+)\s*\n\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ", re.M)

# Library extents, in link order. Evidence: the `PsIIlib<name>27x0` banners in .data
# (0x3FE1F0 graph, 0x3FE230 dma, 0x3FE440 ipu, 0x3FE4C0 kernl, 0x3FFBC0 cdvd, 0x401780 pad,
# 0x4017C8 sdr, 0x401808 mc) and which code reads the data after each banner; the
# libraries' strings ("libdma:", "libpad:", "Libcdvd", "libmc", "libmtap:"); RPC server ids.
LIBRARIES = [
    (0x2790B8, 0x2792E8, "crt0"),
    (0x2792E8, 0x279D88, "libgraph"),
    (0x279D88, 0x27A5D0, "libdma"),
    (0x27A5D0, 0x282518, "libmpeg"),
    (0x282518, 0x282840, "libipu"),
    (0x282840, 0x28C1C8, "libkernl"),
    (0x28C1C8, 0x28DFD8, "libcdvd"),
    (0x28DFD8, 0x28F458, "libpad"),
    (0x28F458, 0x28F858, "libsdr"),
    (0x28F858, 0x291048, "libmc"),
    (0x291048, 0x2914D8, "libmtap"),
    (0x2914D8, 0x297F90, "newlib libm"),
    (0x297F90, 0x2A4630, "newlib libc"),
    (0x2A4630, 0x2A7270, "libgcc"),
]

# Syscall numbers -> names. ps2sdk ee/kernel/include/syscallnr.h unless noted.
SYSCALLS = {
    0x00: "RFU000",  # PCSX2 "RFU000_FullReset"
    0x01: "ResetEE", 0x02: "SetGsCrt", 0x03: "RFU003",  # 3: PCSX2
    0x04: "KExit", 0x05: "RFU005", 0x06: "_LoadExecPS2", 0x07: "_ExecPS2",  # 5: PCSX2
    0x08: "RFU008", 0x09: "RFU009",  # 8: PCSX2 (ps2sdk's name for it is "arbitrary")
    0x0A: "AddSbusIntcHandler", 0x0B: "RemoveSbusIntcHandler", 0x0C: "Interrupt2Iop",
    0x0D: "SetVTLBRefillHandler", 0x0E: "SetVCommonHandler", 0x0F: "SetVInterruptHandler",
    0x10: ["AddIntcHandler", "AddIntcHandler2"], 0x11: "RemoveIntcHandler",
    0x12: ["AddDmacHandler", "AddDmacHandler2"], 0x13: "RemoveDmacHandler",
    0x14: "_EnableIntc", 0x15: "_DisableIntc", 0x16: "_EnableDmac", 0x17: "_DisableDmac",
    -0x1A: "_iEnableIntc", -0x1B: "_iDisableIntc", -0x1C: "_iEnableDmac", -0x1D: "_iDisableDmac",
    0x20: "CreateThread", 0x21: "DeleteThread", 0x22: "StartThread", 0x23: "ExitThread",
    0x24: "ExitDeleteThread", 0x25: "TerminateThread", -0x26: "iTerminateThread",
    0x27: "DisableDispatchThread", 0x28: "EnableDispatchThread", 0x29: "ChangeThreadPriority",
    -0x2A: "iChangeThreadPriority", 0x2B: "RotateThreadReadyQueue",
    -0x2C: "_iRotateThreadReadyQueue", 0x2D: "ReleaseWaitThread", -0x2E: "iReleaseWaitThread",
    0x2F: "GetThreadId", 0x30: "ReferThreadStatus", -0x31: "iReferThreadStatus",
    0x32: "SleepThread", 0x33: "WakeupThread", -0x34: "_iWakeupThread",
    0x35: "CancelWakeupThread", -0x36: "iCancelWakeupThread", 0x37: "SuspendThread",
    -0x38: "_iSuspendThread", 0x39: "ResumeThread", -0x3A: "iResumeThread", 0x3B: "RFU059",
    0x3C: "SetupThread", 0x3D: "SetupHeap", 0x3E: "EndOfHeap", 0x3F: "RFU063",  # 3F: PCSX2
    0x40: "CreateSema", 0x41: "DeleteSema", 0x42: "SignalSema", -0x43: "iSignalSema",
    0x44: "WaitSema", 0x45: "PollSema", -0x46: "iPollSema", 0x47: "ReferSemaStatus",
    -0x48: "iReferSemaStatus", 0x49: "RFU073",  # 49: PCSX2 (positive here)
    0x4A: "SetOsdConfigParam", 0x4B: "GetOsdConfigParam", 0x4C: "GetGsHParam",
    0x4D: "GetGsVParam", 0x4E: "SetGsHParam", 0x4F: "SetGsVParam",
    0x50: "CreateEventFlag", 0x51: "DeleteEventFlag", 0x52: "SetEventFlag",
    -0x53: "iSetEventFlag",
    # 0x54-0x5A in the main table follow the BIOS's own numbering (PCSX2's table: event
    # flags; the stubs' sign pattern, an i- variant one number up, fits it). After the
    # kernel patches the same numbers are the TLB calls: see PATCHED.
    0x54: "ClearEventFlag", -0x55: "iClearEventFlag", 0x56: "WaitEventFlag",
    0x57: "PollEventFlag", -0x58: "iPollEventFlag", 0x59: "ReferEventFlagStatus",
    -0x5A: "iReferEventFlagStatus", 0x5B: "GetEntryAddress",
    0x5C: "EnableIntcHandler", -0x5C: "iEnableIntcHandler", 0x5D: "DisableIntcHandler",
    -0x5D: "iDisableIntcHandler", 0x5E: "EnableDmacHandler", -0x5E: "iEnableDmacHandler",
    0x5F: "DisableDmacHandler", -0x5F: "iDisableDmacHandler", 0x60: "KSeg0",
    0x61: "EnableCache", 0x62: "DisableCache", 0x63: "GetCop0", 0x64: "FlushCache",
    0x66: "CpuConfig", -0x67: "iGetCop0", -0x68: "iFlushCache", -0x6A: "iCpuConfig",
    0x6B: "sceSifStopDma", 0x6C: "SetCPUTimerHandler", 0x6D: "SetCPUTimer",
    0x6E: "SetOsdConfigParam2", 0x6F: "GetOsdConfigParam2", 0x70: "GsGetIMR",
    -0x70: "iGsGetIMR", 0x71: "GsPutIMR", -0x71: "iGsPutIMR", 0x72: "SetPgifHandler",
    0x73: "SetVSyncFlag", 0x74: "SetSyscall", 0x75: "_print", 0x76: "sceSifDmaStat",
    -0x76: "isceSifDmaStat", 0x77: "sceSifSetDma", -0x77: "isceSifSetDma",
    0x78: "sceSifSetDChain", -0x78: "isceSifSetDChain", 0x79: "sceSifSetReg",
    0x7A: "sceSifGetReg", 0x7B: "_ExecOSD", 0x7C: "Deci2Call", 0x7D: "PSMode",
    0x7E: "MachineType", 0x7F: "GetMemorySize", 0x80: "_GetGsDxDyOffset", 0x82: "_InitTLB",
    0x83: "FindAddress",
    # ALARM: Sony's stubs use 0xFC/0xFD/-0xFE/-0xFF, in ps2sdk's order (SetAlarm,
    # ReleaseAlarm, iSetAlarm, iReleaseAlarm). Use confirms it: 0xFC is called as
    # CreateSema / SetAlarm / WaitSema (0x28C1F0), and -0xFE re-arms the SIF RPC end handler
    # 0x285860 with (10, itself, packet), an iSetAlarm. ps2sdk numbers 0xFD/0xFE the other way.
    0xFC: "SetAlarm", 0xFD: "ReleaseAlarm", -0xFE: "iSetAlarm", -0xFF: "iReleaseAlarm",
}
# Stubs outside the main table, in the kernel-patch objects (0x28B000-0x28C200): there the
# numbers mean what the patches install (ps2sdk's numbering).
PATCHED = {
    0x55: "PutTLBEntry", -0x55: "iPutTLBEntry", 0x56: "_SetTLBEntry", -0x56: "iSetTLBEntry",
    0x57: "GetTLBEntry", -0x57: "iGetTLBEntry", 0x58: "ProbeTLBEntry", -0x58: "iProbeTLBEntry",
    0x59: "ExpandScratchPad", 0x5A: "Copy",
}

# Names a string would give that are wrong or unproven.
STRING_SKIP = {
    0x2795A0: "its message says 'sceGsDefDispEnv:'; the setter's real name is not proven",
}

# Hand-curated names. One per line: ADDR NAME evidence. "ps2sdk" means the open-source
# ps2sdk (AFL 2.0) has a function of that name doing the same thing in the same way;
# "newlib" means newlib's source (BSD-style), whose objects the linker pulled in archive
# (alphabetical) order, so neighbours confirm each other.
CURATED = """
# crt0
2790B8 _start ELF entry point: clears bss, SetupThread/SetupHeap, _InitSys, FlushCache, main, exit (ps2sdk crt0)
2792D8 _exit crt0's exit path, jumps to Exit (ps2sdk crt0)
2792E0 _root thread entry passed to SetupThread at 0x279258: ExitThread syscall (ps2sdk crt0)
# libgraph
279A70 sceGsSyncPath its messages "sceGsSyncPath: DMA Ch.1 does not terminate" and the DMA/VIF1/GIF register dumps
# libkernl: kernel wrappers (ps2sdk ee/kernel)
2834B0 _SyncDCache data-cache loop with index-writeback-invalidate (cache 0x14) per line (ps2sdk kernel.S)
283558 SyncDCache DIntr, _SyncDCache, EIntr (ps2sdk)
2835D8 iSyncDCache tail call to _SyncDCache (ps2sdk)
2835F0 _InvalidDCache data-cache loop with index-invalidate (cache 0x16) per line (ps2sdk kernel.S)
283698 InvalidDCache DIntr, _InvalidDCache, EIntr (ps2sdk)
283718 iInvalidDCache tail call to _InvalidDCache (ps2sdk)
283740 DisableIntc DIntr, _DisableIntc (syscall 0x15), EIntr (ps2sdk)
2837A8 EnableIntc DIntr, _EnableIntc (syscall 0x14), EIntr (ps2sdk)
283810 DisableDmac DIntr, _DisableDmac (syscall 0x17), EIntr (ps2sdk)
283878 EnableDmac DIntr, _EnableDmac (syscall 0x16), EIntr (ps2sdk)
2838E0 iEnableIntc calls _iEnableIntc (syscall -0x1A) (ps2sdk)
283900 iDisableIntc calls _iDisableIntc (syscall -0x1B) (ps2sdk)
283920 iEnableDmac calls _iEnableDmac (syscall -0x1C) (ps2sdk)
283940 iDisableDmac calls _iDisableDmac (syscall -0x1D) (ps2sdk)
283B10 iWakeupThread inline _iGetThreadId (syscall -0x2F) then _iWakeupThread: the SCE workaround ps2sdk's syscallnr.h describes
283C28 iSuspendThread inline _iGetThreadId (syscall -0x2F) then _iSuspendThread (ps2sdk)
283CC0 sceDeci2Open Deci2Call(1, ...) (ps2sdk deci2.c)
283D08 sceDeci2Close Deci2Call(2, ...) (ps2sdk deci2.c)
283D30 sceDeci2ReqSend Deci2Call(3, ...) (ps2sdk deci2.c)
283D60 sceDeci2Poll Deci2Call(4, ...) (ps2sdk deci2.c)
283D88 sceDeci2ExRecv Deci2Call(-5, ...) (ps2sdk deci2.c)
283DC0 sceDeci2ExSend Deci2Call(-6, ...) (ps2sdk deci2.c)
283DF8 sceDeci2ExReqSend Deci2Call(-7, ...) (ps2sdk deci2.c)
283E28 sceDeci2ExLock Deci2Call(-8, ...) (ps2sdk deci2.c)
283E50 sceDeci2ExUnLock Deci2Call(-9, ...) (ps2sdk deci2.c)
283E78 kputs Deci2Call(0x10, ...) (ps2sdk deci2.c)
28B9A0 DIntr reads Status, di loop, returns the old interrupt state; called around kernel-state updates (ps2sdk)
28B9E8 EIntr ei, returns the old state (ps2sdk)
28BC28 _InitSys called by crt0 between SetupHeap and FlushCache(0); runs the kernel-patch and thread init (ps2sdk crt0/initsys)
28BF58 ExecPS2 restores the kernel then calls _ExecPS2 (syscall 7) (ps2sdk)
28BFC8 LoadExecPS2 restores the kernel then tail-calls _LoadExecPS2 (syscall 6) (ps2sdk)
28C010 Exit restores the kernel then tail-calls KExit (syscall 4); crt0's _exit jumps here (ps2sdk)
28C038 ExecOSD restores the kernel then tail-calls _ExecOSD (syscall 0x7B) (ps2sdk)
# libkernl: newlib system-call glue, named by their newlib reentrant callers (reent/*.c)
283228 _write called by _write_r; TTY output through DECI2
2832A8 _read called by _read_r
283348 _close called by _close_r
283358 _lseek called by _lseek_r
283360 _sbrk called by _sbrk_r; uses EndOfHeap (syscall 0x3E) and __errno
283418 _fstat called by _fstat_r
283430 _getpid called by _getpid_r
283438 _kill called by _kill_r; exits through Exit
# libkernl: SIF commands (ps2sdk ee/kernel/src/sifcmd.c)
284D60 set_sreg static SIF system-command handler: sregs[pkt->index] = pkt->value (ps2sdk sifcmd.c)
284D80 change_addr static SIF system-command handler: stores the IOP buffer address from the packet (ps2sdk sifcmd.c)
284D90 sceSifGetSreg returns sregs[n] from the table at 0x47FE80 (ps2sdk)
284DA8 sceSifSetSreg stores sregs[n] in the table at 0x47FE80 (ps2sdk)
284DD8 sceSifInitCmd FlushCache, sceSifSetDChain, AddDmacHandler, EnableDmac, sceSifSetReg; registers handlers 0x80000001/2 (ps2sdk)
285058 sceSifExitCmd DisableDmac and RemoveDmacHandler (ps2sdk)
2850C0 sceSifAddCmdHandler libcdvd registers CID 0x80000012 through it (0x28C7E8) (ps2sdk)
2850F0 sceSifRemoveCmdHandler libcdvd removes CID 0x80000012 through it (0x28C670) (ps2sdk)
285118 _SifSendCmd sceSifWriteBackDCache twice, then isceSifSetDma or sceSifSetDma (ps2sdk)
285250 sceSifSendCmd wrapper of _SifSendCmd, mode 0 (ps2sdk)
285290 isceSifSendCmd wrapper of _SifSendCmd, interrupt mode; used by the RPC handlers (ps2sdk)
2852D0 _SifCmdIntHandler SIF0 DMA handler: isceSifSetDChain, dispatch, EIntr (ps2sdk)
2853F8 sceSifWriteBackDCache data-cache writeback by address (cache 0x18) (ps2sdk kernel.S)
# libkernl: SIF RPC (ps2sdk ee/kernel/src/sifrpc.c)
2854A8 sceSifInitRpc sceSifInitCmd, then registers handlers for 0x80000008/9/A/C (ps2sdk)
285648 sceSifExitRpc calls sceSifExitCmd (ps2sdk)
285670 _rpc_get_packet DIntr/EIntr around the free-packet search (ps2sdk)
285BE8 sceSifBindRpc sends 0x80000009 (bind); every library binds its server id through it (ps2sdk)
285DB8 sceSifCallRpc sends 0x8000000A (call); 90 callers in the libraries (ps2sdk)
285990 sceSifGetOtherData sends 0x8000000C (rdata) (ps2sdk)
285FA8 sceSifCheckStatRpc 16 instructions reading the client's busy state; libcdvd and libmc poll it (ps2sdk)
286278 sceSifGetNextRequest called by sceSifRpcLoop; DIntr/EIntr (ps2sdk)
2862D0 sceSifExecRequest called by sceSifRpcLoop; replies with 0x80000008 or a SIF DMA (ps2sdk)
286498 sceSifRpcLoop sceSifGetNextRequest, sceSifExecRequest, SleepThread (ps2sdk)
# libkernl: file I/O over RPC server 0x80000001 (ps2sdk fileio.c; FIO_F_* numbers from fileio-common.h)
286DC8 fioExit clears the fileio client's server word and the init flag (ps2sdk fioExit clears the client)
286B30 fioInit binds 0x80000001 and sends function 0xFF; every fio call goes through it (ps2sdk)
286E00 fioOpen RPC function 0 (FIO_F_OPEN); the ROMVER reader at 0x2794F0 opens, reads and closes through the family
287088 fioClose RPC function 1 (FIO_F_CLOSE)
287440 fioRead RPC function 2 (FIO_F_READ)
2876A0 fioWrite RPC function 3 (FIO_F_WRITE)
287208 fioLseek RPC function 4 (FIO_F_LSEEK)
287960 fioIoctl RPC function 5 (FIO_F_IOCTL)
288060 fioRemove path helper 0x287EB8 with function 6 (FIO_F_REMOVE)
288080 fioMkdir RPC function 7 (FIO_F_MKDIR)
288230 fioRmdir path helper 0x287EB8 with function 8 (FIO_F_RMDIR)
288600 fioDopen path helper 0x287EB8 with function 9 (FIO_F_DOPEN)
2886C8 fioDclose RPC function 0xA (FIO_F_DCLOSE)
288830 fioDread RPC function 0xB (FIO_F_DREAD)
288988 fioGetstat RPC function 0xC (FIO_F_GETSTAT)
288B28 fioChstat RPC function 0xD (FIO_F_CHSTAT)
288250 fioFormat RPC function 0xE (FIO_F_FORMAT)
# libkernl: IOP heap over RPC server 0x80000003 (ps2sdk iopheap.c)
289BB8 SifInitIopHeap binds 0x80000003 (ps2sdk)
289C40 SifAllocIopHeap RPC function 1 (ps2sdk)
289D30 SifFreeIopHeap RPC function 2 (ps2sdk)
289DC8 SifLoadIopHeap RPC function 3 (ps2sdk)
# libkernl: module loading over RPC server 0x80000006 (ps2sdk loadfile.c; LF_F_* from loadfile-common.h)
28A108 SifLoadFileInit binds 0x80000006 and sends LF_F_GET_VERSION (0xFF) (ps2sdk)
28A298 SifLoadFileExit clears the loadfile client's server word and the init flag (ps2sdk)
28A2D0 _SifLoadModuleBuffer LF_F_MOD_BUF_LOAD (6) (ps2sdk)
28A4D8 SifStopModule LF_F_MOD_STOP (7) (ps2sdk)
28A6E0 SifUnloadModule LF_F_MOD_UNLOAD (8) (ps2sdk)
28A770 SifSearchModuleByName LF_F_SEARCH_MOD_BY_NAME (9) (ps2sdk)
28A810 SifSearchModuleByAddress LF_F_SEARCH_MOD_BY_ADDRESS (0xA) (ps2sdk)
28A8A0 SifLoadModuleBuffer _SifLoadModuleBuffer with a local result (ps2sdk)
28A8C0 SifLoadStartModuleBuffer _SifLoadModuleBuffer passing the caller's result (ps2sdk)
28A8E0 _SifLoadModule the function number comes from its two wrappers (ps2sdk)
28AB08 SifLoadModule _SifLoadModule with a local result (ps2sdk)
28AB28 SifLoadStartModule _SifLoadModule passing the caller's result (ps2sdk)
28AB48 _SifLoadElfPart the function number comes from its wrappers (ps2sdk)
28AC50 SifLoadElfPart wrapper of _SifLoadElfPart (ps2sdk)
28AC70 SifLoadElf _SifLoadElfPart with section "all" (ps2sdk)
28AC98 SifIopGetVal LF_F_GET_ADDR (3) (ps2sdk)
28AD88 SifIopSetVal LF_F_SET_ADDR (2) (ps2sdk)
# libkernl: IOP control (ps2sdk iopcontrol.c)
28AE68 SifIopReset sends the reset command 0x80000003 after sceSifStopDma, using sceSifSetReg/GetReg (ps2sdk)
28AFA8 SifIopIsAlive reads a SIF register (sceSifGetReg) (ps2sdk)
28AFD0 SifIopSync reads a SIF register; the game polls it after a reboot (ps2sdk)
28B008 SifIopReboot builds "rom0:UDNL " + argument ("too long parameter"), calls SifIopReset (ps2sdk)
# libcdvd (ps2sdk ee/rpc/cdvd, which keeps Sony's sceCd names; server ids and command numbers match)
28C5B8 _CdSemaInit four CreateSema calls; every bind function runs it first (ps2sdk libcdvd.c)
28C860 sceCdLayerSearchFile binds 0x80000597 (CD_SERVER_SEARCHFILE); "Libcdvd bind err CdSearchFile"; takes a layer argument (ps2sdk)
28CB78 sceCdSearchFile calls sceCdLayerSearchFile with layer 0 (ps2sdk)
28CB98 _CdCheckNCmd binds 0x80000595 (CD_SERVER_NCMD); "Ncmd fail sema", "Libcdvd bind err N CMD" (ps2sdk ncmd.c)
28CD08 sceCdNCmdDiskReady N command 0xE (CD_NCMD_DISKREADY) (ps2sdk ncmd.c)
28CDA0 sceCdSync "N cmd wait"; polls sceSifCheckStatRpc (ps2sdk)
28CE40 _CdSyncS "S cmd wait"; polls sceSifCheckStatRpc (ps2sdk)
28CEB0 _CdCheckSCmd binds 0x80000593 (CD_SERVER_SCMD); "Scmd fail sema", "Libcdvd bind err S cmd" (ps2sdk scmd.c)
28D0D0 sceCdInit binds 0x80000592 (CD_SERVER_INIT); "Libcdvd bind err %d CD_Init" (ps2sdk libcdvd.c)
28D5A8 sceCdDiskReady disk-ready RPC ("NEW DiskReady Call", server 0x8000059C); the game calls this one, not the 0x8000059A "OLD" one at 0x28D3B0
28D7B0 sceCdRead N command 1 (CD_NCMD_READ); "call cdread cmd" (ps2sdk ncmd.c)
28D990 sceCdGetError S command 4 (CD_SCMD_GETERROR) (ps2sdk scmd.c)
28DA28 sceCdMmode S command 0x22 (CD_SCMD_MMODE) (ps2sdk scmd.c)
28DE70 sceCdStream N command 9 (CD_NCMD_STREAM); "call cdreadstm" (ps2sdk ncmd.c)
28DAF8 sceCdStInit sceCdStream with stream command 5 (INIT) (ps2sdk ncmd.c)
28DB28 sceCdStStart sceCdStream with stream command 1 (START) (ps2sdk ncmd.c)
28DB60 sceCdStSeekF sceCdStream with stream command 9 (SEEKF) (ps2sdk ncmd.c)
28DB90 sceCdStSeek sceCdStream with stream command 4 (SEEK) (ps2sdk ncmd.c)
28DBC0 sceCdStStop sceCdStream with stream command 3 (STOP) (ps2sdk ncmd.c)
# libpad (ps2sdk ee/rpc/pad libpad.c, new protocol: binds 0x80000100/0x80000101; command in the RPC buffer)
28E0F0 padInit binds 0x80000100 and 0x80000101; "libpad: Module version mismatch" (ps2sdk)
28E230 padPortInit command 0x10 (PAD_RPCCMD_INIT) (ps2sdk)
28E2D0 padEnd command 0xF (PAD_RPCCMD_END_NEW) (ps2sdk)
28E350 padPortOpen command 1 (PAD_RPCCMD_OPEN_NEW); "libpad: pad port is already open" (ps2sdk)
28E538 padPortClose command 0xE (PAD_RPCCMD_CLOSE_NEW) (ps2sdk)
28E6A0 padRead DIntr, copies the port's DMA area out with memcpy, EIntr (ps2sdk)
28E808 padGetState reads the state byte (+0x70) and returns 5 (EXECCMD) for 6 (STABLE) with request 2 (BUSY), as ps2sdk does
28E8B8 padSetReqState writes the request state; the set-mode calls pass 2 (busy) after their RPC (ps2sdk)
28E920 padGetReqState reads the request byte (+0x71) padSetReqState writes (ps2sdk)
28EDD8 padSetActDirect probably: sends actuator data to the IOP by DMA (0x28DFD8) rather than by RPC; ps2sdk's equivalent
28ED20 padSetMainMode command 6 (PAD_RPCCMD_SET_MMODE_NEW) (ps2sdk)
28EE98 padSetActAlign command 8 (PAD_RPCCMD_SET_ACTALIGN_NEW) (ps2sdk)
28EF70 padGetButtonMask called by padInfoPressMode (ps2sdk)
28F028 padSetButtonInfo command 0xA (PAD_RPCCMD_SET_BTNINFO_NEW) (ps2sdk)
28F0D8 padInfoPressMode calls padGetButtonMask (ps2sdk)
28F138 padEnterPressMode calls padSetButtonInfo (ps2sdk)
28F190 padExitPressMode calls padSetButtonInfo (ps2sdk)
28F2B8 padGetPortMax command 0xC (PAD_RPCCMD_GET_PORTMAX_NEW) (ps2sdk)
28F320 padGetSlotMax command 0xD (PAD_RPCCMD_GET_SLOTMAX_NEW) (ps2sdk)
28F388 padGetModVersion command 0x12 (PAD_RPCCMD_GET_MODVER) (ps2sdk)
# libsdr (ps2sdk ee/rpc/sdr sdr_main.c, same names and order)
28F500 sceSdTransToIOP sceSifSetDma then sceSifDmaStat; second function as in ps2sdk
28F588 sceSdCallBack swaps the end-callback pointer; third as in ps2sdk
28F598 sceSdRemote variadic RPC on the client sceSdRemoteInit bound; fourth as in ps2sdk
# libmc (ps2sdk ee/rpc/memorycard libmc.c: server 0x80000400, new-protocol command numbers)
28F858 mcInit binds 0x80000400, sends 0xFE (MC_RPCCMD_INIT); "bind error libmc" (ps2sdk)
28FAA8 mcChangeThreadPriority command 0x14 (ps2sdk)
28FC28 mcOpen command 2 (ps2sdk)
28FD50 mcMkDir calls mcOpen with mode 0x40, as ps2sdk does
28FD88 mcClose command 3 (ps2sdk)
28FE40 mcSeek command 4 (ps2sdk)
28FFA8 mcRead command 5 (ps2sdk)
2900C0 mcWrite command 6 (ps2sdk)
290278 mcSync polls sceSifCheckStatRpc (ps2sdk)
2903B0 mcGetInfo command 1 (ps2sdk)
2905A0 mcGetDir command 0xD (ps2sdk)
290770 mcChdir command 0xC (ps2sdk)
2908B0 mcFormat command 0x10 (ps2sdk)
290980 mcDelete command 0xF (ps2sdk)
290A98 mcFlush command 0xA (ps2sdk)
290B50 mcSetFileInfo command 0xE (ps2sdk)
290D18 mcRename command 0xE with two name copies (ps2sdk)
290E70 mcUnformat command 0x11 (ps2sdk)
290F40 mcGetEntSpace command 0x12 (ps2sdk)
# newlib libm (archive order e_*, ef_*, k_*, kf_*, s_*, sf_*, w_*, wf_*; the w_ wrappers tail-call their __ieee754_ function)
2914D8 __ieee754_acos double; tail target of acos
291C00 __ieee754_asin double; tail target of asin
292258 __ieee754_atan2 double; tail target of atan2
292678 __ieee754_pow double; tail target of pow, calls fabs, tail-calls __ieee754_sqrt
2935D0 __ieee754_rem_pio2 called by sin and cos
293B88 __ieee754_sqrt tail target of sqrt
293EA8 __ieee754_acosf tail target of acosf; calls __ieee754_sqrtf twice
2942E8 __ieee754_asinf tail target of asinf; calls fabsf and __ieee754_sqrtf
2946A0 __ieee754_atan2f tail target of atan2f; calls fabsf and atanf
294888 __ieee754_fmodf tail target of fmodf; integer-only body
294A58 __ieee754_rem_pio2f called by sinf, cosf, tanf; calls fabsf and __kernel_rem_pio2f
294E20 __ieee754_sqrtf tail target of sqrtf
294EF8 __kernel_cos called by sin and cos
2951D0 __kernel_rem_pio2 between __kernel_cos and __kernel_sin; uses litodp/dptoli
295D20 __kernel_sin called by sin and cos
295F58 __kernel_cosf called by sinf and cosf
2960C8 __kernel_rem_pio2f called by __ieee754_rem_pio2f; calls floorf and scalbnf
296970 __kernel_sinf called by sinf and cosf
296A98 __kernel_tanf called by tanf; calls fabsf
296D40 ceil double, same shape as floor
296F50 copysign called by scalbn
296F98 cos calls __ieee754_rem_pio2, __kernel_cos, __kernel_sin
2970F8 floor double, same shape as ceil
297310 isinf called by _vfprintf_r; between floor and isnan
297358 isnan called by _vfprintf_r
297398 scalbn calls copysign
297580 sin calls __ieee754_rem_pio2, __kernel_sin, __kernel_cos
2976B8 atanf calls fabsf; called by __ieee754_atan2f
297958 ceilf same shape as floorf
297A48 copysignf called by scalbnf
297A88 cosf calls __kernel_cosf, __ieee754_rem_pio2f, __kernel_sinf
297B60 fabsf called by the float functions
297B88 floorf called by __kernel_rem_pio2f
297C78 scalbnf called by __kernel_rem_pio2f; calls copysignf
297D40 sinf calls __kernel_sinf, __ieee754_rem_pio2f, __kernel_cosf
297E28 tanf calls __kernel_tanf and __ieee754_rem_pio2f
297EA0 acos wrapper, tail-calls __ieee754_acos
297EB8 asin wrapper, tail-calls __ieee754_asin
297ED0 atan2 wrapper, tail-calls __ieee754_atan2
297F00 sqrt wrapper, tail-calls __ieee754_sqrt
297F18 acosf wrapper, tail-calls __ieee754_acosf
297F30 asinf wrapper, tail-calls __ieee754_asinf
297F48 atan2f wrapper, tail-calls __ieee754_atan2f
297F60 fmodf wrapper, tail-calls __ieee754_fmodf
297F78 sqrtf wrapper, tail-calls __ieee754_sqrtf
# newlib libc (archive order: abort, atof, atoi, ..., wsetup)
297FA8 atof tail-calls strtod
297FC0 atoi calls strtol
297FE8 atol tail-calls strtol
298008 bsearch binary search through a compare callback (jalr)
298140 _calloc_r calls _malloc_r and memset; called by calloc
2981F8 _close_r calls _close
298250 quorem static in dtoa.c; calls __mcmp; precedes _dtoa_r
298480 _dtoa_r "Infinity"/"NaN"; uses _Balloc, __d2b; called by cvt
2996E8 __env_lock empty, called around _findenv_r (envlock.c)
2996F0 __env_unlock empty, called around _findenv_r
2996F8 __errno returns _impure_ptr (errno is its first field)
299708 exit crt0 jumps here after main; ends in _exit
2997B8 fflush __sinit check; fflush(NULL) tail-calls _fwalk
2998D0 std static in findfp.c; called three times by __sinit
299930 __sfmoreglue _malloc_r and memset (findfp.c)
2999A8 __sfp calls __sinit and __sfmoreglue (findfp.c)
299AA0 _cleanup_r tail-calls _fwalk (findfp.c)
299AC0 _cleanup tail-calls _cleanup_r (findfp.c)
299AE0 __sinit calls std three times (findfp.c)
299B70 fiprintf calls vfiprintf
299D40 _free_r called by free inside __malloc_lock; calls _malloc_trim_r
29A038 _malloc_trim_r three _sbrk_r calls (query, shrink, query), as malloc_trim does
29A1A8 _fstat_r calls _fstat
29A208 __sfvwrite calls __swsetup, memmove, memchr, fflush (fvwrite.c)
29A5E8 _fwalk loops over the FILE list through a callback (fwalk.c)
29A680 _findenv tail-calls _findenv_r (getenv.c)
29A6A8 getenv calls _findenv_r with a local offset (getenv.c)
29A6D0 _findenv_r __env_lock, strncmp, __env_unlock (getenv_r.c)
29A818 _getenv_r calls _findenv_r (getenv_r.c)
29A838 index tail-calls strchr (index.c)
29A850 _setlocale_r compares with "C" and "" (locale.c)
29A8E0 _localeconv_r returns the lconv block (locale.c)
29A8F0 setlocale tail-calls _setlocale_r with _impure_ptr (locale.c)
29A918 localeconv tail-calls _localeconv_r (locale.c)
29A938 _lseek_r calls _lseek
29A998 __smakebuf calls _fstat_r and _malloc_r (makebuf.c)
29AAF0 malloc_update_mallinfo static, called by _mallinfo_r
29AB88 _mallinfo_r lock, malloc_update_mallinfo, unlock
29AD18 malloc_extend_top static in mallocr.c; two _sbrk_r calls and _free_r
29AF70 _malloc_r called by malloc, calloc and the stdio buffers; calls malloc_extend_top
29B698 _mallopt_r mallopt tail-calls it (mstats.c order)
29B768 _malloc_stats_r "max system bytes = %10u" (mstats.c)
29B860 _mbtowc_r called by both printf formatters while scanning the format (mbtowc_r.c)
29B894 memchr called by __sfvwrite and _vfiprintf_r
29BAB8 memmove called by __sfvwrite; between memcpy and memset
29BC80 __malloc_lock WaitSema on the heap lock (Sony's threaded mlock.c)
29BD00 __malloc_unlock tail-calls SignalSema (mlock.c)
29BD50 _Balloc mprec.c, first; calls _calloc_r
29BDF8 _Bfree mprec.c
29BE28 __multadd mprec.c; _Balloc, memcpy, _Bfree
29BF30 __s2b mprec.c
29C060 __hi0bits mprec.c
29C0E0 __lo0bits mprec.c
29C1A0 __i2b mprec.c
29C1D8 __multiply mprec.c
29C3E8 __pow5mult mprec.c
29C4E8 __lshift mprec.c
29C640 __mcmp mprec.c
29C6A8 __mdiff mprec.c
29C838 __ulp mprec.c
29C908 __b2d mprec.c
29CAA0 __d2b mprec.c
29CC28 __ratio mprec.c; __b2d twice, dpdiv
29CCF8 _mprec_log10 mprec.c, last; dpmul loop
29CD68 mallinfo calls _mallinfo_r (mstats.c)
29CD98 malloc_stats tail-calls _malloc_stats_r (mstats.c)
29CDB8 mallopt tail-calls _mallopt_r (mstats.c)
29CDE0 _mstats_r "Memory allocation statistics %s" (mstats.c)
29CE18 mstats tail-calls _mstats_r (mstats.c)
29CE38 _printf_r calls _vfprintf_r (printf.c)
29CE98 printf calls vfprintf (printf.c)
29CF08 qsort recursive, compare callback (qsort.c)
29D8F8 srand stores the seed at _impure_ptr+0xA8 (rand.c)
29D910 rand 64-bit LCG 0x5851F42D4C957F2D on the seed (rand.c)
29D978 _read_r calls _read
29D9D8 realloc lock, _realloc_r, unlock
29DA40 _realloc_r _malloc_r, memcpy, _free_r
29DFE0 lflush static in refill.c; tail-calls fflush
29E018 __srefill __sinit, __smakebuf, _fwalk(lflush) (refill.c)
29E198 _sbrk_r calls _sbrk
29E1F0 _init_signal_r allocates the handler table (signal.c, first)
29E260 _signal_r signal.c
29E2E0 _raise_r signal.c; _getpid_r and _kill_r
29E3B8 __sigtramp_r signal.c
29E450 raise signal.c; abort calls it
29E470 signal signal.c
29E498 _init_signal signal.c
29E4B8 __sigtramp signal.c
29E4D8 _kill_r calls _kill (signalr.c)
29E538 _getpid_r tail-calls _getpid (signalr.c)
29E550 _sprintf_r calls vfprintf on a string FILE (sprintf.c)
29E668 eofread static in sscanf.c: returns 0
29E670 sscanf strlen then __svfscanf (sscanf.c)
29E718 __sread calls _read_r (stdio.c)
29E780 __swrite _lseek_r then _write_r (stdio.c)
29E800 __sseek calls _lseek_r (stdio.c)
29E868 __sclose tail-calls _close_r (stdio.c)
29E888 strcasecmp before strcat; lower-cases through the ctype table
29E960 strcat finds the end, then strcpy
29EA8C strchr index tail-calls it
29EC1C strcmp most-called compare
29EFB0 strlwr lower-cases in place through the ctype table
29F000 strncasecmp same shape as strcasecmp with a count
29F0D8 strncat between strncasecmp and strncmp
29F288 strncmp used by _findenv_r
29F440 strncpy libmc copies names with it
29F600 strrchr keeps the last match
29F650 strstr substring search
29F6D8 _strtod_r strtod tail-calls it (strtod.c)
2A0618 strtodf strtod then dptofp (strtod.c)
2A0640 _strtol_r strtol tail-calls it; __umoddi3/__udivdi3 (strtol.c)
2A0878 strtol atoi calls it (strtol.c)
2A08A8 _strtoul_r strtoul tail-calls it (strtoul.c)
2A0AD8 strtoul strtoul.c
2A0B08 toupper subtracts 0x20 when the ctype table marks lower case
2A0B28 __submore static in ungetc.c; _malloc_r, _realloc_r, memcpy
2A0C10 ungetc calls __sinit and __submore (ungetc.c)
2A0E98 vfiprintf __sinit, tail-calls _vfiprintf_r (vfiprintf.c)
2A0F10 _vfiprintf_r integer-only formatter, "bug in vfprintf: bad base" (vfiprintf.c)
2A1C08 vfprintf __sinit, tail-calls _vfprintf_r (vfprintf.c)
2A1C80 _vfprintf_r the full formatter: "Inf", "NaN", isinf, isnan, cvt (vfprintf.c)
2A32E0 cvt static in vfprintf.c: calls _dtoa_r
2A34A0 exponent static in vfprintf.c
2A3580 __svfscanf called by sscanf; __srefill, sccl (vfscanf.c)
2A4210 sccl static in vfscanf.c, called only by __svfscanf
2A4310 vprintf tail-calls vfprintf on stdout (vprintf.c)
2A4338 vsnprintf string FILE of size n-1 (n = 0 allowed), vfprintf, terminates (vsnprintf.c)
2A43A8 _vsnprintf_r follows vsnprintf in vsnprintf.c
2A4410 vsprintf string FILE of size INT_MAX, vfprintf, terminates (vsprintf.c)
2A4468 _vsprintf_r follows vsprintf in vsprintf.c
2A44C0 _write_r calls _write (writer.c)
2A4520 __swsetup __sinit, _free_r, __smakebuf (wsetup.c)
# libgcc (Sony ee-gcc): libgcc2 DImode routines; fp-bit with the GOFAST names MWCC calls
2A4630 __muldi3 64-bit multiply; dpmul calls it four times
2A46A8 __divdi3 libgcc2 order: __muldi3, __divdi3, __moddi3, __udivdi3, __umoddi3
2A4D40 __moddi3 libgcc2 order
2A53D0 __udivdi3 libgcc2 order
2A5EB8 __floatdidf litodp of the high word times 65536.0 twice, plus the low word
2A5F60 __floatdisf as __floatdidf, then dptofp
2A6048 __fixunsdfdi dpcmp, dpmul, dptoul, __floatdidf (libgcc2.c)
2A6160 __fixdfdi negates through dpsub and calls __fixunsdfdi
2A61D8 __fixunssfdi fptodp first, then as __fixunsdfdi
2A6300 __fixsfdi tail-calls __fixunssfdi
2A6348 __pack_f fp-bit, single precision; called by __make_fp
2A6418 __unpack_f fp-bit, single precision; called by fptodp and fptoui
2A6478 __make_fp packs a float from parts; called by dptofp
2A64E8 fptoui fp-bit float_to_usi: 0 for zero or negative, ~0 on overflow
2A6568 __pack_d fp-bit, double precision
2A6680 __unpack_d fp-bit, double precision; called twice by each dp operation
2A6730 _fpadd_parts fp-bit; called by dpadd and dpsub
2A6E78 __fpcmp_parts_d fp-bit; called by dpcmp
2A6F98 dpcmp fp-bit compare (GOFAST name); __unpack_d twice, __fpcmp_parts_d
2A7140 __make_dp packs a double from parts; called by fptodp
"""

STRING_NAME = re.compile(r"^(sce[A-Z]\w+|_[a-z]\w+)(?:\(\))?(?=:| call| RPC| is not|\(\):)")


def load_starts():
    starts = set()
    for p in (ROOT / "asm").rglob("*.s"):
        for m in GLABEL.finditer(p.read_text(errors="replace")):
            starts.add(int(m.group(2), 16))
    if not starts:
        sys.exit("no function starts: run the split first (asm/ is empty)")
    return sorted(starts)


def existing_symbols():
    names, addrs = {}, {}
    for line in SYMS.read_text().splitlines():
        m = re.match(r"\s*(\S+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", line)
        if m:
            names[m.group(1)] = int(m.group(2), 16)
            addrs[int(m.group(2), 16)] = m.group(1)
    return names, addrs


class Image:
    def __init__(self):
        self.data = ORIG.read_bytes()

    def word(self, a):
        return struct.unpack_from("<I", self.data, a - BASE + FOFF)[0]

    def cstr(self, a):
        o = a - BASE + FOFF
        if not 0 <= o < len(self.data):
            return None
        s = self.data[o:self.data.find(b"\0", o)]
        if len(s) >= 3 and all(32 <= c < 127 or c in (9, 10) for c in s):
            return s.decode()
        return None


def ins_at(img, a):
    return rabbitizer.Instruction(img.word(a), vram=a, category=rabbitizer.InstrCategory.R5900)


def library_of(a):
    for lo, hi, name in LIBRARIES:
        if lo <= a < hi:
            return name
    return "?"


def find_syscall_stubs(img, funcs):
    """[(addr, number)] for 16-byte stubs: li $v1, N; syscall; jr $ra; nop."""
    out = []
    for a, size in funcs:
        if size != 0x10:
            continue
        w = [img.word(a + 4 * i) for i in range(4)]
        if w[0] >> 16 == 0x2403 and w[1] == 0x0000000C and w[2] == 0x03E00008 and w[3] == 0:
            n = w[0] & 0xFFFF
            out.append((a, n - 0x10000 if n & 0x8000 else n))
    return out


def string_refs(img, a, size):
    """Strings a function builds with lui/addiu pairs."""
    regs, out = {}, []
    for x in range(a, a + size, 4):
        ins = ins_at(img, x)
        n = ins.getOpcodeName()
        if n == "lui":
            regs[ins.rt.name] = ins.getProcessedImmediate() << 16
        elif n in ("addiu", "daddiu") and regs.get(ins.rs.name) is not None:
            v = (regs[ins.rs.name] + ins.getProcessedImmediate()) & 0xFFFFFFFF
            regs[ins.rt.name] = v
            s = img.cstr(v)
            if s:
                out.append(s)
        else:
            if ins.modifiesRt():
                regs[ins.rt.name] = None
            if ins.modifiesRd():
                regs[ins.rd.name] = None
    return out


def build(img, starts):
    funcs = []
    for i, a in enumerate(starts):
        if SDK_START <= a < SDK_END:
            end = min(starts[i + 1] if i + 1 < len(starts) else SDK_END, SDK_END)
            funcs.append((a, end - a))
    size_of = dict(funcs)
    entries = {}  # addr -> (name, kind, note)

    # 1. syscall stubs
    seen = Counter()
    for a, n in find_syscall_stubs(img, funcs):
        in_table = STUB_TABLE[0] <= a < STUB_TABLE[1]
        name = PATCHED.get(n) if not in_table else None
        if name is None:
            name = SYSCALLS.get(n)
        if isinstance(name, list):
            name = name[seen[n]] if seen[n] < len(name) else None
        if name is None:
            continue
        seen[n] += 1
        entries[a] = (name, "syscall", f"syscall {n:#x}")

    # 2. names from the function's own messages
    for a, size in funcs:
        if a in entries or a in STRING_SKIP:
            continue
        names = {m.group(1) for s in string_refs(img, a, size) for m in [STRING_NAME.match(s)] if m}
        if len(names) == 1:
            name = names.pop()
            entries[a] = (name, "string", "its own message starts with its name")

    # 3. curated
    for line in CURATED.strip().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        addr, name, note = line.split(None, 2)
        a = int(addr, 16)
        if a not in size_of:
            sys.exit(f"curated {name}: {a:#x} is not a function start")
        if a in entries and entries[a][0] != name:
            sys.exit(f"curated {name} at {a:#x} conflicts with {entries[a][1]} name {entries[a][0]}")
        if a not in entries:
            entries[a] = (name, "curated", note)

    # duplicate names (a stub copied into several kernel-patch objects): keep the first plain
    count = Counter()
    for a in sorted(entries):
        name, kind, note = entries[a]
        count[name] += 1
        if count[name] > 1:
            entries[a] = (f"{name}_{a:06X}", kind, note + "; another copy of the stub")
    return funcs, size_of, entries


def call_sites(img, starts, lo, hi):
    """Targets of jal/j from [lo, hi) into the SDK block."""
    out = []
    for x in range(lo, hi, 4):
        w = img.word(x)
        if w >> 26 in (2, 3):
            t = ((x + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            if SDK_START <= t < SDK_END:
                out.append(t)
    return out


def render(entries, size_of, existing_addrs):
    lines = [
        "// Sony SDK 2.7 and newlib function names, written by tools/sdk_names.py (do not edit;",
        "// change the tool). symbol_addrs format, for merging into config/symbol_addrs.txt.",
        "// Addresses already named there are left out. Evidence per section and, for the",
        "// curated names, on the comment line above each name.",
    ]
    titles = {
        "syscall": "libkernl syscall stubs: number -> name (ps2sdk syscallnr.h, PCSX2 for RFU numbers)",
        "string": "named by their own diagnostic strings",
        "curated": "assigned by call structure, RPC ids and numbers, archive order (evidence above each)",
    }
    for kind in ("syscall", "string", "curated"):
        lines += ["", f"// == {titles[kind]}"]
        last_lib = None
        for a in sorted(entries):
            name, k, note = entries[a]
            if k != kind or a in existing_addrs:
                continue
            lib = library_of(a)
            if lib != last_lib:
                lines.append(f"// {lib}")
                last_lib = lib
            if kind == "curated":
                lines.append(f"// {note}")
            elif kind == "syscall":
                pass
            lines.append(f"{name} = 0x{a:08X}; // type:func size:0x{size_of[a]:X}")
    return "\n".join(lines) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true", help="fail if the output file is out of date")
    args = ap.parse_args()

    img = Image()
    starts = load_starts()
    funcs, size_of, entries = build(img, starts)
    existing_names, existing_addrs = existing_symbols()
    clash = [(entries[a][0], a) for a in entries
             if entries[a][0] in existing_names and existing_names[entries[a][0]] != a]
    if clash:
        sys.exit(f"names already used elsewhere in symbol_addrs.txt: {clash}")
    text = render(entries, size_of, existing_addrs)
    if args.check:
        if not OUT.exists() or OUT.read_text() != text:
            sys.exit("config/sdk_names.txt is out of date: run python tools/sdk_names.py")
    else:
        OUT.write_text(text, newline="\n")

    # counts
    named = {a for a in entries if a not in existing_addrs} | {a for a in existing_addrs if SDK_START <= a < SDK_END}
    per = defaultdict(Counter)
    for a, _ in funcs:
        lib = library_of(a)
        per[lib]["functions"] += 1
        if a in existing_addrs:
            per[lib]["symbol_addrs"] += 1
        elif a in entries:
            per[lib][entries[a][1]] += 1
    print(f"{'library':<12} {'range':<17} {'funcs':>5} {'syscall':>7} {'string':>6} {'curated':>7} {'before':>6} {'named':>5}")
    tot = Counter()
    for lo, hi, lib in LIBRARIES:
        c = per[lib]
        n = c["syscall"] + c["string"] + c["curated"] + c["symbol_addrs"]
        tot.update(c)
        print(f"{lib:<12} {lo:06X}-{hi:06X}  {c['functions']:>5} {c['syscall']:>7} {c['string']:>6} {c['curated']:>7} {c['symbol_addrs']:>6} {n:>5}")
    n = tot["syscall"] + tot["string"] + tot["curated"] + tot["symbol_addrs"]
    print(f"{'total':<12} {'':<17} {tot['functions']:>5} {tot['syscall']:>7} {tot['string']:>6} {tot['curated']:>7} {tot['symbol_addrs']:>6} {n:>5}")
    for label, lo, hi in (("game code", GAME_START, GAME_END), ("Alchemy", 0x1027F0, 0x262280)):
        sites = call_sites(img, starts, lo, hi)
        hit = sum(1 for t in sites if t in named)
        tgts = set(sites)
        print(f"{label}: {hit}/{len(sites)} call sites into the SDK block land on a named function "
              f"({100 * hit / max(1, len(sites)):.1f}%); {len(tgts & named)}/{len(tgts)} distinct targets")
    print(f"{'checked' if args.check else 'wrote'} {OUT.relative_to(ROOT)}: {len([a for a in entries if a not in existing_addrs])} names")


if __name__ == "__main__":
    main()
