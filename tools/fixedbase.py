"""Run a Windows program with image relocation forced off, so it loads at the same base
every run (lane flake3).

This machine's system mitigation setting forces relocation of every image
(ForceRelocateImages), so mwccps2.exe loads at a random base each run. Two of the
reconstructed 2.3 build's patches (`pcrel`, `lc`) read bytes whose value depends on that
base, and from a base of about 0xED0000 up the compiler writes a second object (lane flake2,
docs/toolchain.md section 4). A child created with PROC_THREAD_ATTRIBUTE_MITIGATION_POLICY =
PROCESS_CREATION_MITIGATION_POLICY_FORCE_RELOCATE_IMAGES_ALWAYS_OFF does not take the system
setting and loads at one low base every run. Python's subprocess cannot pass that attribute,
so run() calls CreateProcessW itself, with STARTUPINFOEX and these attributes:

- the mitigation policy (0x20000);
- a handle list, so the child inherits only its own stdin, stdout and stderr, as subprocess
  does (a parallel build's other pipes stay closed to it).

The child is put in a job object with kill-on-close before it starts, so it ends with this
process. Its stdout and stderr are read through pipes. run() returns a
subprocess.CompletedProcess; it raises OSError when the process cannot be created this way
(the caller then runs the program the usual way).

    python tools/fixedbase.py EXE ARGS...   (runs one program, passes its output and exit code)
"""
import ctypes
import ctypes.wintypes as w
import msvcrt
import os
import subprocess
import sys
import threading

FORCE_RELOCATE_IMAGES_ALWAYS_OFF = 0x20000  # PROCESS_CREATION_MITIGATION_POLICY_...
PROC_THREAD_ATTRIBUTE_HANDLE_LIST = 0x20002
PROC_THREAD_ATTRIBUTE_MITIGATION_POLICY = 0x20007
EXTENDED_STARTUPINFO_PRESENT = 0x80000
CREATE_UNICODE_ENVIRONMENT = 0x400
CREATE_SUSPENDED = 0x4
CREATE_NO_WINDOW = 0x08000000
STARTF_USESTDHANDLES = 0x100
JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE = 0x2000
JobObjectExtendedLimitInformation = 9
INFINITE = 0xFFFFFFFF

k32 = ctypes.WinDLL("kernel32", use_last_error=True)
k32.InitializeProcThreadAttributeList.argtypes = [ctypes.c_void_p, w.DWORD, w.DWORD,
                                                  ctypes.POINTER(ctypes.c_size_t)]
k32.UpdateProcThreadAttribute.argtypes = [ctypes.c_void_p, w.DWORD, ctypes.c_size_t,
                                          ctypes.c_void_p, ctypes.c_size_t, ctypes.c_void_p,
                                          ctypes.c_void_p]
k32.DeleteProcThreadAttributeList.argtypes = [ctypes.c_void_p]
k32.CreateProcessW.argtypes = [w.LPCWSTR, w.LPWSTR, ctypes.c_void_p, ctypes.c_void_p, w.BOOL,
                               w.DWORD, ctypes.c_void_p, w.LPCWSTR, ctypes.c_void_p,
                               ctypes.c_void_p]
k32.CreateJobObjectW.restype = w.HANDLE
k32.CreateJobObjectW.argtypes = [ctypes.c_void_p, w.LPCWSTR]
k32.SetInformationJobObject.argtypes = [w.HANDLE, ctypes.c_int, ctypes.c_void_p, w.DWORD]
k32.AssignProcessToJobObject.argtypes = [w.HANDLE, w.HANDLE]
k32.ResumeThread.argtypes = [w.HANDLE]
k32.TerminateProcess.argtypes = [w.HANDLE, w.UINT]
k32.WaitForSingleObject.argtypes = [w.HANDLE, w.DWORD]
k32.GetExitCodeProcess.argtypes = [w.HANDLE, ctypes.POINTER(w.DWORD)]
k32.CloseHandle.argtypes = [w.HANDLE]


