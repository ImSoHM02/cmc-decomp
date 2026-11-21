#!/usr/bin/env python3
"""Compile one C/C++ file with Metrowerks through mwccgap (INCLUDE_ASM support).

    python tools/cc.py [--base] MWCC AS in.c out.o [compiler flags...]

mwccps2 wants the MWCIncludes environment variable, which ninja cannot set on
Windows, hence this wrapper. --base compiles the file alone for objdiff
(NON_MATCHING defined, INCLUDE_ASM functions left out), without mwccgap, and gives the
data its functions use the original's names where the contents match (name_data_refs).
Both kinds of object give a `static` function the original's global symbol
(export_static_functions).
A unit listed in config/warm_files.txt compiles after tools/warm_up.c in the same mwccps2
run, in both modes (warm_compile): the first runtime-helper call in a run changes how later
helper calls in that run allocate a0/a1 (docs/compiler-id.md, "Carried state"). The run
writes both objects into a temporary folder and only the unit's object is kept; mwccgap's
two compiles each get the warm-up (compile_copy). Every later step is the same.
mwccgap's temporary copies go under build/cctmp/ (CCTMP), and file steps that a virus scan
can block retry for RETRY_SECONDS (retry, retry_tool).
A 2.3 build's output depends on the base Windows loads it at, so every 2.3 compile is started
with image relocation forced off (tools/fixedbase.py; CC_FIXEDBASE=off in the environment
skips it) and runs once. When that launch fails, or for a unit listed in
config/stable_units.txt built by another compiler (every unit with CC_STABLE=all, none with
CC_STABLE=off), the compile runs until one object has been written STABLE_LEAD times more
than any other (stable_compile).
"""
import bisect
import copy
import hashlib
import io
import os
import pathlib
import re
import runpy
import shutil
import subprocess
import sys
import tempfile
import time

# Windows can hold a just-written or just-closed file for a moment (a virus scan): opening,
# writing, reading or deleting it then fails with a PermissionError (WinError 32 or 5), and
# mwccps2 stops with "Could not load file ... (OS error 32)". Each such step is retried for
# RETRY_SECONDS before the error is let through.
RETRY_SECONDS = 5.0


def retry(fn, *args, **kw):
    """fn(*args, **kw), again every 0.05 s while it raises PermissionError, for RETRY_SECONDS."""
    end = time.monotonic() + RETRY_SECONDS
    while True:
        try:
            return fn(*args, **kw)
        except PermissionError:
            if time.monotonic() > end:
                raise
            time.sleep(0.05)


def _retrying(method):
    def call(self, *a, **kw):
        return retry(method, self, *a, **kw)
    call.__name__, call.__doc__ = method.__name__, method.__doc__
    return call


def install_retries():
    """Make every pathlib file step in this process retry, mwccgap's included (read_bytes,
    write_bytes, read_text and write_text all go through open()). Called by main() only, so
    the gates that import this module are left alone."""
    for name in ("open", "unlink", "replace", "rename"):
        setattr(pathlib.Path, name, _retrying(getattr(pathlib.Path, name)))


Path = pathlib.Path


ROOT = Path(__file__).resolve().parent.parent
MWCCGAP = ROOT / "build" / "tools-shared" / "mwccgap" / "mwccgap.py"
# mwccgap writes the copies it compiles next to the source; they go here instead, under the
# same relative folder (CCTMP/src/game/...), so a failed run leaves nothing in src/. The
# compiler gets the source's folder as its first -I (temp_include_flag), where it would
# otherwise find the file's own headers; the objects stay the same (the build checks it).
CCTMP = ROOT / "build" / "cctmp"


def temp_dir_for(d):
    """The folder for a temporary copy of a file in folder d: a source folder maps to CCTMP."""
    if d is None:
        return None
    p = Path(d).resolve()
    try:
        rel = p.relative_to(ROOT / "src")
    except ValueError:
        return str(p)
    out = CCTMP / "src" / rel
    out.mkdir(parents=True, exist_ok=True)
    return str(out)


def temp_include_flag(c_file):
    """["-I<source folder>"] for a copy under CCTMP, else []."""
    try:
        rel = Path(c_file).resolve().parent.relative_to(CCTMP)
    except ValueError:
        return []
    return [f"-I{rel.as_posix()}"]


class RetryTemporaryDirectory(tempfile.TemporaryDirectory):
    """tempfile.TemporaryDirectory whose clean-up retries (retry()); a folder still held
    after that is left in the system temp folder rather than failing the build."""

    def cleanup(self):
        if self._finalizer.detach() or os.path.exists(self.name):
            try:
                retry(shutil.rmtree, self.name)
            except PermissionError:
                pass


WARM_UP = ROOT / "tools" / "warm_up.c"
WARM_FILES = ROOT / "config" / "warm_files.txt"


def warm_listed(src):
    """Whether the source path `src` (relative to ROOT, as configure.py writes it) is listed
    in WARM_FILES."""
    return listed_in(WARM_FILES, src)


def listed_in(list_file, src):
    """Whether the source path `src` (relative to ROOT, as configure.py writes it) is listed
    in list_file (one path per line, `#` comments)."""
    listed = set()
    for line in list_file.read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip()
        if line:
            listed.add(line)
    p = Path(src)
    try:
        p = p.resolve().relative_to(ROOT.resolve()) if p.is_absolute() else p
    except ValueError:
        return False
    return p.as_posix() in listed


def warm_compile(cmd_head, c_file, o_file, **run_kw):
    """Run `cmd_head + ["-o", DIR, WARM_UP, c_file]` (cmd_head is the compiler and its flags,
    without -o) and move DIR/<c_file stem>.o to o_file. Given several sources, mwccps2
    compiles them in order in one run and writes DIR/<stem>.o for each, so c_file starts in
    the state the warm-up left. run_kw goes to run_compiler. Returns the
    subprocess.CompletedProcess; o_file is absent when the compile failed."""
    stem = Path(c_file).stem
    if stem == WARM_UP.stem:
        sys.exit(f"cc.py: {c_file}: has the warm-up's name, so their objects would collide")
    CCTMP.mkdir(parents=True, exist_ok=True)
    with RetryTemporaryDirectory(dir=CCTMP) as d:
        r = run_compiler([*cmd_head, "-o", d, str(WARM_UP), str(c_file)], **run_kw)
        obj = Path(d) / f"{stem}.o"
        Path(o_file).unlink(missing_ok=True)
        if r.returncode == 0 and obj.is_file():
            retry(shutil.move, str(obj), str(o_file))
    return r


# mwccps2 2.3 is not repeatable: about one compile in a hundred of game_37E970 gives
# func_003823D0 a second schedule (two ready nodes swapped, 18 bytes at 0x382508), from the
# same input, folder, flags and environment (lane pathdep1; det1 saw the same kind of drift in
# game_2CB350). Lane flake1 measured it on unchanged sources, one compile at a time: game_2D2310
# gives a second object in about 1 run in 20 (script_op_415750_15's float registers),
# game_378090 1 in 50, game_2B7750 and game_2D9980 about 1 in 30; the same under a debugger's
# heap and with two compiles at once, so it is per process, not the parallel build. So every
# compile by the 2.3 build, and every unit listed in STABLE_UNITS (every unit when the
# environment has CC_STABLE=all; none with CC_STABLE=off), is run until one object has been
# written STABLE_LEAD times more than any other (stable_compile): at least STABLE_LEAD runs,
# and a 1-in-20 object is kept about once in 7000 compiles.
# Lane flake2 found the cause: this machine forces relocation of every image, so mwccps2.exe
# loads at a random base each run, and the `pcrel` and `lc` patched builds write the second
# object at bases from about 0xED0000 up. Started with image relocation forced off
# (tools/fixedbase.py) the compiler loads at one low base and gives one object, so since lane
# flake3 a 2.3 compile runs once through that launcher (run_compiler, fixed_base_wanted). The
# repeat stays for CC_STABLE=all, for listed units built by another compiler, and as the
# fallback when the launcher cannot start the compiler (a warning says so).
STABLE_LEAD = 3
STABLE_RUNS = 15  # most runs before giving up
STABLE_UNITS = ROOT / "config" / "stable_units.txt"
STABLE_COMPILER = "2.3-991202"  # compiler folders whose name starts with this


def stable_wanted(src, mwcc):
    """Whether `src`'s compiles with the compiler `mwcc` go through stable_compile:
    CC_STABLE=all, a 2.3 build (STABLE_COMPILER) or listed in STABLE_UNITS; never with
    CC_STABLE=off."""
    mode = os.environ.get("CC_STABLE")
    if mode in ("all", "off"):
        return mode == "all"
    if Path(mwcc).parent.name.startswith(STABLE_COMPILER):
        return True
    return STABLE_UNITS.is_file() and listed_in(STABLE_UNITS, src)


def fixed_base_wanted(mwcc):
    """Whether compiles by `mwcc` start at a fixed image base (tools/fixedbase.py): every 2.3
    build (STABLE_COMPILER) on Windows, unless CC_FIXEDBASE=off."""
    return (sys.platform == "win32" and os.environ.get("CC_FIXEDBASE") != "off"
            and Path(mwcc).parent.name.startswith(STABLE_COMPILER))


fixed_base_failed = False  # set when the launcher could not start a compiler in this process


def run_compiler(cmd, fixed=False, cwd=None, env=None):
    """Run the compile `cmd` (stdin from NUL, output captured) and return its
    subprocess.CompletedProcess. With `fixed`, start it with image relocation forced off
    (fixedbase.run); if that cannot start it, warn once, set fixed_base_failed and run it
    the usual way."""
    global fixed_base_failed
    if fixed and not fixed_base_failed:
        try:
            import fixedbase
            return fixedbase.run(cmd, cwd=cwd, env=env)
        except OSError as e:
            fixed_base_failed = True
            print(f"cc.py: warning: could not start {Path(cmd[0]).parent.name} with image "
                  f"relocation off ({e}); compiling the usual way, repeated until one object "
                  f"leads (stable_compile)", file=sys.stderr)
    return subprocess.run(cmd, cwd=cwd, env=env, stdin=subprocess.DEVNULL, capture_output=True)


def stable_compile(run, o_file, what, once=False):
    """run() compiles into o_file and returns its result; run it until one object has been
    written STABLE_LEAD times more than any other, keep that object and return the last
    result. With `once` (a compile through the fixed-base launcher) the first result is kept
    unless the launcher failed (fixed_base_failed). A failed run (no o_file) is returned at
    once. Disagreeing runs are reported on stderr; with no such object after STABLE_RUNS runs
    the build stops."""
    o_file = Path(o_file)
    counts = {}
    for runs in range(1, STABLE_RUNS + 1):
        result = run()
        if not o_file.is_file() or (once and not fixed_base_failed):
            return result
        data = retry(o_file.read_bytes)
        counts[data] = counts.get(data, 0) + 1
        ranked = sorted(counts.values(), reverse=True) + [0]
        if ranked[0] - ranked[1] >= STABLE_LEAD:
            best = max(counts, key=counts.get)
            if len(counts) > 1:
                print(f"cc.py: {what}: mwccps2 gave {len(counts)} different objects in {runs} "
                      f"runs; kept the one written {counts[best]} times", file=sys.stderr)
            retry(o_file.write_bytes, best)
            return result
    sys.exit(f"cc.py: {what}: mwccps2 gave {len(counts)} different objects in {STABLE_RUNS} "
             f"runs, none {STABLE_LEAD} more often than the others")


