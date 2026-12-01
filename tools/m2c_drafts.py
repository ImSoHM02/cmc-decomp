#!/usr/bin/env python3
"""Write an m2c draft of every function, one file per function, grouped by unit.

    python tools/m2c_drafts.py [--out DIR] [--jobs N] [--unit NAME ...] [--timeout S]

Drafts are a starting point for matching, never matching code. The output goes to
build/tools-shared/m2c/<unit>/<function>.c (gitignored). A function m2c cannot
decompile gets <function>.txt, one line saying why, instead. summary.tsv in the same
folder lists every function with its status:

  ok        a draft without M2C_ERROR markers;
  partial   a draft with M2C_ERROR markers (usually an instruction m2c does not know);
  failed    m2c raised an error: the .txt note has the reason;
  timeout   m2c ran past --timeout seconds.

m2c (matt-kempster/m2c) is installed on first use into build/tools-shared/m2c-src/
from GitHub's tarball of a pinned commit, checked against the tarball's commit
header. It needs no packages beyond the standard library for this use.

Targets by region: Alchemy mipsee-mwcc-c++; libpng, zlib, the game and the
CodeWarrior runtime mipsee-mwcc-c; the Sony SDK mipsee-gcc-c. Each function gets the
data blocks it references that m2c can use (jump tables, strings, floats) from
asm/data/data.data.s, as .rodata. VU0 macro instructions and the EE's cvt.w.s, which
the split writes as .word, go back to their mnemonics (m2c marks them M2C_ERROR).
Registers $8-$15, which the split names $t0-$t7 (o32), are passed by number, because
m2c's mipsee target uses EABI names ($a4-$a7 for $8-$11, the 5th to 8th arguments).
Jump tables, which the split leaves in .data as raw addresses, get their entries
pointed at the function's labels. In a function without a switch table, `jr $reg`
is a tail call (through a vtable or a table of function pointers): it is drafted as
`jalr $reg` plus a return, so read such a draft's call as `return f(...)`.

With --context (build/m2c_context/context.c from tools/m2c_context.py) the drafts are typed
by the project's headers and go to build/tools-shared/m2c-typed/; a function the context makes
m2c fail on is drafted again without it (status `untyped`). --compare counts, per region, what
the context changed against the untyped drafts (paired by address).

Workers are separate processes in a job object that dies with this script.
"""
import argparse
import io
import json
import os
import queue
import re
import shutil
import subprocess
import sys
import tarfile
import threading
import time
import urllib.request
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from twins import ROOT, functions  # noqa: E402

TOOLS = ROOT / "build" / "tools-shared"
CONTEXT = ROOT / "build" / "m2c_context" / "context.c"
M2C_COMMIT = "c632946b8cfbe8fce442b522dba92dfa72f1f317"
M2C_URL = f"https://codeload.github.com/matt-kempster/m2c/tar.gz/{M2C_COMMIT}"
TARGETS = {
    "alchemy": "mipsee-mwcc-c++",
    "lib": "mipsee-mwcc-c",
    "game": "mipsee-mwcc-c",
    "cw": "mipsee-mwcc-c",
    "sdk": "mipsee-gcc-c",
}
SYM = re.compile(r"\b((?:D_|jtbl_|jpt_|flt_|dbl_|str_)[0-9A-Za-z_]+)")
WORD_HASH = re.compile(r"^(\s*/\*[^*]*\*/\s*)\.word\s+0x[0-9A-Fa-f]+\s+#\s*([^#]+?)\s*(#.*)?$")
WORD_C = re.compile(r"^(\s*/\*[^*]*\*/\s*)\.word\s+0x[0-9A-Fa-f]+\s*/\*\s*(.+?)\s*\*/\s*$")
VADDR = re.compile(r"^\s*/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\s+[0-9A-F]{8}\s*\*/")
JTBL_WORD = re.compile(r"(\.word\s+)0x([0-9A-Fa-f]{8})\b")
O32_T = re.compile(r"\$t([0-7])\b")
JR_REG =re.compile(r"^(\s*/\*[^*]*\*/\s*)jr\s+(\$(?!ra\b)\w+)\s*$")
HEADER =".set noat\n.set noreorder\n.section .text\n"


# ---------------------------------------------------------------- install


