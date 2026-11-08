#!/usr/bin/env python3
"""Helper of tools/lane/try.sh: put a blocks file into a unit's source, or score it.

    python tools/lane/try.py put UNIT BLOCKS [--only NAME ...] [--guard]
    python tools/lane/try.py score UNIT BLOCKS [-v] [--syms FILE]

UNIT is a source path under src/ without .c (alchemy/alchemy_1C9820). BLOCKS holds blocks, each
starting with a line "//== NAME", NAME being the second argument of the INCLUDE_ASM line the block
replaces. A block whose first line is "#nm" goes in as #ifdef NON_MATCHING / #else INCLUDE_ASM /
#endif. A block named "@head" holds lines (declarations, #include lines) inserted after the last
#include before the first INCLUDE_ASM, each once.

put replaces only a bare INCLUDE_ASM line (not one in a NON_MATCHING #else). --only puts just the
named blocks, --guard puts every block guarded.

score builds the unit's objdiff base object and its expected object and compares each block's
function instruction by instruction (branch targets relative, relocations by symbol, section
offsets and @N numbers dropped). A block named func_ADDR that defines Class::method is looked up
by its mangled prefix; the symbol line for config/symbol_addrs.txt goes to --syms. It prints
"NAME CNAME: EXACT (n vs m)" or "N diff", "exact N" last, and with -v each differing function
side by side. This is a quick look: the objdiff report (gates) is the score that counts.
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
TOOLS = ROOT / "build" / "tools-shared"
EXE = ".exe" if sys.platform == "win32" else ""
VBIN = TOOLS / "venv" / ("Scripts" if sys.platform == "win32" else "bin")
OBJDUMP = str(TOOLS / "binutils" / f"mips-ps2-decompals-objdump{EXE}")
NM = str(TOOLS / "binutils" / f"mips-ps2-decompals-nm{EXE}")
NINJA = str(VBIN / f"ninja{EXE}")
HEAD = "@head"


def blocks(path):
    parts = re.split(r"^//== (\S+)[^\n]*\n", Path(path).read_bytes().decode("utf8"), flags=re.M)
    return list(zip(parts[1::2], parts[2::2]))


def put(args):
    p = ROOT / "src" / f"{args.unit}.c"
    src = p.read_bytes().decode("utf8")
    bad = 0
    for name, body in blocks(args.blocks):
        if args.only is not None and name not in args.only:
            continue
        body = body.strip("\n")
        if name == HEAD:
            first = src.find("\nINCLUDE_ASM(")
            inc = [m.end() for m in re.finditer(r"^#include [^\n]*\n", src[:first if first >= 0 else len(src)],
                                                re.M)]
            at = inc[-1] if inc else 0
            new = [l for l in body.splitlines() if l.strip() and l not in src]
            src = src[:at] + "".join(l + "\n" for l in new) + src[at:]
            print(f"put {HEAD}: {len(new)} lines")
            continue
        m = re.search(r'(?<!#else\n)^INCLUDE_ASM\("([^"]+)", ' + re.escape(name) + r"\);$", src, re.M)
        if not m:
            print("missing", name)
            bad += 1
            continue
        if body.startswith("#nm\n"):
            body = body[4:]
        elif not args.guard:
            src = src[:m.start()] + body + src[m.end():]
            print("put", name)
            continue
        line = m.group(0)
        src = src[:m.start()] + f"#ifdef NON_MATCHING\n{body}\n#else\n{line}\n#endif" + src[m.end():]
        print("put", name, "(guarded)")
    p.write_bytes(src.encode("utf8"))
    return 1 if bad else 0


def funcs(path):
    out = subprocess.run([OBJDUMP, "-dr", "--no-show-raw-insn", "-z", path], capture_output=True,
                         text=True).stdout
    res, cur = {}, None
    for line in out.splitlines():
        m = re.match(r"^[0-9a-f]+ <(.+)>:$", line)
        if m:
            cur = m.group(1)
            res[cur] = []
            continue
        if cur is None:
            continue
        m = re.match(r"^\s+([0-9a-f]+): (R_\S+)\s+(\S+)", line)
        if m:
            if res[cur]:
                res[cur][-1][2] += f" {m.group(2).replace('R_MIPS_', '')} {m.group(3)}"
            continue
        m = re.match(r"^\s+([0-9a-f]+):\s+(.*)$", line)
        if m:
            ins = re.sub(r"\s+", " ", m.group(2).split("#")[0].strip())
            res[cur].append([int(m.group(1), 16), ins, ""])
    for v in res.values():
        while v and v[-1][1] == "nop" and not v[-1][2]:
            v.pop()
    return res


def norm(ins):
    i, rel = ins[1], ins[2]
    m = re.match(r"^(b\S*|j) (.*?)([0-9a-f]+) <.*>$", i)
    if m:
        i = f"{m.group(1)} {m.group(2)}+{int(m.group(3), 16) - ins[0]:#x}"
    if rel:
        if i.startswith(("jal ", "j ")):
            i = i.split()[0]
        rel = re.sub(r"\.(text|rodata|data|bss)\S*\+0x[0-9a-f]+", r".\1", rel)
        rel = re.sub(r"@\d+", "@", rel)
    return i + rel


def ndiff(bb, ee):
    nb, ne = [norm(x) for x in bb], [norm(x) for x in ee]
    return sum(1 for x, y in zip(nb, ne) if x != y) + abs(len(nb) - len(ne)), nb, ne


def expected_name(unit, fn, e):
    """The expected object's name for INCLUDE_ASM name fn: the .s file's label when they differ
    (a template member whose file is named by its address)."""
    if fn in e:
        return fn
    f = ROOT / "asm" / "nonmatchings" / unit / f"{fn}.s"
    if f.exists():
        m = re.search(r'^glabel "?([^"\n]+?)"?$', f.read_text(), re.M)
        if m:
            return m.group(1)
    return fn


def score(args):
    base = f"build/objdiff/src/{args.unit}.c.o"
    exp = f"build/expected/{args.unit}.o"
    r = subprocess.run([NINJA, base, exp], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        print(r.stdout[-3000:])
        print("score: build failed")
        return 1
    names = [l.split()[-1] for l in subprocess.run([NM, base], cwd=ROOT, capture_output=True, text=True)
             .stdout.splitlines() if " T " in l or " t " in l]
    b, e = funcs(str(ROOT / base)), funcs(str(ROOT / exp))
    syms, nex = [], 0
    for fn, body in blocks(args.blocks):
        if fn == HEAD:
            continue
        m = re.match(r"func_([0-9A-F]{8})$", fn)
        xn = expected_name(args.unit, fn, e)
        cands = [xn]
        if m and xn == fn:
            q = re.search(r"^[^\s/#].*?\b(\w+)::(~?\w+)\(", body, flags=re.M)
            if q:
                cls, meth = q.group(1), q.group(2)
                meth = {"~" + cls: "__dt", cls: "__ct"}.get(meth, meth)
                pre = f"{meth}__{len(cls)}{cls}F"
                cands = [n for n in names if n.startswith(pre)]
        ee = e.get(xn, [])
        cands = [n for n in cands if n in b]
        if not cands or not ee:
            print(f"{fn}: not found ({'expected' if not ee else 'base'})")
            continue
        # Overloads: the candidate closest to the original.
        mn = min(cands, key=lambda n: ndiff(b[n], ee)[0])
        if m and mn != xn:
            syms.append(f"{mn} = 0x{m.group(1)}; // type:func")
        bb = b.get(mn, [])
        nd, nb, ne = ndiff(bb, ee)
        nex += nd == 0
        print(f"{fn} {mn}: {'EXACT' if nd == 0 else f'{nd} diff'} ({len(bb)} vs {len(ee)})")
        if args.v and nd:
            for i in range(max(len(bb), len(ee))):
                x = (bb[i][1] + bb[i][2]) if i < len(bb) else ""
                y = (ee[i][1] + ee[i][2]) if i < len(ee) else ""
                mark = "  " if i < len(nb) and i < len(ne) and nb[i] == ne[i] else "!!"
                print(f"{mark} {i * 4:4x} {x[:62]:62} | {y[:62]}")
    if args.syms:
        Path(args.syms).write_text("".join(s + "\n" for s in syms))
    print("exact", nex)
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    a = sub.add_parser("put")
    a.add_argument("unit")
    a.add_argument("blocks")
    a.add_argument("--only", nargs="*")
    a.add_argument("--guard", action="store_true")
    a = sub.add_parser("score")
    a.add_argument("unit")
    a.add_argument("blocks")
    a.add_argument("-v", action="store_true")
    a.add_argument("--syms")
    args = ap.parse_args()
    return put(args) if args.cmd == "put" else score(args)


if __name__ == "__main__":
    sys.exit(main())