# mwccgap assembles each INCLUDE_ASM function in its own `as` process (alchemy_1169E0: 162 of
# them, about half of its 25 s compile). The objects are kept by a hash of everything `as`
# reads (tools5): the assembler binary, its flags, the macro file and the files it includes,
# and the function's assembly, so a unit whose asm did not change assembles nothing again.
AS_CACHE = ROOT / "build" / "ascache"


def cached_assemble(assemble_file, asm, path):
    data = Path(path).read_bytes()
    exe = Path(asm.as_path).stat()
    h = hashlib.sha1(repr((Path(asm.as_path).name, exe.st_size, exe.st_mtime_ns, asm.as_march,
                           asm.as_mabi, asm.as_flags)).encode())
    inc = asm.macro_inc_path
    if inc and Path(inc).is_file():
        text = Path(inc).read_bytes()
        h.update(b"\0" + text)
        for m in re.finditer(rb'^\s*\.include\s+"([^"]+)"', text, re.M):
            q = Path(inc).resolve().parent / m.group(1).decode()
            h.update(b"\0" + (q.read_bytes() if q.is_file() else b"-"))
    h.update(b"\0" + data)
    key = h.hexdigest()
    f = AS_CACHE / key[:2] / f"{key}.o"
    if f.is_file():
        return retry(f.read_bytes)
    obj = retry_tool(lambda: assemble_file(asm, path))
    f.parent.mkdir(parents=True, exist_ok=True)
    tmp = f.with_name(f"{key}.{os.getpid()}.tmp")
    retry(tmp.write_bytes, obj)
    try:
        os.replace(tmp, f)
    except OSError:                 # another compile wrote it first
        tmp.unlink(missing_ok=True)
    return obj


def retry_tool(run):
    """run() (a compile or assemble step) again while its output says a file was held by
    another process, for RETRY_SECONDS; the step's output is passed on once, at the end."""
    end = time.monotonic() + RETRY_SECONDS
    while True:
        saved, sys.stderr = sys.stderr, io.StringIO()
        err = result = None
        try:
            result = run()
        except Exception as e:  # mwccgap raises plain Exceptions for a failed step
            err = e
        finally:
            text, sys.stderr = sys.stderr.getvalue(), saved
        held = re.search(r"OS error (32|5)\b|being used by another process|Permission denied", text)
        if held and time.monotonic() < end:
            time.sleep(0.1)
            continue
        sys.stderr.write(text)
        if err is not None:
            raise err
        return result


class ClosedTempFile:
    """Stand-in for tempfile.NamedTemporaryFile: buffers writes, writes and closes the
    file on flush(), and deletes it when the with-block ends. A copy meant for a source
    folder is made under CCTMP (temp_dir_for); each file step retries (retry())."""

    def __init__(self, suffix="", dir=None, **_):
        fd, self.name = retry(tempfile.mkstemp, suffix=suffix, dir=temp_dir_for(dir))
        os.close(fd)
        self.data = bytearray()

    def write(self, b):
        self.data += b

    def writelines(self, lines):
        for b in lines:
            self.data += b

    def flush(self):
        Path(self.name).write_bytes(self.data)

    def read(self):  # the assembler writes its object to the file's name
        return Path(self.name).read_bytes()

    def seek(self, *_):
        pass

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        Path(self.name).unlink(missing_ok=True)


def main():
    install_retries()
    args = sys.argv[1:]
    base = args[0] == "--base"
    if base:
        args = args[1:]
    end = None
    if args[0] == "--end":  # the unit's end address in the image (configure.py)
        end, args = int(args[1], 0), args[2:]
    mwcc, as_, src, out, flags = args[0], args[1], args[2], args[3], args[4:]
    env = dict(os.environ, MWCIncludes=str(ROOT / "include"))
    Path(out).parent.mkdir(parents=True, exist_ok=True)
    warm = warm_listed(src)
    stable = stable_wanted(src, mwcc)
    fixed = fixed_base_wanted(mwcc)
    # A fixed-base compile runs once unless CC_STABLE=all asks for the repeat.
    once = fixed and os.environ.get("CC_STABLE") != "all"
    if base:
        def compile_base():
            Path(out).unlink(missing_ok=True)
            if warm:
                return warm_compile([mwcc, *flags, "-DNON_MATCHING"], src, out, fixed=fixed,
                                    cwd=ROOT, env=env)
            return run_compiler([mwcc, *flags, "-DNON_MATCHING", "-o", out, src], fixed,
                                cwd=ROOT, env=env)
        r = stable_compile(compile_base, out, src, once) if stable else compile_base()
        # The compiler's messages once, from the run kept (stable_compile repeats the run).
        sys.stdout.write(r.stdout.decode(errors="replace"))
        sys.stderr.write(r.stderr.decode(errors="replace"))
        sys.stdout.flush()
        if r.returncode == 0:
            sys.path.insert(0, str(MWCCGAP.parent))
            count_weak_functions()
            export_static_functions(Path(out))
            split_literal_copies(Path(out), src)
            name_data_refs(Path(out), src)
            write_depfile(mwcc, [*flags, "-DNON_MATCHING"], src, out, env)
        sys.exit(r.returncode)
    # mwccgap runs in this process. It hands the compiler a NamedTemporaryFile that is
    # still open, which mwccps2 cannot read on Windows; ClosedTempFile closes it on flush.
    os.environ["MWCIncludes"] = env["MWCIncludes"]
    os.chdir(ROOT)
    tempfile.NamedTemporaryFile = ClosedTempFile
    tempfile.TemporaryDirectory = RetryTemporaryDirectory
    sys.path.insert(0, str(MWCCGAP.parent))
    count_weak_functions()
    import mwccgap.mwccgap as gap
    gap.replace_sinit = replace_sinit
    from mwccgap.preprocessor import Preprocessor
    preprocess_s_file = Preprocessor.preprocess_s_file

    def labelled_s_file(function_name, textio):
        c_lines, rodata = preprocess_s_file(function_name, textio)
        return label_stub_nops(c_lines), rodata
    Preprocessor.preprocess_s_file = staticmethod(labelled_s_file)
    # mwccgap skips an INCLUDE_ASM file whose name its first compile defines, taking it for a
    # function written in C. A weak function there (binding WEAK, or 13 as 3.0b52 binds a
    # destructor copy) is only MWCC's out-of-line copy of an inline function the unit still
    # has as INCLUDE_ASM (lane deadcopy1): the assembly is spliced in as usual, and
    # dead_strip() drops the copy.
    class Elf(gap.Elf):
        def __init__(self, data):
            super().__init__(data)
            self.first_compile = len(compiled) == 1 and data is compiled[0]

        def get_functions(self):
            functions = super().get_functions()
            if not self.first_compile:
                return functions
            weak = {s.name for s in self.symtab.symbols
                    if s.type == 2 and s.bind in (STB_WEAK, STB_MW_INLINE)}
            return [f for f in functions if f.function_name not in weak]

        def pack(self):
            if SINIT_TEMP_NAMES:
                drop_temp_names(self, SINIT_TEMP_NAMES)
            return super().pack()
    gap.Elf = Elf
    # mwccgap first compiles the file as it is (the INCLUDE_ASM functions absent), then again
    # with an asm stub per INCLUDE_ASM function; keep the first object (plain_c_codegen).
    # A compile or assemble that found its file held is run again (retry_tool); a copy under
    # CCTMP gets its source folder's -I.
    compiled = []
    compile_file = gap.Compiler.compile_file

    def compile_copy(self, path):
        flags = self.c_flags
        self.c_flags = [*temp_include_flag(path), *flags]
        try:
            compiled.append(retry_tool(lambda: compile_file(self, path)))
        finally:
            self.c_flags = flags
        return compiled[-1]
    gap.Compiler.compile_file = compile_copy
    if warm:
        # Both of mwccgap's compiles (compile_file -> _compile_file) start after the warm-up.
        def warm_compile_file(self, c_file, o_file):
            o_file.parent.mkdir(exist_ok=True, parents=True)
            r = warm_compile([str(self.mwcc_path), "-c", *self.c_flags], c_file, o_file,
                             fixed=fixed)
            return r.stdout, r.stderr
        gap.Compiler._compile_file = warm_compile_file
    elif fixed:
        # mwccgap's own _compile_file, started through the fixed-base launcher.
        def fixed_compile_file(self, c_file, o_file):
            o_file.parent.mkdir(exist_ok=True, parents=True)
            o_file.unlink(missing_ok=True)
            r = run_compiler([str(self.mwcc_path), "-c", *self.c_flags, "-o", str(o_file),
                              str(c_file)], fixed)
            return r.stdout, r.stderr
        gap.Compiler._compile_file = fixed_compile_file
    if stable:
        # Each of mwccgap's compiles is repeated until one object leads (stable_compile),
        # or with `once` run once unless the launcher failed.
        one_compile = gap.Compiler._compile_file
        gap.Compiler._compile_file = lambda self, c_file, o_file: stable_compile(
            lambda: one_compile(self, c_file, o_file), o_file, src, once)
    assemble_file = gap.Assembler.assemble_file
    gap.Assembler.assemble_file = lambda self, path: cached_assemble(assemble_file, self, path)
    sys.stdin = io.StringIO("")  # mwccgap reads C from stdin unless stdin is empty
    prepared = inline_refs(src)
    sys.argv = [str(MWCCGAP), prepared or src, out, "--mwcc-path", mwcc, "--as-path", as_,
                "--as-march", "r5900", "--as-mabi", "eabi", "--macro-inc-path", "include/mwccgap.inc",
                "--asm-dir-prefix", ".", *flags]
    try:
        runpy.run_path(str(MWCCGAP), run_name="__main__")
    except SystemExit as e:
        if e.code:
            raise
    finally:
        if prepared:
            Path(prepared).unlink(missing_ok=True)
    if len(compiled) == 2:
        plain_c_codegen(Path(out), compiled[0])
    export_static_functions(Path(out))
    pad_text_sections(Path(out), src, end)
    if Path(src).as_posix().startswith(DEADSTRIP_DIRS):
        dead_strip(Path(out), src)
    if Path(src).as_posix().startswith(DATA_ALIGN_DIRS):
        align_data(Path(out))
    if Path(src).as_posix().startswith(DEADSTRIP_DIRS):
        place_data(Path(out), src)
    write_depfile(mwcc, flags, src, out, env)