def install(m2c_dir):
    mark = m2c_dir / ".installed"
    if mark.is_file() and mark.read_text().strip() == M2C_COMMIT:
        return
    downloads = TOOLS / "downloads"
    downloads.mkdir(parents=True, exist_ok=True)
    tgz = downloads / f"m2c-{M2C_COMMIT[:12]}.tar.gz"
    if not tgz.is_file():
        print(f"downloading m2c {M2C_COMMIT[:12]}")
        with urllib.request.urlopen(M2C_URL) as r:
            data = r.read()
        tgz.write_bytes(data)
    tmp = m2c_dir.with_name(m2c_dir.name + ".tmp")
    for d in (tmp, m2c_dir):
        if d.exists():
            shutil.rmtree(d)
    tmp.mkdir(parents=True)
    with tarfile.open(tgz) as tf:
        if tf.pax_headers.get("comment") != M2C_COMMIT:
            sys.exit(f"error: {tgz} is not m2c commit {M2C_COMMIT}")
        dest = tmp.resolve()
        members = []
        for m in tf.getmembers():
            t = (dest / m.name).resolve()
            if not str(t).startswith(str(dest)) or m.issym() or m.islnk():
                sys.exit(f"error: unsafe archive member {m.name}")
            members.append(m)
        tf.extractall(tmp, members=members)
    (top,) = list(tmp.iterdir())
    top.rename(m2c_dir)
    tmp.rmdir()
    (m2c_dir / ".installed").write_text(M2C_COMMIT + "\n")


# ---------------------------------------------------------------- inputs


def data_blocks():
    """dlabel name -> (lines, rodata?) from the data section."""
    p = ROOT / "asm" / "data" / "data.data.s"
    blocks, cur, name = {}, None, None
    for line in p.read_text(errors="replace").splitlines():
        s = line.split()
        if not s:
            continue
        if s[0] == "dlabel":
            name, cur = s[1], [line]
        elif cur is not None:
            cur.append(line)
            if s[0] == "enddlabel":
                body = "\n".join(cur)
                ro = name.startswith(("jtbl_", "jpt_")) or ".asciz" in body or ".float" in body or ".double" in body
                blocks[name] = (body, ro)
                cur = None
    return blocks


def unword(line):
    m = WORD_HASH.match(line) or WORD_C.match(line)
    return f"{m.group(1)}{m.group(2)}" if m else line


def tail_calls(body):
    """Without a switch table, `jr $reg` is a tail call (a vtable or a function-pointer
    table): draft it as `jalr $reg` plus a return, which m2c reads as `return f(...)`."""
    out, pending = [], False
    for line in body:
        m = JR_REG.match(line)
        if m:
            out.append(f"{m.group(1)}jalr {m.group(2)}")
            pending = True
            continue
        out.append(line)
        if pending and VADDR.match(line):
            out += ["    jr $ra", "    nop"]
            pending = False
    return out


def gpr(line):
    # spimdisasm writes o32 names ($t0-$t7 = $8-$15); m2c's mipsee target reads EABI
    # names ($8-$11 = $a4-$a7, $t0 = $12), so give those registers by number.
    return O32_T.sub(lambda m: f"${8 + int(m.group(1))}", line)


def asm_input(f, blocks):
    body = [gpr(unword(line)) for line in f.lines]
    text = "\n".join(body)
    addrs = {}
    for i, line in enumerate(body):
        m = VADDR.match(line)
        if m:
            addrs.setdefault(int(m.group(1), 16), i)
    ro, labels = [], set()
    for sym in dict.fromkeys(SYM.findall(text)):
        b = blocks.get(sym)
        if not b or not b[1]:
            continue
        block = b[0]
        if sym.startswith(("jtbl_", "jpt_")):
            # The split leaves jump tables in .data as raw addresses: point them at labels.
            def to_label(m):
                a = int(m.group(2), 16)
                if a not in addrs:
                    return m.group(0)
                labels.add(a)
                return f"{m.group(1)}.L{a:08X}"
            n = len(labels)
            block = JTBL_WORD.sub(to_label, block)
            if len(labels) == n:
                continue  # a table of function pointers (tail-call dispatch), not a switch
        ro.append(block)
    if not labels:
        body = tail_calls(body)
    have = {ln.strip()[:-1] for ln in body if ln.strip().endswith(":")}
    for a in sorted(labels, reverse=True):
        if f".L{a:08X}" not in have:
            body.insert(addrs[a], f"  .L{a:08X}:")
    out = HEADER + "\n".join(body) + "\n"
    if ro:
        out += "\n.section .rodata\n" + "\n\n".join(ro) + "\n"
    return out


# ---------------------------------------------------------------- worker


class NamedStringIO(io.StringIO):
    name = "<stdin>"