class STARTUPINFOW(ctypes.Structure):
    _fields_ = [("cb", w.DWORD), ("lpReserved", w.LPWSTR), ("lpDesktop", w.LPWSTR),
                ("lpTitle", w.LPWSTR), ("dwX", w.DWORD), ("dwY", w.DWORD), ("dwXSize", w.DWORD),
                ("dwYSize", w.DWORD), ("dwXCountChars", w.DWORD), ("dwYCountChars", w.DWORD),
                ("dwFillAttribute", w.DWORD), ("dwFlags", w.DWORD), ("wShowWindow", w.WORD),
                ("cbReserved2", w.WORD), ("lpReserved2", ctypes.c_void_p),
                ("hStdInput", w.HANDLE), ("hStdOutput", w.HANDLE), ("hStdError", w.HANDLE)]


class STARTUPINFOEXW(ctypes.Structure):
    _fields_ = [("StartupInfo", STARTUPINFOW), ("lpAttributeList", ctypes.c_void_p)]


class PROCESS_INFORMATION(ctypes.Structure):
    _fields_ = [("hProcess", w.HANDLE), ("hThread", w.HANDLE), ("dwProcessId", w.DWORD),
                ("dwThreadId", w.DWORD)]


class IO_COUNTERS(ctypes.Structure):
    _fields_ = [(n, ctypes.c_ulonglong) for n in ("ReadOperationCount", "WriteOperationCount",
                                                 "OtherOperationCount", "ReadTransferCount",
                                                 "WriteTransferCount", "OtherTransferCount")]


class JOBOBJECT_BASIC_LIMIT_INFORMATION(ctypes.Structure):
    _fields_ = [("PerProcessUserTimeLimit", ctypes.c_longlong),
                ("PerJobUserTimeLimit", ctypes.c_longlong), ("LimitFlags", w.DWORD),
                ("MinimumWorkingSetSize", ctypes.c_size_t),
                ("MaximumWorkingSetSize", ctypes.c_size_t), ("ActiveProcessLimit", w.DWORD),
                ("Affinity", ctypes.c_size_t), ("PriorityClass", w.DWORD),
                ("SchedulingClass", w.DWORD)]


class JOBOBJECT_EXTENDED_LIMIT_INFORMATION(ctypes.Structure):
    _fields_ = [("BasicLimitInformation", JOBOBJECT_BASIC_LIMIT_INFORMATION),
                ("IoInfo", IO_COUNTERS), ("ProcessMemoryLimit", ctypes.c_size_t),
                ("JobMemoryLimit", ctypes.c_size_t), ("PeakProcessMemoryUsed", ctypes.c_size_t),
                ("PeakJobMemoryUsed", ctypes.c_size_t)]


_job = None  # one kill-on-close job for this process's children; closed when it exits


def _check(ok):
    if not ok:
        raise ctypes.WinError(ctypes.get_last_error())


def job():
    """This process's kill-on-close job object (created on first use)."""
    global _job
    if _job is None:
        h = k32.CreateJobObjectW(None, None)
        _check(h)
        info = JOBOBJECT_EXTENDED_LIMIT_INFORMATION()
        info.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE
        if not k32.SetInformationJobObject(h, JobObjectExtendedLimitInformation,
                                           ctypes.byref(info), ctypes.sizeof(info)):
            err = ctypes.WinError(ctypes.get_last_error())
            k32.CloseHandle(h)
            raise err
        _job = h
    return _job


def _env_block(env):
    if env is None:
        return None
    text = "".join(f"{k}={v}\0" for k, v in sorted(env.items(), key=lambda kv: kv[0].upper()))
    return ctypes.create_unicode_buffer(text + "\0")


def _reader(fd, chunks):
    with open(fd, "rb", closefd=True) as f:
        chunks.append(f.read())