def write_depfile(mwcc, flags, src, out, env):
    """Write OUT.d, the headers `src` includes, for ninja (`deps = gcc` in build.ninja).

    MWCC's -M scans the file with the compile's own flags (its -D and -I) and prints a make
    rule, with absolute Windows paths, instead of an object; the 2.3 and the 3.0 builds both
    have it. Paths inside the repository are written relative to it with forward slashes."""
    r = subprocess.run([mwcc, *flags, "-M", src], cwd=ROOT, env=env, stdin=subprocess.DEVNULL,
                       capture_output=True, text=True)
    if r.returncode:
        sys.exit(f"{src}: dependency scan (mwcc -M) failed\n{r.stdout}{r.stderr}")
    deps = []
    for word in r.stdout.split()[1:]:  # after the target "x.o:"
        if word == "\\":
            continue
        dep = Path(word) if Path(word).is_absolute() else ROOT / word
        try:
            dep = dep.resolve().relative_to(ROOT.resolve())
        except ValueError:
            pass
        deps.append(dep.as_posix().replace(" ", "\\ "))
    Path(out + ".d").write_text(f"{out}: {' '.join(deps)}\n", encoding="utf-8")
    write_sym_reads(out)


def count_weak_functions():
    """Make mwccgap's Elf count WEAK functions when it pairs .text sections with names.

    mwccgap.elf.Elf names each .text section after a function symbol, in section order, taken
    from the GLOBAL, LOCAL and binding-13 functions only. MWCC 3.0b38/b52 binds an out-of-line
    inline copy or a template member WEAK, so an object with one in a .text section has more
    sections than names: the names after it shift, and an object whose kept functions include
    one (a template member written in C, which dead_strip() keeps) fails to load with an
    IndexError. Weak functions count too here. (dead_strip() makes the functions it drops weak
    in sections it renames .dead, so names after them still shift there; nothing reads the
    names of a stripped object.)"""
    import mwccgap.elf as gap_elf
    if 0x22 not in gap_elf.FUNCTION_ST_INFOS:  # STB_WEAK << 4 | STT_FUNC
        gap_elf.FUNCTION_ST_INFOS = (*gap_elf.FUNCTION_ST_INFOS, 0x22)
    # Every caller of mwccgap's Elf (this function runs first in each) also gets pack_elf,
    # the same bytes without mwccgap's copying `+=`.
    gap_elf.Elf.pack = pack_elf


def plain_c_codegen(path, plain_bytes):
    """Give the C functions and the data the code they get when the file is compiled alone.

    mwccgap compiles the file with an `asm` stub of nops for each INCLUDE_ASM function and
    swaps the stub's words for the assembled function. A stub changes how MWCC schedules
    the C function after it (game1: func_002A8120's float constants), so a function exact
    in the objdiff base could break the build. The object compiled without the stubs
    (mwccgap's first compile, `plain_bytes`) has the same sections in the same order, less
    the INCLUDE_ASM functions. Every section of it (code, data, .init, .ctor, .vtables) is
    copied over its counterpart in mwccgap's object, with its relocations re-pointed at that
    object's symbols, so only the INCLUDE_ASM functions keep mwccgap's spliced words and the
    section order stays the source order. If the two objects do not line up, mwccgap's
    object is left as it is and a warning is printed."""
    from mwccgap.elf import Elf, Relocation, RelocationRecord

    a, b = Elf(path.read_bytes()), Elf(plain_bytes)

    def alloc(elf):
        return [i for i, s in enumerate(elf.sections) if s.sh_flags & 2]

    def funcs(elf):  # text section -> its function symbol's name (padding stripped)
        return {s.st_shndx: s.name.rstrip() for s in elf.symtab.symbols if s.type == 2 and s.st_shndx}

    b_names = set(funcs(b).values())
    a_funcs = funcs(a)
    a_secs = [i for i in alloc(a) if not (a.sections[i].sh_flags & 4 and a_funcs.get(i) not in b_names)]
    b_secs = alloc(b)

    def warn(why):
        print(f"cc.py: {path}: kept mwccgap's code for the C functions ({why})", file=sys.stderr)

    if len(a_secs) != len(b_secs) or any(a.sections[i].name != b.sections[j].name
                                         for i, j in zip(a_secs, b_secs)):
        return warn("the section lists differ")
    sec_map = dict(zip(b_secs, a_secs))
    b_funcs = funcs(b)
    if any(b_funcs.get(j) != a_funcs.get(i) for j, i in sec_map.items() if j in b_funcs):
        return warn("the functions differ")

    a_syms = a.symtab.symbols
    by_name = {}
    for k, s in enumerate(a_syms):
        if s.name and s.bind != 0:
            by_name.setdefault(s.name, k)
    by_place = {}
    for k, s in enumerate(a_syms):
        by_place.setdefault((s.st_shndx, s.st_value, s.type, s.name.rstrip()), k)
        by_place.setdefault((s.st_shndx, s.st_value, s.type), k)
        if s.type == 3:  # STT_SECTION
            by_place.setdefault((s.st_shndx, "section"), k)

    def map_symbol(s):
        if s.st_shndx == 0 or s.bind != 0:
            return by_name.get(s.name)
        shndx = sec_map.get(s.st_shndx)
        if s.type == 3:
            return by_place.get((shndx, "section"))
        k = by_place.get((shndx, s.st_value, s.type, s.name.rstrip()))
        return by_place.get((shndx, s.st_value, s.type)) if k is None else k

    a_rels = {r.sh_info: r for r in a.sections if isinstance(r, RelocationRecord)}
    b_rels = {r.sh_info: r for r in b.sections if isinstance(r, RelocationRecord)}
    new_rels = {}
    for j, i in sec_map.items():
        rels = []
        for r in (b_rels[j].relocations if j in b_rels else ()):
            k = map_symbol(b.symtab.symbols[r.symbol_index])
            if k is None:
                return warn(f"no counterpart for symbol {b.symtab.symbols[r.symbol_index].name!r}")
            rels.append(Relocation(r.r_offset, (k << 8) | r.reloc_type))
        new_rels[i] = rels
    for j, i in sec_map.items():
        sa, sb = a.sections[i], b.sections[j]
        if sb.sh_type == 8:  # NOBITS
            sa.sh_size = sb.sh_size
        else:
            sa.data = sb.data
        sa.sh_addralign = sb.sh_addralign
        if i in a_rels:
            a_rels[i].relocations = new_rels[i]
        elif new_rels[i]:
            rec = RelocationRecord(a.add_sh_symbol(".rel" + sa.name), 9, 0, 0, 0, 0,
                                   a.symtab_index, i, 4, 8, b"")
            rec.relocations = new_rels[i]
            a.add_section(rec)
    b_size = {(b_funcs[s.st_shndx]): s.st_size for s in b.symtab.symbols if s.type == 2 and s.st_shndx}
    for s in a_syms:
        if s.type == 2 and s.st_shndx in sec_map.values() and s.name.rstrip() in b_size:
            s.st_size = b_size[s.name.rstrip()]
    path.write_bytes(a.pack())


# mwccgap's second compile gives each INCLUDE_ASM function an `asm void NAME() { nop ... }`
# stub of its size. MWCC's time on an asm function grows with the cube of its length (2.3:
# 1000 nops 0.5 s, 2000 3.4 s, 4000 27.6 s), and the long stubs were most of a unit's
# compile (lane buildspeed1). A label line every STUB_LABEL_EVERY nops emits nothing (the
# object is byte-identical: same 4000-nop object in 0.09 s), and keeps each stretch short.
STUB_LABEL_EVERY = 64


def label_stub_nops(c_lines):
    """Put a label line before every STUB_LABEL_EVERY-th nop of each asm stub in c_lines."""
    out, count = [], None
    for line in c_lines:
        if line.startswith("asm void ") and line.endswith("{"):
            count = 0
        elif line == "}":
            count = None
        elif count is not None and line == "nop":
            if count and count % STUB_LABEL_EVERY == 0:
                out.append(f"stub_nop_{count}:")
            count += 1
        out.append(line)
    return out


def pack_elf(elf):
    """The object's bytes, as mwccgap's Elf.pack (MIT, Mark Street) writes them, in a bytearray.

    mwccgap's pack grows two bytes objects with `+=`, which copies them each time: 14 of
    alchemy_1169E0's 34 s (lane buildspeed1). Same layout: sections from 0x40, each padded to
    its alignment, the data padded to 4, then the section headers."""
    import struct
    headers, data = bytearray(), bytearray()
    offset = 0x40
    for section in elf.sections:
        section.sh_offset = offset
        header, body = section.pack()
        headers += header
        data += body
        offset += len(body)
        if section.sh_addralign and offset % section.sh_addralign:
            pad = section.sh_addralign - offset % section.sh_addralign
            data += bytes(pad)
            offset += pad
    if offset % 4:
        data += bytes(4 - offset % 4)
    head = struct.pack(type(elf).fmt, elf.e_ident, elf.e_type, elf.e_machine, elf.e_version,
                       elf.e_entry, elf.e_phoff, len(data) + 0x40, elf.e_flags, elf.e_ehsize,
                       elf.e_phentsize, elf.e_phnum, elf.e_shentsize, len(elf.sections),
                       elf.e_shstrndx)
    return head + bytes(0xC) + bytes(data) + bytes(headers)


def replace_sinit(symbol_name, temp_file_name, c_file_name):
    """Stand-in for mwccgap's replace_sinit: the static initialiser's symbols name the file
    mwccgap compiled (a temporary copy); give them the source file's name instead.

    MWCC pads the file name in these names to a width taken from its first character, and
    3.0b38 garbles the constructor-table pointer's name past that width
    ('.p__sinit_tmpXXXX.c<spaces>.p__sinit_tmpXXXX.c '), which mwccgap's version rejects.
    The names are local and never reach the image, so a plain replacement is enough.
    A copy inline_refs() prepared is named after the source file it stands for.
    mwccgap appends the new name to .strtab and leaves the old one there unused; the
    temporary name is recorded so that drop_temp_names() removes it (lane tools4)."""
    SINIT_TEMP_NAMES.add(temp_file_name)
    real = INLINE_REFS_COPY.match(c_file_name)
    if real:
        c_file_name = real.group(1) + ".c"
    return symbol_name.replace(temp_file_name, c_file_name).rstrip()


SINIT_TEMP_NAMES = set()  # the temporary file names replace_sinit() renamed