def worker(m2c_dir):
    """Read tasks as JSON lines on stdin, answer one JSON line each on stdout."""
    sys.path.append(str(m2c_dir))
    sys.setrecursionlimit(20000)
    from m2c.main import parse_flags, run  # noqa: E402

    proto, tasks = sys.stdout, sys.stdin
    for line in tasks:
        task = json.loads(line)
        out, err = io.StringIO(), io.StringIO()
        try:
            sys.stdin = NamedStringIO(task["asm"])
            with redirect_stdout(out), redirect_stderr(err):
                ctx = ["--context", task["context"]] if task.get("context") else []
                # with a context, m2c keeps its parse in a .m2c file beside it (build output): without
                # it, every function would parse the context again (about 1.5 s each)
                cache = [] if ctx else ["--no-cache"]
                rc = run(parse_flags(["--target", task["target"], *cache, *ctx, "-"]))
        except SystemExit as e:
            rc = 1
            err.write(f"m2c exited ({e.code})")
        except BaseException as e:  # noqa: BLE001 - report anything m2c raises
            rc = 1
            err.write(f"{type(e).__name__}: {e}")
        finally:
            sys.stdin = tasks
        proto.write(json.dumps({"rc": rc, "out": out.getvalue(), "err": err.getvalue()}) + "\n")
        proto.flush()


# ---------------------------------------------------------------- parent


def kill_on_close_job():
    """Put this process (and so every child) in a job that dies with it (Windows)."""
    if os.name != "nt":
        return None
    import ctypes
    from ctypes import wintypes

    k32 = ctypes.WinDLL("kernel32", use_last_error=True)
    k32.CreateJobObjectW.restype = wintypes.HANDLE
    k32.SetInformationJobObject.argtypes = [wintypes.HANDLE, ctypes.c_int, ctypes.c_void_p, wintypes.DWORD]
    k32.AssignProcessToJobObject.argtypes = [wintypes.HANDLE, wintypes.HANDLE]
    k32.GetCurrentProcess.restype = wintypes.HANDLE

    class Basic(ctypes.Structure):
        _fields_ = [("PerProcessUserTimeLimit", ctypes.c_int64), ("PerJobUserTimeLimit", ctypes.c_int64),
                    ("LimitFlags", wintypes.DWORD), ("MinimumWorkingSetSize", ctypes.c_size_t),
                    ("MaximumWorkingSetSize", ctypes.c_size_t), ("ActiveProcessLimit", wintypes.DWORD),
                    ("Affinity", ctypes.c_size_t), ("PriorityClass", wintypes.DWORD),
                    ("SchedulingClass", wintypes.DWORD)]

    class Extended(ctypes.Structure):
        _fields_ = [("BasicLimitInformation", Basic), ("IoInfo", ctypes.c_ulonglong * 6),
                    ("ProcessMemoryLimit", ctypes.c_size_t), ("JobMemoryLimit", ctypes.c_size_t),
                    ("PeakProcessMemoryUsed", ctypes.c_size_t), ("PeakJobMemoryUsed", ctypes.c_size_t)]

    job = k32.CreateJobObjectW(None, None)
    info = Extended()
    info.BasicLimitInformation.LimitFlags = 0x2000  # JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE
    if not job or not k32.SetInformationJobObject(job, 9, ctypes.byref(info), ctypes.sizeof(info)) \
            or not k32.AssignProcessToJobObject(job, k32.GetCurrentProcess()):
        print("warning: no kill-on-close job object; workers may outlive an interrupted run")
    return job


