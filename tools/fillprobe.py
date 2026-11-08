"""Log the delay-slot filler's decisions (MWCC PS2 3.0b52-030722 only) for one function.

    python tools/fillprobe.py SRC FUNC OUTLOG [--src-override FILE]

SRC is compiled as build.ninja compiles its objdiff object, under GDB, with
tools/fillprobe_gdb.py loaded. FUNC is a substring of the function's CodeGen name ("vfunc54",
"func_001466F0"; several with "a|b"). OUTLOG gets, per function:
- "STAGE name blocks=N pred-edges=M" at each CodeGen stage: M drops to 0 when the post-allocation
  branch optimiser (0x4c6d60) changed anything;
- "CHANGE kind in Bn": what that optimiser did (branch-to-jump retarget, jump-to-next removed,
  successor merged);
- per block the filler (0x4c7690) sees: its instructions with flags, the target and fall-through
  heads, the helper results and "NOP" when the slot gets a nop.
See docs/matching-log.md "## dslot2". Uses tools/mwdump.py's helpers (build.ninja, GDB, job object).
"""
import argparse
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(HERE))
import mwdump  # noqa: E402

SHA_3_0B52 = "4a9d1289d2b444e240d79dd7f579eb2c0179f15d191fe51c0ac7d387e6de646c"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("src")
    ap.add_argument("func")
    ap.add_argument("outlog", type=Path)
    ap.add_argument("--src-override", type=Path)
    a = ap.parse_args()
    mwcc, flags = mwdump.ninja_compile(Path(a.src).as_posix())
    if mwdump.sha(mwcc) != SHA_3_0B52:
        sys.exit("fillprobe: the addresses are for 3.0b52-030722 only")
    gdb_exe = mwdump.find_shared(mwdump.GDB_REL)
    log_path = a.outlog.resolve()
    work = log_path.parent
    work.mkdir(parents=True, exist_ok=True)
    inp = a.src
    extra = ["-DNON_MATCHING"]
    if a.src_override:
        inp = a.src_override.resolve().as_posix()
        extra.append(f"-I{Path(a.src).parent.as_posix()}")
    obj = work / (log_path.stem + ".o")
    script = work / (log_path.stem + ".gdb")
    script.write_text("\n".join([
        "set pagination off", "set confirm off", "set breakpoint pending on", "set new-console off",
        f"file {mwdump.gdb_quote(mwcc)}",
        "set args " + " ".join(mwdump.gdb_quote(x) for x in [*flags, *extra, "-o", obj, inp]),
        "starti",
        f"source {(HERE / 'fillprobe_gdb.py').as_posix()}",
        "continue", "quit", ""]))
    env = dict(os.environ, MWCIncludes=str(ROOT / "include"), FILLPROBE_FUNC=a.func,
               FILLPROBE_OUT=str(log_path), PYTHONDONTWRITEBYTECODE="1")
    rc, log = mwdump.Job().run([str(gdb_exe), "--batch", "--nx", "--quiet", "--command", str(script)],
                               600, cwd=ROOT, env=env)
    print(f"fillprobe: GDB status {rc}; log {log_path}")
    if rc:
        print("\n".join(log.splitlines()[-8:]))
    return 1 if rc else 0


if __name__ == "__main__":
    sys.exit(main())