def drop_temp_names(elf, temp_names):
    """Remove from elf's .strtab the strings no symbol uses that name a temporary file
    (the static initialiser's old names, which replace_sinit() renamed), and move every
    symbol's st_name to the shortened table. Without this the object holds the random
    temporary name, so two builds give different objects (handoff/flake3.md)."""
    strings = elf.strtab.symbols
    starts, pos = [], 0
    for s in strings:
        starts.append(pos)
        pos += len(s.encode("utf8")) + 1
    used = set()
    for sym in elf.symtab.symbols:
        used.add(bisect.bisect_right(starts, sym.st_name) - 1)
    keep = [i for i, s in enumerate(strings)
            if i in used or not any(t in s for t in temp_names)]
    if len(keep) == len(strings):
        return
    new_start, pos = {}, 0
    for i in keep:
        new_start[i] = pos
        pos += len(strings[i].encode("utf8")) + 1
    for sym in elf.symtab.symbols:
        i = bisect.bisect_right(starts, sym.st_name) - 1
        sym.st_name = new_start[i] + sym.st_name - starts[i]
    elf.strtab.symbols = [strings[i] for i in keep]
    elf.strtab.data = b"".join(s.encode("utf8") + b"\x00" for s in elf.strtab.symbols)


# inline_refs(): an inline function's definition with a body, and an INCLUDE_ASM line.
INLINE_DEF = re.compile(r"\binline\b[^;{}()]*?\b([A-Za-z_]\w*)\s*\([^;{}()]*\)\s*\{")
INCLUDE_ASM_LINE = re.compile(r'^INCLUDE_ASM\(\s*"([^"]+)"\s*,\s*(\w+)\s*\)')
INLINE_REFS_COPY = re.compile(r"^\.cc_(.+)_\d+\.c$")


GLABEL = re.compile(r'^glabel\s+("[^"]+"|[^\s,]+)')


def unit_functions(unit):
    """The names of a C unit's original functions: the symbol each of its function files in
    asm/nonmatchings/UNIT and asm/matchings/UNIT defines (its `glabel` line, unquoted), and
    each file's stem. splat names a file after its symbol, except a name that cannot be a file
    name, such as a C++ template member's mangled name with `<>`: that file is named after
    its address (func_XXXXXXXX.s, tools/split.py), and the INCLUDE_ASM stub mwccgap compiles
    for it carries the stem as a second name."""
    names = set()
    for d in ("nonmatchings", "matchings"):
        for f in (ROOT / "asm" / d / unit).glob("*.s"):
            names.add(f.stem)
            with f.open(encoding="utf-8", errors="replace") as fh:
                for line in fh:
                    m = GLABEL.match(line)
                    if m:
                        names.add(m.group(1).strip('"'))
                        break
    return names


def asm_stub_aliases(unit):
    """{mangled name: file stem} for the unit's INCLUDE_ASM functions (asm/nonmatchings/UNIT)
    whose file is named after the address because the name cannot be a file name (a template
    member, tools/split.py)."""
    out = {}
    for f in (ROOT / "asm" / "nonmatchings" / unit).glob("*.s"):
        with f.open(encoding="utf-8", errors="replace") as fh:
            for line in fh:
                m = GLABEL.match(line)
                if m:
                    name = m.group(1).strip('"')
                    if name != f.stem:
                        out[name] = f.stem
                    break
    return out


def inline_refs(src):
    """Make MWCC emit the out-of-line copy of an inline function that an INCLUDE_ASM function
    calls; return the path of a prepared copy of `src`, or None when nothing is needed.

    MWCC (C++) emits a function defined `inline` out of line only where the code calls it
    without inlining it: a call before the definition, as in the original, where earlier
    functions call func_00370A90 and func_00370C90 out of line and later ones inline them.
    While such a caller is still INCLUDE_ASM, the compiler sees no call, emits no copy, and
    the caller's `jal` fails the link ("undefined reference", followed by a misleading
    "small-data section exceeds 64KB"). So after each INCLUDE_ASM line whose assembly names
    an inline function of this file that the original has in this unit, the copy gets a
    reference in the caller's place: `void (*__cc_ref_CALLER_F)() = (void (*)())F;`, a data
    object that dead_strip() drops (its name is not the original's). The copy is then
    emitted where the caller's call would have put it, and both of mwccgap's compiles see
    the same text. `#line` lines keep __LINE__ and __FILE__ those of the source. Only
    functions named in plain C (an extern "C" func_XXXXXXXX) are found; a mangled member
    function needs an explicit out-of-line caller."""
    path = Path(src)
    text = path.read_text(encoding="utf-8")
    if "inline" not in text:
        return None
    unit = path.as_posix()[len("src/"):].rsplit(".", 1)[0]
    unit_funcs = unit_functions(unit)
    inline = {m.group(1) for m in INLINE_DEF.finditer(text)} & unit_funcs
    if not inline:
        return None
    name = path.as_posix()
    out = [f'#line 1 "{name}"']
    added = False
    for n, line in enumerate(text.split("\n"), 1):
        out.append(line)
        m = INCLUDE_ASM_LINE.match(line)
        if not m:
            continue
        asm = ROOT / m.group(1) / f"{m.group(2)}.s"
        refs = sorted(set(re.findall(r"\b\w+\b", asm.read_text(encoding="utf-8"))) & inline - {m.group(2)}) \
            if asm.is_file() else []
        for f in refs:
            out.append(f"void (*__cc_ref_{m.group(2)}_{f})() = (void (*)())({f});")
        if refs:
            out.append(f'#line {n + 1} "{name}"')
            added = True
    if not added:
        return None
    prepared = Path(temp_dir_for(path.parent)) / f".cc_{path.stem}_{os.getpid()}.c"
    prepared.write_text("\n".join(out), encoding="utf-8")
    return str(prepared)


# The original linker (Metrowerks) dead-stripped every function and data object nothing
# referenced (zlib and libpng are compiled whole) and kept one copy of each out-of-line inline
# function; GNU ld does neither, so dead_strip() does it here for the files under these folders.
DEADSTRIP_DIRS = ("src/zlib/", "src/libpng/", "src/game/", "src/alchemy/")
SYMBOL_ADDRS = ROOT / "config" / "symbol_addrs.txt"


def dead_strip(path, src):
    """Emulate the Metrowerks linker's dead-stripping for one object.

    MWCC puts every function and every data object in its own section. The linker kept what
    the program reaches, and one copy of each weak (out-of-line inline) function. Kept here:
    - the functions the original has in this unit: those whose name is a function file of the
      unit in asm/nonmatchings/ or asm/matchings/ (splat names them after config/*.txt);
    - data sections defining a name the original has (config/symbol_addrs.txt, or a splat
      name D_XXXXXXXX);
    - every .ctor entry (the original keeps every static initialiser);
    - transitively, every section a kept section's relocations point into, except a weak
      function the unit does not have: the original's copy lives in another unit (name it in
      config/symbol_addrs.txt) and this one is dropped.
    Template instances (lane alch4): MWCC emits a template class's vtable and members, weak, in
    every object that needs them, after the file's functions.
    - A weak data object (a template vtable) is dropped, by name and through relocations,
      while the unit's section of that kind is still an assembly piece (asm/data/UNIT_vtables,
      UNIT_data...): that assembly, this unit's or another's, supplies the original's copy.
    - An INCLUDE_ASM function whose name cannot be a file name (func_XXXXXXXX.s defines the
      mangled name, tools/split.py) has a stub named after the file. The stub always keeps that
      func_XXXXXXXX name and is given the mangled name too, which other files' assembly uses
      (mwccgap gives it already unless the C has a symbol of that name). A weak C copy of the
      same member (the C instantiates the template too) is dropped and its symbol defined at
      the stub.
    The other allocated sections are renamed ".dead", which the linker script discards. A
    compiler-generated function the original has in this unit (an out-of-line inline copy)
    needs its name in config/symbol_addrs.txt; until then a reference to it fails the link
    with "defined in discarded section"."""
    from mwccgap.elf import Elf, RelocationRecord
    count_weak_functions()

    names = _NameLog(symbol_addrs_names())
    unit = Path(src).as_posix()[len("src/"):].rsplit(".", 1)[0]
    unit_funcs = unit_functions(unit)

    elf = Elf(path.read_bytes())
    secs = elf.sections
    syms = elf.symtab.symbols
    weaken_inline_copies(syms)
    alloc = {i for i, s in enumerate(secs) if s.sh_flags & 2}  # SHF_ALLOC
    code = {i for i in alloc if secs[i].sh_flags & 4}
    relocs = {}
    for r in secs:
        if isinstance(r, RelocationRecord):
            relocs.setdefault(r.sh_info, []).extend(r.relocations)

    # A template class's vtable (and any other weak data object: 3.0b52 binds them 13, which
    # weaken_inline_copies() made WEAK) is emitted in every object that needs it; the original
    # linker kept the first copy. While the unit's section of that kind is assembly (a piece
    # asm/data/UNIT_vtables.*.s, UNIT_data..., placed before the C's own section), that
    # assembly (this unit's or another's) supplies the copy, so this one is dropped like a weak
    # function the unit does not have. Once that kind is C it is kept as before; the data-move
    # lane decides which unit owns each template vtable (lane alch4).
    asm_kinds = {"." + f.name[len(Path(unit).name) + 1:].split(".")[0]
                 for f in (ROOT / "asm" / "data").glob(unit + "_*.s")}
    # A function the unit still has as INCLUDE_ASM whose name cannot be a file name (a template
    # member: its file func_XXXXXXXX.s defines the mangled name) has a stub named after the
    # file; the stub takes the mangled name, which the other files' assembly uses. When the C
    # instantiates the template too, its weak copy duplicates the stub: dropped, and its
    # symbol made an undefined reference to the stub (lane alch4).
    # (mwccgap sometimes gives the stub the mangled name as a second symbol already.)
    by_stem = {stem: g for g, stem in asm_stub_aliases(unit).items()}
    stub_names = {s.name for s in syms if s.st_shndx in code and s.bind == 1 and s.type == 2}
    dup = {g for stem, g in by_stem.items() if stem in stub_names}
    # A weak copy whose name an INCLUDE_ASM stub of this unit defines (GLOBAL) duplicates
    # that stub: MWCC emits its own copy after the first C caller while the original's copy
    # (first user still assembly) stays INCLUDE_ASM. The Metrowerks linker kept one copy; this
    # one is dropped and its symbol made an undefined reference to the stub, so the C callers'
    # relocations reach the assembly copy (lane deadcopy1).
    dup |= {s.name for s in syms if s.st_shndx in code and s.bind == STB_WEAK and s.type == 2
            and s.name in stub_names}
    # The stub keeps its func_XXXXXXXX name as well (ivt4): game C that calls a template member
    # by that name (game_31DE60's func_00106D50, game_317E20's func_00105460: the mangled name
    # holds `<`, so C cannot spell it) links whether or not this unit's C has a weak copy.
    # The mangled name is defined at the stub below, after the copy is dropped.
    stub_alias = {by_stem[s.name]: s for s in syms
                  if s.st_shndx in code and s.bind == 1 and s.type == 2 and s.name in by_stem
                  and by_stem[s.name] not in stub_names}

    def dropped_weak_data(s):
        return (s.bind == STB_WEAK and s.type == 1 and s.st_shndx in alloc
                and s.st_shndx not in code and secs[s.st_shndx].name in asm_kinds)

    def known(s):
        if s.st_shndx in code:
            return s.type == 2 and s.name in unit_funcs and not (s.bind == STB_WEAK and s.name in dup)
        if dropped_weak_data(s):
            return False
        return s.name in names or NAME_ADDR.match(s.name) is not None

    keep = {s.st_shndx for s in syms if s.st_shndx in alloc and s.name and known(s)}
    keep |= {i for i in alloc if secs[i].name == ".ctor"}
    todo = list(keep)
    while todo:
        for rel in relocs.get(todo.pop(), ()):
            sym = syms[rel.symbol_index]
            target = sym.st_shndx
            if target not in alloc or target in keep:
                continue
            if sym.bind == 2 and sym.type == 2 and (sym.name not in unit_funcs or sym.name in dup):  # STB_WEAK function
                continue
            if dropped_weak_data(sym):
                continue
            keep.add(target)
            todo.append(target)

    check_dropped_copies(src, secs, syms, relocs, code - keep, by_stem)
    dead_name = elf.add_sh_symbol(".dead")
    for i in alloc:
        if i not in keep:
            secs[i].sh_name = dead_name
    # A dropped out-of-line inline or template copy (for example igRef<T>'s destructor) can be
    # defined, global, in several objects; make the dropped copies weak so GNU ld doesn't
    # report a multiple definition for sections it discards anyway.
    for s in syms:
        if s.st_shndx in alloc and s.st_shndx not in keep and s.bind != 0:
            s.st_info = (2 << 4) | s.type
            s.bind = 2
            if s.name in dup:            # the stub of that name defines it
                s.st_shndx, s.st_value, s.st_size = 0, 0, 0
    # The mangled name of a stub that only has its file name: the symbol of that name (the
    # dropped weak copy, or an undefined reference) is defined at the stub, GLOBAL; without
    # one, a second symbol is added. Both names then point at the same assembly.
    for name, stub in stub_alias.items():
        alias = next((s for s in syms if s.name == name and s.bind != 0), None)
        if alias is None:
            alias = copy.copy(stub)
            alias.name = name
            alias.st_name = elf.strtab.add_symbol(name)
            elf.symtab.add_symbol(alias)
        alias.st_info = (1 << 4) | 2     # GLOBAL FUNC
        alias.bind, alias.type = 1, 2
        alias.st_shndx, alias.st_value, alias.st_size = stub.st_shndx, stub.st_value, stub.st_size
    path.write_bytes(elf.pack())