class Worker:
    def __init__(self, m2c_dir):
        self.p = subprocess.Popen([sys.executable, "-I", str(Path(__file__).resolve()), "--worker",
                                   "--m2c-dir", str(m2c_dir)],
                                  stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True,
                                  encoding="utf-8", bufsize=1,
                                  creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        self.replies = queue.Queue()
        threading.Thread(target=self._read, daemon=True).start()

    def _read(self):
        for line in self.p.stdout:
            self.replies.put(json.loads(line))
        self.replies.put(None)

    def ask(self, task, timeout):
        self.p.stdin.write(json.dumps(task) + "\n")
        self.p.stdin.flush()
        try:
            return self.replies.get(timeout=timeout)
        except queue.Empty:
            return "timeout"

    def kill(self):
        self.p.kill()
        self.p.wait()


def classify(reply):
    if reply == "timeout":
        return "timeout", "m2c ran past the time limit"
    if reply is None:
        return "failed", "m2c worker died"
    out = reply["out"]
    if reply["rc"] != 0:
        m = re.search(r"(?:Decompilation failure in|Failed to decompile) function \S+?:?\s*\n(.*?)\*/", out, re.S)
        text = m.group(1) if m else out + "\n" + reply["err"]
        lines = [ln.strip() for ln in text.splitlines() if ln.strip() and ln.strip() not in ("*/", "/*")]
        if not m and lines:
            lines = lines[-1:]
        return "failed", (" ".join(lines) or "unknown error")[:300]
    m = re.search(r"M2C_ERROR\(/\*\s*(.+?)\s*\*/\)", out)
    if m:
        return "partial", m.group(1)[:200]
    return "ok", ""


METRICS = {
    # an access through a raw offset: `x->unk158` (m2c's unknown struct), `*(s32 *)(x + 0x158)`,
    # M2C_FIELD(x, s32 *, 0x158)
    "raw": re.compile(r"->unk[0-9A-F]+\b|\*\(\s*[\w ]+\*+\s*\)\s*\([^()]*\+\s*0x[0-9A-Fa-f]+\)|\bM2C_FIELD\("),
    # a member access by a name from the context (anything but m2c's unkNNN)
    "named": re.compile(r"(?:->|\.)(?!unk[0-9A-F]+\b)[A-Za-z_]\w*"),
    # a callee m2c had to guess a prototype for
    "extern": re.compile(r"/\* extern \*/"),
    # an unknown type
    "unknown": re.compile(r"(?<![\w?])\?(?![\w?])"),
}


def metrics(text):
    body = text.split("\n\n", 1)[-1] if "/* extern */" in text else text
    return {k: len(r.findall(text if k == "extern" else body)) for k, r in METRICS.items()}


def compare(untyped, typed):
    """Per region: drafts in both folders, how many have fewer raw offset accesses, more named
    members, fewer guessed prototypes or fewer unknown types with the context, and the totals.
    Drafts are paired by address (func_XXXXXXXX or a config/symbol_addrs.txt name), so a folder
    made before units and functions were renamed still pairs."""
    addr = {}
    for line in (ROOT / "config" / "symbol_addrs.txt").read_text().splitlines():
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)", line)
        if m:
            addr.setdefault(m.group(1), int(m.group(2), 16))

    def key(p):
        m = re.fullmatch(r"func_([0-9A-Fa-f]{8})", p.stem)
        return int(m.group(1), 16) if m else addr.get(p.stem, p.stem)
    before = {(p.relative_to(untyped).parts[0], key(p)): p for p in untyped.rglob("*.c")}
    rows = {}
    for p in sorted(typed.rglob("*.c")):
        rel = p.relative_to(typed)
        region = rel.parts[0]
        q = before.get((region, key(p)))
        r = rows.setdefault(region, {"both": 0, "typed only": 0, "untyped": 0, "better": 0, "worse": 0,
                                     **{f"{k} {s}": 0 for k in METRICS for s in ("before", "after")}})
        t = p.read_text(encoding="utf-8", errors="replace")
        if t.startswith("/* untyped:"):
            r["untyped"] += 1
        if q is None:
            r["typed only"] += 1
            continue
        r["both"] += 1
        a, b = metrics(q.read_text(encoding="utf-8", errors="replace")), metrics(t)
        for k in METRICS:
            r[f"{k} before"] += a[k]
            r[f"{k} after"] += b[k]
        gain = (a["raw"] - b["raw"]) + (b["named"] - a["named"]) + (a["extern"] - b["extern"]) + (a["unknown"] - b["unknown"])
        if gain > 0:
            r["better"] += 1
        elif gain < 0:
            r["worse"] += 1
    fails = {}
    summary = typed / "summary.tsv"
    if summary.is_file():
        for ln in summary.read_text().splitlines()[1:]:
            unit, _, status = ln.split("\t")[:3]
            fails.setdefault(unit.split("/")[0], {}).setdefault(status, 0)
            fails[unit.split("/")[0]][status] += 1
    cols = ["both", "better", "worse", "untyped", "raw before", "raw after", "named before", "named after",
            "extern before", "extern after", "unknown before", "unknown after"]
    print("region\t" + "\t".join(cols) + "\tstatuses")
    for region, r in rows.items():
        st = " ".join(f"{k}={v}" for k, v in sorted(fails.get(region, {}).items()))
        print(region + "\t" + "\t".join(str(r[c]) for c in cols) + "\t" + st)
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", type=Path, default=None,
                    help="output folder (default build/tools-shared/m2c, or m2c-typed with --context)")
    ap.add_argument("--m2c-dir", type=Path, default=TOOLS / "m2c-src")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 2))
    ap.add_argument("--timeout", type=float, default=60.0, help="seconds per function")
    ap.add_argument("--unit", action="append", help="only these units (repeatable)")
    ap.add_argument("--region", action="append", help="only these regions: game, alchemy, lib, cw, sdk (repeatable)")
    ap.add_argument("--context", nargs="?", type=Path, const=CONTEXT, metavar="FILE",
                    help="typed drafts with this m2c context (default build/m2c_context/context.c, "
                         "written by tools/m2c_context.py)")
    ap.add_argument("--compare", action="store_true",
                    help="compare the typed drafts with the untyped ones, per region (no m2c run)")
    ap.add_argument("--against", type=Path, default=TOOLS / "m2c", help="the untyped drafts for --compare")
    ap.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = ap.parse_args()

    if args.worker:
        return worker(args.m2c_dir)
    if args.compare:
        return compare(args.against, args.out or TOOLS / "m2c-typed")
    if args.out is None:
        args.out = TOOLS / ("m2c-typed" if args.context else "m2c")
    if args.context and not args.context.is_file():
        sys.exit(f"no context {args.context}: run tools/m2c_context.py first")

    install(args.m2c_dir)
    kill_on_close_job()
    blocks = data_blocks()
    tasks = queue.Queue()
    n = 0
    for f in functions():
        if args.unit and f.unit not in args.unit or args.region and f.region not in args.region:
            continue
        target = TARGETS.get(f.region)
        if target is None:
            continue
        task = {"asm": asm_input(f, blocks), "target": target}
        if args.context:
            task["context"] = str(args.context.resolve())
        tasks.put((f.unit, f.name, task))
        n += 1
    if not n:
        sys.exit("no functions found under asm/: run configure.py first")
    print(f"m2c drafts: {n} functions, {args.jobs} workers, out {args.out}")

    results, lock, t0 = [], threading.Lock(), time.time()

    def drive():
        w = Worker(args.m2c_dir)
        while True:
            try:
                unit, name, task = tasks.get_nowait()
            except queue.Empty:
                break
            fname = re.sub(r'[<>:"/\\|?*]', "_", name)  # a template name is no Windows file name
            reply = w.ask(task, args.timeout)
            status, reason = classify(reply)
            if reply in ("timeout", None):
                w.kill()
                w = Worker(args.m2c_dir)
            if task.get("context") and status in ("failed", "timeout"):
                # a context error must not lose a draft: run it again without the context
                why = reason
                reply = w.ask({k: v for k, v in task.items() if k != "context"}, args.timeout)
                status, reason = classify(reply)
                if status in ("ok", "partial"):
                    reply["out"] = f"/* untyped: the run with the context failed: {why[:200]} */\n" + reply["out"]
                    status, reason = "untyped", why
                if reply in ("timeout", None):
                    w.kill()
                    w = Worker(args.m2c_dir)
            d = args.out / unit
            d.mkdir(parents=True, exist_ok=True)
            for ext in (".c", ".txt"):
                (d / f"{fname}{ext}").unlink(missing_ok=True)
            if status in ("ok", "partial", "untyped"):
                (d / f"{fname}.c").write_text(reply["out"], encoding="utf-8", newline="\n")
            else:
                (d / f"{fname}.txt").write_text(f"{status}: {reason}\n", encoding="utf-8", newline="\n")
            with lock:
                results.append((unit, name, status, reason))
                if len(results) % 1000 == 0:
                    print(f"  {len(results)}/{n} ({time.time() - t0:.0f} s)", flush=True)
        w.p.stdin.close()
        w.p.wait()

    threads = [threading.Thread(target=drive) for _ in range(min(args.jobs, n))]
    for t in threads:
        t.start()
    for t in threads:
        t.join()

    results.sort()
    args.out.mkdir(parents=True, exist_ok=True)
    summary = args.out / "summary.tsv"
    if (args.unit or args.region) and summary.exists():
        done = {r[0] for r in results}
        keep = [ln.split("\t") for ln in summary.read_text().splitlines()[1:] if ln.split("\t")[0] not in done]
        results = sorted([tuple(r) for r in keep] + results)
    summary.write_text("unit\tfunction\tstatus\treason\n" + "".join("\t".join(r) + "\n" for r in results),
                       encoding="utf-8", newline="\n")

    counts = {}
    for unit, _, status, reason in results:
        region = unit.split("/")[0]
        counts.setdefault(region, {}).setdefault(status, 0)
        counts[region][status] += 1
    print(f"{'region':10} {'ok':>6} {'partial':>8} {'untyped':>8} {'failed':>7} {'timeout':>8}")
    for region, c in counts.items():
        print(f"{region:10} {c.get('ok', 0):6} {c.get('partial', 0):8} {c.get('untyped', 0):8} "
              f"{c.get('failed', 0):7} {c.get('timeout', 0):8}")
    print(f"done in {time.time() - t0:.0f} s; {summary}")


if __name__ == "__main__":
    main()