def run(argv, cwd=None, env=None, policy=FORCE_RELOCATE_IMAGES_ALWAYS_OFF):
    """Run argv (stdin from NUL, stdout and stderr captured) created with the mitigation
    policy `policy`, wait for it and return a subprocess.CompletedProcess."""
    argv = [os.fspath(a) for a in argv]
    size = ctypes.c_size_t()
    k32.InitializeProcThreadAttributeList(None, 2, 0, ctypes.byref(size))
    attrs = ctypes.create_string_buffer(size.value)
    _check(k32.InitializeProcThreadAttributeList(attrs, 2, 0, ctypes.byref(size)))
    fds = []
    try:
        pol = ctypes.c_uint64(policy)
        _check(k32.UpdateProcThreadAttribute(attrs, 0, PROC_THREAD_ATTRIBUTE_MITIGATION_POLICY,
                                             ctypes.byref(pol), ctypes.sizeof(pol), None, None))
        null_fd = os.open(os.devnull, os.O_RDONLY)
        fds.append(null_fd)
        out_r, out_w = os.pipe()
        err_r, err_w = os.pipe()
        fds += [out_r, out_w, err_r, err_w]
        child = [msvcrt.get_osfhandle(fd) for fd in (null_fd, out_w, err_w)]
        for fd in (null_fd, out_w, err_w):
            os.set_inheritable(fd, True)
        handles = (w.HANDLE * 3)(*child)
        _check(k32.UpdateProcThreadAttribute(attrs, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
                                             handles, ctypes.sizeof(handles), None, None))
        six = STARTUPINFOEXW()
        six.StartupInfo.cb = ctypes.sizeof(six)
        six.StartupInfo.dwFlags = STARTF_USESTDHANDLES
        six.StartupInfo.hStdInput, six.StartupInfo.hStdOutput, six.StartupInfo.hStdError = child
        six.lpAttributeList = ctypes.addressof(attrs)
        pi = PROCESS_INFORMATION()
        cmd = ctypes.create_unicode_buffer(subprocess.list2cmdline(argv))
        flags = (EXTENDED_STARTUPINFO_PRESENT | CREATE_UNICODE_ENVIRONMENT | CREATE_SUSPENDED
                 | CREATE_NO_WINDOW)
        _check(k32.CreateProcessW(None, cmd, None, None, True, flags, _env_block(env),
                                  None if cwd is None else os.fspath(cwd), ctypes.byref(six),
                                  ctypes.byref(pi)))
        try:
            if not k32.AssignProcessToJobObject(job(), pi.hProcess):
                err = ctypes.WinError(ctypes.get_last_error())
                k32.TerminateProcess(pi.hProcess, 1)
                raise err
            # The child's ends are closed here so its exit ends the readers.
            for fd in (null_fd, out_w, err_w):
                os.close(fd)
                fds.remove(fd)
            out, err = [], []
            readers = [threading.Thread(target=_reader, args=(out_r, out)),
                       threading.Thread(target=_reader, args=(err_r, err))]
            fds.remove(out_r)
            fds.remove(err_r)
            for t in readers:
                t.start()
            k32.ResumeThread(pi.hThread)
            k32.WaitForSingleObject(pi.hProcess, INFINITE)
            for t in readers:
                t.join()
            rc = w.DWORD()
            _check(k32.GetExitCodeProcess(pi.hProcess, ctypes.byref(rc)))
        finally:
            k32.CloseHandle(pi.hThread)
            k32.CloseHandle(pi.hProcess)
    finally:
        for fd in fds:
            os.close(fd)
        k32.DeleteProcThreadAttributeList(attrs)
    return subprocess.CompletedProcess(argv, ctypes.c_int32(rc.value).value,
                                       out[0] if out else b"", err[0] if err else b"")


if __name__ == "__main__":
    r = run(sys.argv[1:])
    sys.stdout.buffer.write(r.stdout)
    sys.stderr.buffer.write(r.stderr)
    sys.exit(r.returncode)