RELOC_FIELD = {4: 0x03FFFFFF, 5: 0xFFFF, 6: 0xFFFF, 7: 0xFFFF}  # R_MIPS_26, HI16, LO16, GPREL16
GAME_TEXT_START = 0x2A7270  # the game's own code; below it the runtime, libraries and SDK


def check_dropped_copies(src, secs, syms, relocs, dropped, by_stem):
    """Stop the build when dead_strip() drops a weak function copy that is not a true duplicate.

    A dropped copy stands for the original's copy at the address its name has (config/
    symbol_addrs.txt, or the func_XXXXXXXX stem of the INCLUDE_ASM stub it duplicates): this
    unit's assembly or an earlier unit's. Its bytes, with each relocated field masked (the
    jal target, %hi/%lo/%gp_rel, a whole word otherwise), must equal the original's there.
    A copy whose name has no address (nothing references it, or the link fails) is skipped,
    and so is a game unit's copy of a library inline kept below the game's code
    (GAME_TEXT_START): the game's compiler (2.3) emits other code for it than the library's,
    and the linker kept the library's copy anyway (game_317E20's `__ct__11igMatrix44fFv`,
    0x1999F0, differs at +0x10)."""
    if not IMAGE.exists():
        return
    game = Path(src).as_posix().startswith("src/game/")
    stem_of = {g: stem for stem, g in by_stem.items()}
    addrs, image = None, None
    for s in syms:
        if s.st_shndx not in dropped or s.bind != STB_WEAK or s.type != 2 or not s.st_size:
            continue
        if addrs is None:
            addrs, image = symbol_addresses(), IMAGE.read_bytes()
        vram = addrs.get(s.name)
        if vram is None and s.name in stem_of:
            m = NAME_ADDR.match(stem_of[s.name])
            vram = int(m.group(1), 16) if m else None
        if vram is None or not (IMAGE_DATA[0] <= vram and vram + s.st_size <= IMAGE_DATA[1]) \
                or (game and vram < GAME_TEXT_START):
            continue
        ours = bytearray(secs[s.st_shndx].data[s.st_value:s.st_value + s.st_size])
        orig = bytearray(image[vram - 0x100000 + 0x80:][:s.st_size])
        for rel in relocs.get(s.st_shndx, ()):
            off = rel.r_offset - s.st_value
            if 0 <= off < len(ours) - 3:
                keep = ~RELOC_FIELD.get(rel.reloc_type, 0xFFFFFFFF) & 0xFFFFFFFF
                for buf in (ours, orig):
                    word = int.from_bytes(buf[off:off + 4], "little") & keep
                    buf[off:off + 4] = word.to_bytes(4, "little")
        if ours != orig:
            off = next(i for i in range(len(ours)) if ours[i] != orig[i]) & ~3
            raise SystemExit(f"{src}: weak copy {s.name} is dropped as a duplicate of the original's"
                             f" copy at 0x{vram:X}, but its code differs at +0x{off:X} (relocations"
                             f" masked). Not a true duplicate: give it its own address or fix the C.")


STB_WEAK = 2
STB_MW_INLINE = 13  # STB_LOPROC: MWCC 2.3-991202's binding for an out-of-line inline copy


def weaken_inline_copies(syms):
    """Give MWCC's out-of-line inline copies the binding the Metrowerks linker gave them.

    MWCC 2.3-991202 (the game's compiler) binds the out-of-line copy of an inline function
    with 13, a processor-specific binding (3.0b38 binds such a copy WEAK). GNU ld reads 13
    as GLOBAL: two objects with a copy of one inline function fail the link with "multiple
    definition", and dead_strip()'s rule for a weak function the unit does not have would
    not see the copy. The Metrowerks linker kept one copy of each, which is what WEAK means
    to GNU ld, so binding 13 becomes WEAK. dead_strip() calls this first, so mipsfn's mirror
    of it (kept_sections()) sees the same bindings."""
    for s in syms:
        if s.bind == STB_MW_INLINE:
            s.st_info = (STB_WEAK << 4) | s.type
            s.bind = STB_WEAK


# The Metrowerks linker places each data object at a minimum alignment that GNU ld does not
# know about. Files in these folders get it by raising their sections' alignment.
DATA_ALIGN_DIRS = ("src/zlib/", "src/libpng/", "src/alchemy/", "src/game/game_340C20")
# .lit4/.lit8: the $gp literal pool's 4-byte floats are 4 apart (0x46E6E0, 0x46E6E4...; lane place2)
SMALL_DATA = (".sdata", ".sbss", ".lit4", ".lit8")
DATA_MIN_ALIGN = 8
SMALL_DATA_MIN_ALIGN = 4


def align_data(path):
    """Raise each data object's section to the alignment the Metrowerks linker gave it.

    MWCC aligns a data section by its size (1, 2, 4, 8 or 16). In the image every object of
    .data, .rodata, .bss and .vtables starts at least 8-aligned (zlib's and libpng's 4-byte
    objects take 8 bytes; Alchemy's 4-byte _Meta pointers in .bss are 8 apart), and every
    small-data object (.sdata, .sbss) at least 4-aligned (Alchemy's one-byte module-init flags
    are 4 apart: 0x46E808, 0x46E80C; 0x46EA60, 0x46EA64). Code (.text, .init) keeps its own
    alignment, and so does .ctor, whose 4-byte entries are 4 apart."""
    from mwccgap.elf import Elf

    elf = Elf(path.read_bytes())
    changed = False
    for sec in elf.sections:
        if not sec.sh_flags & 2 or sec.sh_flags & 4 or sec.name == ".ctor":  # not ALLOC, or code
            continue
        least = SMALL_DATA_MIN_ALIGN if sec.name in SMALL_DATA else DATA_MIN_ALIGN
        if sec.sh_addralign < least:
            sec.sh_addralign = least
            changed = True
    if changed:
        path.write_bytes(elf.pack())


# --- objdiff base objects: the original's names for data whose contents match -------------

IMAGE = ROOT / "orig" / "SLUS_209.40"
IMAGE_DATA = (0x100000, 0x46E800)  # vram of the loaded bytes; .sbss and .bss follow
IMAGE_BSS = (0x46E800, 0x50AB80)
NAME_ADDR = re.compile(r"^(?:D|func|jtbl|jlabel|lbl)_([0-9A-F]{6,8})$")
ASM_INSN = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(.*)")
ASM_REF = re.compile(r"%(hi|lo|gp_rel)\((\"[^\"]+\"|[\w.$@]+)(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?\)")
R_MIPS_32, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16 = 2, 5, 6, 7
ASM_KIND = {"hi": R_MIPS_HI16, "lo": R_MIPS_LO16, "gp_rel": R_MIPS_GPREL16}
R_MIPS_LITERAL = 8
LIT_KINDS = (".lit4", ".lit8")  # MWCC's $gp float literals, one section per literal (lane place2)
SHARED_DATA_UNITS = ("game/",)  # data in shared pieces asm/data/data_XXXXXX (place_data)
# Alchemy's PS2 layer (units alchemy_23DC20 .. alchemy_261EF0): its .rodata (switch tables) is
# in the shared piece data_43AF20, so a C function's table is placed there too (lane ps2l14).
SHARED_DATA_RANGE = ("alchemy/alchemy_23DC20", "alchemy/alchemy_261EF0")
SHARED_KINDS = (".data", ".rodata", ".bss", ".sdata", ".sbss")


def shares_data(unit):
    """Whether a unit with no data pieces of its own has its data in the shared pieces."""
    return unit.startswith(SHARED_DATA_UNITS) or SHARED_DATA_RANGE[0] <= unit <= SHARED_DATA_RANGE[1]


def asm_kind(rel):
    """A relocation's type as the assembly spells it. MWCC marks the load of a $gp float literal
    (.lit4, .lit8) R_MIPS_LITERAL; it is the same $gp-relative field as R_MIPS_GPREL16, which
    the disassembly writes %gp_rel (lane place2)."""
    return R_MIPS_GPREL16 if rel.reloc_type == R_MIPS_LITERAL else rel.reloc_type


def symbol_table():
    """name -> vram from config/*.txt (name = 0xADDR;), in file order (plain dict)."""
    addrs = {}
    for f in ("functions_seed.txt", "vu1_symbols.txt", "symbol_addrs.txt"):
        p = ROOT / "config" / f
        if p.exists():
            for line in p.read_text().splitlines():
                m = re.match(r"\s*([^\s=]+)\s*=\s*(0x[0-9A-Fa-f]+)", line)
                if m:
                    addrs[m.group(1)] = int(m.group(2), 16)
    return addrs


def symbol_addrs_names():
    """The names config/symbol_addrs.txt defines (dead_strip's view of it)."""
    names = set()
    for line in SYMBOL_ADDRS.read_text().splitlines():
        line = line.split("//")[0].strip()
        if "=" in line:
            names.add(line.split("=")[0].strip())
    return names


# What this compile read from the symbol files (tools5): {(kind, key): answer}, kind "n" a
# name's vram in symbol_table(), "s" a name's presence in symbol_addrs_names(), "a" the first
# name symbol_table() gives an address. write_depfile() saves it as OUT.syms; configure.py
# answers the same questions against the current files (sym_answers) and rewrites
# build/split/UNIT.syms, on which the unit's compiles depend instead of the whole file, only
# when an answer changed.
SYM_READS = {}


class _ReadLog(dict):
    """A symbol_table() that records each name looked up, and its answer."""
    def _log(self, name):
        SYM_READS.setdefault(("n", name), dict.get(self, name))

    def get(self, name, default=None):
        self._log(name)
        return dict.get(self, name, default)

    def __contains__(self, name):
        self._log(name)
        return dict.__contains__(self, name)

    def __getitem__(self, name):
        self._log(name)
        return dict.__getitem__(self, name)

    def setdefault(self, name, default=None):
        self._log(name)
        return dict.setdefault(self, name, default)


class _NameLog(set):
    def __contains__(self, name):
        hit = set.__contains__(self, name)
        SYM_READS.setdefault(("s", name), hit)
        return hit


class _AddrLog(dict):
    def get(self, addr, default=None):
        SYM_READS.setdefault(("a", addr), dict.get(self, addr))
        return dict.get(self, addr, default)


def symbol_addresses():
    """name -> vram from config/*.txt (name = 0xADDR;), plus the address in splat's own names.
    Lookups are recorded in SYM_READS; iterate with names_by_address() instead of items()."""
    return _ReadLog(symbol_table())


def names_by_address(table=None):
    """vram -> the first name symbol_table() gives it (lookups recorded)."""
    out = _AddrLog()
    for n, a in dict.items(table if table is not None else symbol_table()):
        out.setdefault(a, n)
    return out


def sym_answers(reads, table=None, names=None):
    """The current answers to recorded reads [(kind, key)], as {(kind, key): answer}."""
    table = symbol_table() if table is None else table
    names = symbol_addrs_names() if names is None else names
    by_addr = {}
    for n, a in table.items():
        by_addr.setdefault(a, n)
    look = {"n": table.get, "s": lambda k: k in names, "a": by_addr.get}
    return {(k, key): look[k](key) for k, key in reads}


def write_sym_reads(out):
    lines = sorted(f"{k}\t{key:#x}\t{v}" if k == "a" else f"{k}\t{key}\t{v}" for (k, key), v in SYM_READS.items())
    Path(out + ".syms").write_text("".join(l + "\n" for l in lines), encoding="utf-8")


def read_sym_reads(path):
    """OUT.syms as {(kind, key): answer as text}, or None if missing."""
    try:
        text = Path(path).read_text(encoding="utf-8")
    except OSError:
        return None
    out = {}
    for line in text.splitlines():
        k, key, v = line.split("\t")
        out[(k, int(key, 16) if k == "a" else key)] = v
    return out


_ASM_REFS = {}


def asm_refs(unit, func):
    """The %hi/%lo/%gp_rel operands of one original function, in order:
    [(offset in the function, relocation type, symbol name, addend)], or None if no asm."""
    if (unit, func) not in _ASM_REFS:    # name_data_refs asks once per pass (tools5)
        _ASM_REFS[(unit, func)] = _asm_refs(unit, func)
    return _ASM_REFS[(unit, func)]


def _asm_refs(unit, func):
    for d in ("nonmatchings", "matchings"):
        p = ROOT / "asm" / d / unit / f"{func}.s"
        if p.exists():
            break
    else:
        return None
    refs, start = [], None
    for line in p.read_text(errors="replace").splitlines():
        m = ASM_INSN.search(line)
        if not m:
            continue
        vram = int(m.group(1), 16)
        start = vram if start is None else start
        for kind, name, add in ASM_REF.findall(m.group(2)):
            refs.append((vram - start, ASM_KIND[kind], name.strip('"'), int(add, 0) if add else 0))
    return refs


C_SECTION_ENTRY = re.compile(r"\{\s*start:\s*(0x[0-9A-Fa-f]+),\s*type:\s*\.data,\s*name:\s*(\S+),"
                             r"\s*linker_section:\s*(\.init|\.ctor)\s*\}")


def static_init_vrams(unit):
    """{'.init': vram, '.ctor': vram} of a unit whose static initialiser comes from C (lane
    sinit2): the vram of its `.init` and `.ctor` subsegments in config/main.yaml, once the
    unit has no `_init` assembly piece (asm/data/UNIT_init.data.s). Empty otherwise, so a unit
    whose `__sinit` is still assembly is handled as before."""
    if list((ROOT / "asm" / "data").glob(unit + "_init.*s")):
        return {}
    out = {}
    for m in C_SECTION_ENTRY.finditer((ROOT / "config" / "main.yaml").read_text()):
        if m.group(2) == unit:
            out[m.group(3)] = int(m.group(1), 16) + 0x100000 - 0x80
    return out if ".init" in out else {}


def name_data_refs(path, src, placement=None):
    """Give the data a decompiled function uses the original's names, where the contents match.

    objdiff compares a relocation by its target's name and addend. The original's functions
    (the target object) name their data D_XXXXXXXX (or a name from config/symbol_addrs.txt);
    the C object names its literals @123 and its statics their own names, and holds the data
    itself. For every %hi/%lo/%gp_rel relocation of a function to data defined in this object,
    paired with the original function's operand at the same place, the object's data (its
    whole section: MWCC gives each object its own) is compared with the original image at the
    address the original operand points to, through every pointer inside it (string tables,
    jump tables). If it matches, the relocation is pointed at a weak symbol with the original's
    name, defined where the original's label falls in our data, with the original's addend, so
    objdiff shows the operand as equal (it pairs a weak definition with the target's undefined
    name) and tools that follow relocations still reach the data; if not, it keeps its own
    name and objdiff shows the difference. A function whose literals are wrong therefore never
    scores 100% with name/address relocation diffs (objdiff.json).

    Relocations on extern symbols are named the same way, by address: a struct at one symbol
    reaches the original's D_ labels as symbol + member offset (view_pairs below).

    With `placement` (a dict, place_data() below) nothing is renamed or written: it receives
    {data section index: vram} for what the same comparison proved."""
    from mwccgap.elf import Elf, RelocationRecord, Symbol

    unit = Path(src).as_posix()
    if not unit.startswith("src/") or not IMAGE.exists():
        return
    unit = unit[len("src/"):].rsplit(".", 1)[0]
    elf = Elf(path.read_bytes())
    secs, syms = elf.sections, elf.symtab.symbols
    rels = {}
    for r in secs:
        if isinstance(r, RelocationRecord):
            rels.setdefault(r.sh_info, []).extend(r.relocations)
    image = IMAGE.read_bytes()
    addrs = symbol_addresses()
    # A static initialiser from C (`__sinit_FILE.c`, in .init) is at the unit's .init address.
    sinit_at = static_init_vrams(unit)
    if sinit_at:
        addrs.setdefault(f"__sinit_{Path(src).name}", sinit_at[".init"])

    def addr_of(name):
        if name in addrs:
            return addrs[name]
        m = NAME_ADDR.match(name)
        return int(m.group(1), 16) if m else None

    def is_data(i):
        return 0 < i < len(secs) and secs[i].sh_flags & 2 and not secs[i].sh_flags & 4

    def func_vram(i):  # vram of a text section's function, by its name
        for s in syms:
            if s.st_shndx == i and s.type == 2:
                return addr_of(s.name)
        return None

    placed = {}  # data section -> vram it was matched at

    def section_matches(i, vram):
        if i in placed:
            return placed[i] == vram
        placed[i] = vram
        sec = secs[i]
        size = sec.sh_size
        if sec.sh_type == 8 or (vram >= IMAGE_BSS[0] and zero_template(i)):  # SHT_NOBITS: .bss, .sbss
            ok = IMAGE_BSS[0] <= vram and vram + size <= IMAGE_BSS[1]
        elif not (IMAGE_DATA[0] <= vram and vram + size <= IMAGE_DATA[1]):
            ok = False
        else:
            orig = image[vram - 0x100000 + 0x80:][:size]
            mine = bytearray(sec.data[:size])
            ok = True
            for rel in rels.get(i, ()):
                o = rel.r_offset
                if rel.reloc_type != R_MIPS_32 or o + 4 > size:
                    ok = False
                    break
                want = int.from_bytes(orig[o:o + 4], "little")
                add = int.from_bytes(mine[o:o + 4], "little")
                ok = ok and target_matches(syms[rel.symbol_index], add, want)
                mine[o:o + 4] = orig[o:o + 4]
            ok = ok and bytes(mine) == orig
        if not ok:
            del placed[i]
        return ok

    def zero_template(i):
        """An anonymous (@NNN) .data object of zeros with no relocations, the template of a
        local aggregate initialiser of zeros (`s8 heights[8] = {0};`). Our 2.3 build puts every
        template in .data; the game's put the all-zero ones in .bss (D_005033A8, D_004FDFD8;
        lane tmpl1), so where the original's operand points decides (place_data turns one
        placed in .bss into a .bss section)."""
        sec = secs[i]
        return (sec.name == ".data" and not rels.get(i) and not any(sec.data[:sec.sh_size])
                and any(s.st_shndx == i and s.name.startswith("@") for s in syms))

    def target_matches(sym, add, want):  # does sym + add point at vram `want` in the original?
        if sym.st_shndx == 0:
            a = addr_of(sym.name)
            return a is not None and a + add == want
        off = sym.st_value + add
        if is_data(sym.st_shndx):
            return section_matches(sym.st_shndx, want - off)
        if secs[sym.st_shndx].sh_flags & 4:
            base = func_vram(sym.st_shndx)
            return base is not None and base + off == want
        return False

    def view_pairs(mine, refs, pairs, code):
        """Pair the relocations through an extern struct: symbol + member offset reaches an
        address, and the original's operand at that address names it. A %hi may belong to a
        %lo past a branch (`lui` in a delay slot), not to the next %lo of the symbol, so it is
        tried with each %lo of the symbol, the next on its register first. An operand with an
        offset that its place doesn't explain (a function not exact yet) takes the original's
        operand of that kind at the same address, wherever that is. Returns the pairs and the
        ids of the %hi relocations proved here."""
        at_place = {id(r): ref for r, ref in pairs}
        word_at = lambda r: int.from_bytes(code[r.r_offset:r.r_offset + 4], "little")
        signed = lambda r: (word_at(r) & 0xFFFF) - ((word_at(r) & 0x8000) << 1)
        reaches = lambda ref: None if addr_of(ref[2]) is None else addr_of(ref[2]) + ref[3]
        out, proved = [], set()
        for rel in mine:
            ref = at_place.get(id(rel))
            sym = syms[rel.symbol_index]
            base = addr_of(sym.name) if sym.st_shndx == 0 else None
            if base is not None:
                if rel.reloc_type == R_MIPS_HI16:
                    mates = [r for r in mine if r.reloc_type == R_MIPS_LO16
                             and r.symbol_index == rel.symbol_index]
                    rt = (word_at(rel) >> 16) & 31
                    # Those on the lui's register first, then the next ones (the sort is stable).
                    mates.sort(key=lambda r: ((word_at(r) >> 21) & 31 != rt, r.r_offset <= rel.r_offset))
                    offsets = [((word_at(rel) & 0xFFFF) << 16) + signed(r) for r in mates]
                else:
                    offsets = [signed(rel)]
                values = [base + o for o in offsets]
                if ref is None or reaches(ref) not in values:
                    if offsets and offsets[0]:
                        ref = next((r for r in refs if r[1] == rel.reloc_type
                                    and reaches(r) == values[0]), ref)
                if ref is not None and rel.reloc_type == R_MIPS_HI16 and reaches(ref) in values:
                    proved.add(id(rel))
            if ref is not None:
                out.append((rel, ref))
        return out, proved

    new_syms = {}
    changed = False
    for fsym in syms:
        if fsym.type != 2 or fsym.st_shndx == 0 or fsym.st_shndx not in rels:
            continue
        refs = asm_refs(unit, fsym.name)
        if not refs:
            continue
        text = secs[fsym.st_shndx]
        code = bytearray(text.data)
        mine = sorted((r for r in rels[fsym.st_shndx] if asm_kind(r) in ASM_KIND.values()),
                      key=lambda r: r.r_offset)
        if [asm_kind(r) for r in mine] == [k for _, k, _, _ in refs]:
            pairs = list(zip(mine, refs))
        else:
            at = {(o, k): (o, k, n, a) for o, k, n, a in refs}
            pairs = [(r, at[(r.r_offset, asm_kind(r))]) for r in mine if (r.r_offset, asm_kind(r)) in at]
        pairs, view_hi = view_pairs(mine, refs, pairs, code)
        for rel, (_, kind, name, add) in pairs:
            sym = syms[rel.symbol_index]
            extern = sym.st_shndx == 0 and sym.name != name  # another name for the same address?
            if not is_data(sym.st_shndx) and not extern:
                continue
            word = int.from_bytes(code[rel.r_offset:rel.r_offset + 4], "little")
            imm = word & 0xFFFF
            mine_add = imm << 16 if kind == R_MIPS_HI16 else imm - ((imm & 0x8000) << 1)
            if kind == R_MIPS_HI16:  # the full addend comes with the next %lo of the same symbol
                lo = next((r for r in mine if r.r_offset > rel.r_offset and r.reloc_type == R_MIPS_LO16
                           and r.symbol_index == rel.symbol_index), None)
                if lo is not None:
                    li = int.from_bytes(code[lo.r_offset:lo.r_offset + 4], "little") & 0xFFFF
                    mine_add += li - ((li & 0x8000) << 1)
            want = addr_of(name)
            if want is None:
                continue
            if not target_matches(sym, mine_add, want + add) and not (
                    extern and id(rel) in view_hi):
                continue
            if placement is not None:
                continue
            # The original's label sits at this place of our object: define it there, weak (objdiff
            # pairs a weak definition with the target's undefined name; the data stays reachable
            # through the relocation for tools that follow it), or undefined if it falls before
            # or the data is not ours (`D_00486FD0 + 0x118` written for the original's `D_004870E8`).
            place = (sym.st_shndx, sym.st_value + mine_add - add)
            if extern or place[1] < 0:
                place = (0, 0)
            if name not in new_syms and sym.name == name and place == (sym.st_shndx, sym.st_value):
                new_syms[name] = (rel.symbol_index, place)  # already so named (split_literal_copies)
            if name not in new_syms:
                s = Symbol(0, place[1], 0, (2 << 4 | 1) if place[0] else 1 << 4, 0, place[0])
                s.name = name
                new_syms[name] = (elf.add_symbol(s, force=True), place)
            if new_syms[name][1] != place:
                continue
            rel.symbol_index = new_syms[name][0]
            rel.reloc_type = asm_kind(rel)  # objdiff compares the type too (lane place2)
            rel.r_info = (rel.symbol_index << 8) | rel.reloc_type
            imm = ((add + 0x8000) >> 16) & 0xFFFF if kind == R_MIPS_HI16 else add & 0xFFFF
            code[rel.r_offset:rel.r_offset + 4] = ((word & ~0xFFFF) | imm).to_bytes(4, "little")
            changed = True
        text.data = bytes(code)
    if placement is not None:
        for s in syms:  # a named object is at its own address, whatever the code around it says
            if s.st_shndx and is_data(s.st_shndx) and s.bind != 0 and addr_of(s.name) is not None:
                section_matches(s.st_shndx, addr_of(s.name) - s.st_value)
        # A static initialiser from C (lane sinit2). The original's is data with no relocations
        # (the unit's .init words in the image), so its %hi/%lo pairs are read from the words at
        # the places of ours: each `lui`/`addiu` (or `sw`) pair our .init relocates to its own
        # data (the anonymous 12-byte registration blocks __register_global_object takes) gives
        # that data's address. A pair whose instructions differ from the original's proves
        # nothing. The .ctor entry is at the unit's .ctor address.
        word = lambda buf, o: int.from_bytes(buf[o:o + 4], "little")
        signed = lambda w: (w & 0xFFFF) - ((w & 0x8000) << 1)
        for i, sec in enumerate(secs):
            if sec.name == ".ctor" and ".ctor" in sinit_at:
                section_matches(i, sinit_at[".ctor"])
            if sec.name != ".init" or not sinit_at or i not in rels:
                continue
            code = sec.data
            orig = image[sinit_at[".init"] - 0x100000 + 0x80:][:len(code)]
            mine = sorted(rels[i], key=lambda r: r.r_offset)
            for rel in mine:
                sym = syms[rel.symbol_index]
                if rel.reloc_type != R_MIPS_HI16 or not is_data(sym.st_shndx):
                    continue
                lo = next((r for r in mine if r.r_offset > rel.r_offset and r.reloc_type == R_MIPS_LO16
                           and r.symbol_index == rel.symbol_index), None)
                if lo is None or any(word(code, r.r_offset) >> 16 != word(orig, r.r_offset) >> 16
                                     for r in (rel, lo)):
                    continue
                add = ((word(code, rel.r_offset) & 0xFFFF) << 16) + signed(word(code, lo.r_offset))
                want = ((word(orig, rel.r_offset) & 0xFFFF) << 16) + signed(word(orig, lo.r_offset))
                target_matches(sym, add, want)
        placement.update(placed)
        return
    if changed:
        path.write_bytes(elf.pack())


def place_data(path, src):
    """Name each data section the unit's assembly piece holds in the image .cplace.KIND.VRAM.

    While a unit's section of a kind is an assembly piece (asm/data/UNIT_kind...), tools/link.py
    (tools/data_place.py) cuts the sections so named out of the piece and puts them there, so a
    function's own data links from C at its original address with the rest still assembly.
    The addresses are the ones name_data_refs() proves by comparing bytes through relocations.
    A kept section with no proved address stops the build: the C can't be linked yet."""
    from mwccgap.elf import Elf

    unit = Path(src).as_posix()[len("src/"):].rsplit(".", 1)[0]
    asm_kinds = {"." + f.name[len(Path(unit).name) + 1:].split(".")[0]
                 for f in (ROOT / "asm" / "data").glob(unit + "_*.s")}
    split_literal_copies(path, src)
    elf = Elf(path.read_bytes())
    # $gp float literals live in the program's one literal pool, an assembly piece shared by
    # all units (asm/data/data_46E620...): placed there too, whatever the unit. A game unit
    # with no data pieces of its own has its data in the shared pieces (asm/data/data_XXXXXX,
    # bss_XXXXXX): every kept data section of it is placed (lane place2).
    shared = not asm_kinds and shares_data(unit)
    wanted = [i for i, s in enumerate(elf.sections) if s.sh_flags & 2 and not s.sh_flags & 4
              and (s.name in asm_kinds or s.name in LIT_KINDS or (shared and s.name in SHARED_KINDS))
              and s.sh_size]
    if not wanted:
        return
    placement = {}
    name_data_refs(path, src, placement)
    missing = [i for i in wanted if i not in placement]
    if missing:
        from mwccgap.elf import RelocationRecord
        syms = elf.symtab.symbols
        users = {}  # data section -> the functions whose code refers to it
        for r in elf.sections:
            if isinstance(r, RelocationRecord) and elf.sections[r.sh_info].sh_flags & 4:
                fn = next((s.name for s in syms if s.st_shndx == r.sh_info and s.type == 2), "?")
                for rel in r.relocations:
                    users.setdefault(syms[rel.symbol_index].st_shndx, set()).add(fn)
        for i in missing:
            names = [s.name for s in syms if s.st_shndx == i and s.name]
            used = ",".join(sorted(users.get(i, ()))) or "-"
            print(f"cc.py: {src}: {elf.sections[i].name} {names} ({elf.sections[i].sh_size:#x} bytes): "
                  f"no address in the original (contents differ, or nothing refers to it); used by {used}",
                  file=sys.stderr)
        path.unlink()
        sys.exit(1)
    pool_literal_symbols(elf, [i for i in wanted if elf.sections[i].name in LIT_KINDS], placement)
    for i in wanted:
        sec = elf.sections[i]
        if sec.name == ".data" and placement[i] >= IMAGE_BSS[0]:
            # An all-zero template the original has in .bss (name_data_refs, zero_template):
            # made a .bss section, as the game's compiler emitted it (lane tmpl1).
            from mwccgap.elf import BssSection, SHT_NOBITS
            sec.__class__ = BssSection
            sec.sh_type, sec.sh_flags, sec.name = SHT_NOBITS, 3, ".bss"  # SHF_WRITE | SHF_ALLOC
        sec.sh_name = elf.add_sh_symbol(f".cplace.{sec.name[1:]}.{placement[i]:08X}")
    path.write_bytes(elf.pack())


def split_literal_copies(path, src):
    """Give a $gp literal one section per pool copy its users load (lane units5).

    The original's literal pool was built by the linker and holds some values twice:
    func_001D62A0 loads 5e-07f from D_0046E6A4 and func_001D6A40, in the same unit, from
    D_0046E714. The two copies' users interleave and both have users in other files, so the
    copies are not one per file. MWCC gives the object one .lit4 section per value, which can
    take only one address. Here a literal section whose loads name different pool addresses
    in the original's assembly (paired as name_data_refs() pairs them) is copied once per
    further address, each copy with a WEAK global named after its address (as
    pool_literal_symbols() names them), and those loads are moved to their copy. A copy is
    made only where the image holds the section's bytes, so nothing is placed wrong."""
    from mwccgap.elf import Elf, RelocationRecord, Section, Symbol

    unit = Path(src).as_posix()
    if not unit.startswith("src/") or not IMAGE.exists():
        return
    unit = unit[len("src/"):].rsplit(".", 1)[0]
    elf = Elf(path.read_bytes())
    secs, syms = elf.sections, elf.symtab.symbols
    lits = {i for i, s in enumerate(secs) if s.name in LIT_KINDS and s.sh_size}
    if not lits:
        return
    image = IMAGE.read_bytes()
    addrs = symbol_addresses()
    by_addr = names_by_address(addrs)
    rels = {}
    for r in secs:
        if isinstance(r, RelocationRecord):
            rels.setdefault(r.sh_info, []).extend(r.relocations)
    wants = {}  # literal section -> {pool address: [relocations]}
    for fsym in syms:
        if fsym.type != 2 or fsym.st_shndx == 0 or fsym.st_shndx not in rels:
            continue
        refs = asm_refs(unit, fsym.name)
        if not refs:
            continue
        mine = sorted((r for r in rels[fsym.st_shndx] if asm_kind(r) in ASM_KIND.values()),
                      key=lambda r: r.r_offset)
        if [asm_kind(r) for r in mine] == [k for _, k, _, _ in refs]:
            pairs = list(zip(mine, refs))
        else:
            at = {(o, k): (o, k, n, a) for o, k, n, a in refs}
            pairs = [(r, at[(r.r_offset, asm_kind(r))]) for r in mine if (r.r_offset, asm_kind(r)) in at]
        for rel, (_, kind, name, add) in pairs:
            sym = syms[rel.symbol_index]
            if sym.st_shndx not in lits or sym.st_value or kind != R_MIPS_GPREL16:
                continue
            m = NAME_ADDR.match(name)
            want = addrs.get(name, int(m.group(1), 16) if m else None)
            if want is not None:
                wants.setdefault(sym.st_shndx, {}).setdefault(want + add, []).append(rel)
    changed = False
    for i, by_want in wants.items():
        data = bytes(secs[i].data[:secs[i].sh_size])
        same = [a for a in by_want if image[a - 0x100000 + 0x80:][:len(data)] == data]
        for a in sorted(same)[1:] if len(same) == len(by_want) else ():
            dup = Section(secs[i].sh_name, secs[i].sh_type, secs[i].sh_flags, 0, 0, secs[i].sh_size,
                          secs[i].sh_link, secs[i].sh_info, secs[i].sh_addralign,
                          secs[i].sh_entsize, data)
            dup.name = secs[i].name
            k = elf.add_section(dup)
            s = Symbol(0, 0, len(data), (STB_WEAK << 4) | 1, 0, k)
            s.name = by_addr.get(a, f"D_{a:08X}")
            idx = elf.add_symbol(s, force=True)
            for rel in by_want[a]:
                rel.symbol_index = idx
                rel.r_info = (idx << 8) | rel.reloc_type
            changed = True
    if changed:
        path.write_bytes(elf.pack())


def pool_literal_symbols(elf, lits, placement):
    """Let several units' copies of one pooled $gp literal link to a single copy (lane ivt4).

    CodeWarrior's linker pooled the units' float literals: igLightAttr's 0.6f (alchemy_1027D0)
    and func_001B8F40's (alchemy_1911B0) both load D_0046E6D0. Each placed literal section gets
    a WEAK global symbol named after its pool address (D_XXXXXXXX, or its symbol_addrs name),
    and the loads that reach it through a local symbol at its start go through that name
    instead. tools/data_place.py then keeps the first copy in link order in the pool, checks
    that each later copy has the same bytes, and leaves the later ones out of the script (the
    /DISCARD/ rule drops them); their loads resolve by name to the kept copy. The bytes were
    proved equal to the image's by name_data_refs() before the section got its address."""
    from mwccgap.elf import RelocationRecord, Symbol
    if not lits:
        return
    syms = elf.symtab.symbols
    by_addr = names_by_address()
    for i in lits:
        name = by_addr.get(placement[i], f"D_{placement[i]:08X}")
        idx = next((k for k, s in enumerate(syms) if s.name == name and s.bind != 0), None)
        if idx is None:
            s = Symbol(0, 0, elf.sections[i].sh_size, (STB_WEAK << 4) | 1, 0, i)
            s.name = name
            idx = elf.add_symbol(s, force=True)
        elif syms[idx].st_shndx == 0:  # the unit's assembly names it: define it here
            s = syms[idx]
            s.st_info, s.bind, s.type = (STB_WEAK << 4) | 1, STB_WEAK, 1
            s.st_shndx, s.st_value, s.st_size = i, 0, elf.sections[i].sh_size
        else:
            continue
        for r in elf.sections:
            if not isinstance(r, RelocationRecord):
                continue
            for rel in r.relocations:
                old = syms[rel.symbol_index]
                if old.st_shndx == i and old.bind == 0 and old.st_value == 0:
                    rel.symbol_index = idx
                    rel.r_info = (idx << 8) | rel.reloc_type


STATIC_MANGLING = re.compile(r"^(.+?)__F")


def export_static_functions(path):
    """Give each `static` function the global symbol the original's code links to (lane static1).

    MWCC keeps a0..a3 live across a call only when the callee is a `static` function defined
    earlier in the same file (contributing.md "Rulings", deep2): func_0017F750 calls
    func_0017F610 with its arguments still in a1/a2. A static function compiles to a LOCAL
    symbol, under -lang c++ with its signature appended (func_0017F610__FPUi), while the
    image, objdiff's target and the checkers know it as the global func_0017F610. Here each
    LOCAL FUNC symbol whose name, or whose name before its `__F` signature, is a name in
    config/*.txt (symbol_addresses()) becomes GLOBAL under that name; an undefined symbol of
    the same name (an INCLUDE_ASM caller's reference) is merged into it. The symbol table is
    reordered (locals first, as ELF requires) and every relocation re-pointed. Nothing else
    changes, and an object without such a symbol is not rewritten. The idea of exporting static
    functions after compiling is the Monster Hunter 2 decomp's tools/mwcc_cc.py (CC0)."""
    from mwccgap.elf import Elf, RelocationRecord

    elf = Elf(path.read_bytes())
    syms = elf.symtab.symbols
    addrs = None
    export = {}
    for i, s in enumerate(syms):
        if s.bind != 0 or s.type != 2 or not s.st_shndx:
            continue
        if addrs is None:
            addrs = symbol_addresses()
        m = STATIC_MANGLING.match(s.name)
        name = s.name if s.name in addrs else m.group(1) if m and m.group(1) in addrs else None
        if name:
            export[i] = name
    if not export:
        return
    by_name = {n: i for i, n in export.items()}
    merged = {k: by_name[s.name] for k, s in enumerate(syms)
              if s.bind != 0 and s.st_shndx == 0 and s.name in by_name}
    for i, name in export.items():
        s = syms[i]
        s.name = name
        s.st_name = elf.strtab.add_symbol(name)
        s.bind = 1  # STB_GLOBAL
        s.st_info = (1 << 4) | s.type
    order = [k for k, s in enumerate(syms) if s.bind == 0 and k not in merged]
    order += [k for k, s in enumerate(syms) if s.bind != 0 and k not in merged]
    new_index = {old: new for new, old in enumerate(order)}
    new_index.update({k: new_index[to] for k, to in merged.items()})
    elf.symtab.symbols = [syms[k] for k in order]
    elf.symtab.sh_info = sum(1 for s in elf.symtab.symbols if s.bind == 0)
    for r in elf.sections:
        if isinstance(r, RelocationRecord):
            for rel in r.relocations:
                rel.symbol_index = new_index[rel.symbol_index]
                rel.r_info = (rel.symbol_index << 8) | rel.reloc_type
    path.write_bytes(elf.pack())


FUNC_ALIGN = 16


def pad_text_sections(path, src=None, end=None):
    """Pad each function's .text section to 16 bytes with zero words.

    Metrowerks gives every function its own .text section (16-aligned in the 3.x builds,
    4-aligned in 2.3-991202, the game's reconstructed compiler), but splat's linker script
    places input sections with SUBALIGN(4) (the GNU-as objects of the Sony SDK start
    8-aligned), which would pack a decompiled function against the next one. In the
    Metrowerks regions every function starts 16-aligned with nop padding before it, so
    padding the section reproduces the original layout. (decomp-kit's pad_functions.py
    solves the same problem from the asm files' sizes.)

    The unit's last function is padded no further than the unit's end (`end`, the next
    subsegment's address, from configure.py): the game region's last function,
    func_003D8720, ends at 0x3D8748, where the VU1 microcode follows unpadded. The last
    function is the one of the unit's functions (asm/nonmatchings/UNIT, asm/matchings/UNIT)
    with the highest address (its splat name, or config/*.txt)."""
    from mwccgap.elf import Elf, TextSection

    elf = Elf(path.read_bytes())
    last = None
    if end is not None and src is not None:
        unit = Path(src).as_posix()[len("src/"):].rsplit(".", 1)[0]
        unit_funcs = unit_functions(unit)
        addrs = symbol_addresses()

        def addr(name):
            m = NAME_ADDR.match(name)
            return int(m.group(1), 16) if m else addrs.get(name)

        placed = [(addr(s.name), s.st_shndx) for s in elf.symtab.symbols
                  if s.type == 2 and s.st_shndx and s.name in unit_funcs and addr(s.name) is not None]
        if placed:
            last_addr, last = max(placed)
    # A static initialiser from C (lane sinit2) is padded the same way: each unit's __sinit
    # starts 16-aligned in the original's .init (1DDC30's 0x368 bytes take 0x370).
    sinit = src is not None and bool(static_init_vrams(Path(src).as_posix()[len("src/"):].rsplit(".", 1)[0]))
    changed = False
    for i, section in enumerate(elf.sections):
        if isinstance(section, TextSection) or (sinit and section.name == ".init" and section.sh_type == 1):
            extra = -len(section.data) % FUNC_ALIGN
            if i == last:  # pad no further than the unit's end
                extra = min(extra, max(0, end - last_addr - len(section.data)))
            if extra:
                section.data += bytes(extra)
                changed = True
    if changed:
        path.write_bytes(elf.pack())


if __name__ == "__main__":
    main()
