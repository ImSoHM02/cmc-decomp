#!/usr/bin/env python3
"""Helper of tools/lane/try.sh: put a blocks file into a unit's source, or score it.

    python tools/lane/try.py put UNIT BLOCKS [--only NAME ...] [--guard]
    python tools/lane/try.py score UNIT BLOCKS [-v] [--syms FILE]

UNIT is a source path under src/ without .c (alchemy/alchemy_1C9820). BLOCKS holds blocks, each
starting with a line "//== NAME", NAME being the second argument of the INCLUDE_ASM line the block
replaces. A block whose first line is "#nm" goes in as #ifdef NON_MATCHING / #else INCLUDE_ASM /
#endif. A block named "@head" (declarations, #include lines) is inserted as one piece after the
last #include before the first INCLUDE_ASM; it is skipped only when its whole text is already in
the source (no line-by-line de-duplication, so struct heads and extern "C" { } pairs stay whole).

put replaces the function's bare INCLUDE_ASM line or, when the function already has a guarded
body, its whole "#ifdef NON_MATCHING / body / #else / INCLUDE_ASM / #endif" region (guarded
again with the same INCLUDE_ASM line for "#nm" blocks and --guard). A block whose function is
in neither form is a FAIL line, put exits 1 and leaves the source unchanged. --only puts just
the named blocks, --guard puts every block guarded.

score builds the unit's objdiff base object and its expected object and compares each block's
function instruction by instruction (branch targets relative, relocations by symbol, section
offsets and @N numbers dropped). A block named func_ADDR that defines Class::method is looked up
by its mangled prefix; the symbol line for config/symbol_addrs.txt goes to --syms. It prints
"NAME CNAME: EXACT (n vs m)" or "N diff", "exact N" last, and with -v each differing function
side by side. A differing function of 1 KB or more gets a second line, "NAME regions: R0 ok,
R1 21 diff, ..." (0x100-byte regions by offset in the function, tools3). A bare block exact in the base object is compared again in the unit's full-build
object (build/src/UNIT.c.o, the one that links); if that differs the line is "N diff (n vs m), in
the full build (objdiff base exact)". A "#nm" block is not in the full build's code ("EXACT ...,
guarded: full build not checked"); when the full build does not compile (its output is in
build/try/UNIT.full.log), a base-exact bare block is "full build failed (n vs m), objdiff base
exact". The full-build object is compiled only when some bare block is exact in the base.
A base-exact bare block whose full-build bytes are exact while some function of the unit comes
out of address order there (tools/emit_order.py) is "NAME CNAME: OUT OF ORDER: func_X emitted
after func_Y (...)", the tried function's line if it is one of them, not EXACT.
This is a quick look: the objdiff report (gates) is the score that counts.
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import bytes_check  # noqa: E402
import emit_order  # noqa: E402
import mipsfn  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent.parent
TOOLS = ROOT / "build" / "tools-shared"
EXE = ".exe" if sys.platform == "win32" else ""
VBIN = TOOLS / "venv" / ("Scripts" if sys.platform == "win32" else "bin")
OBJDUMP = str(TOOLS / "binutils" / f"mips-ps2-decompals-objdump{EXE}")
NM = str(TOOLS / "binutils" / f"mips-ps2-decompals-nm{EXE}")
NINJA = str(VBIN / f"ninja{EXE}")
HEAD = "@head"
REGION, REGION_MIN = 64, 0x400  # region summary: 0x100-byte regions, functions of 1 KB or more


def blocks(path):
    parts = re.split(r"^//== (\S+)[^\n]*\n", Path(path).read_bytes().decode("utf8"), flags=re.M)
    return list(zip(parts[1::2], parts[2::2]))


def guarded_region(src, name):
    """(start, end, INCLUDE_ASM line) of the "#ifdef NON_MATCHING / body / #else /
    INCLUDE_ASM(.., name); / #endif" region of name, or None when there is none. Raises
    ValueError when the #else does not belong to an #ifdef NON_MATCHING of that plain form."""
    m = re.search(r'^#else\n(INCLUDE_ASM\("[^"]+", ' + re.escape(name) + r"\);)\n#endif$", src, re.M)
    if not m:
        return None
    # Walk back from the #else to its #ifdef NON_MATCHING, skipping nested #if ... #endif.
    depth, at = 0, m.start()
    while at > 0:
        ls = src.rfind("\n", 0, at - 1) + 1
        line = src[ls:at - 1]
        at = ls
        if line.startswith("#endif"):
            depth += 1
        elif line.startswith("#if"):
            if depth == 0:
                if line.strip() != "#ifdef NON_MATCHING":
                    raise ValueError(f"{name}: its #else belongs to '{line.strip()}', not #ifdef NON_MATCHING")
                return ls, m.end(), m.group(1)
            depth -= 1
        elif line.startswith(("#else", "#elif")) and depth == 0:
            raise ValueError(f"{name}: a second '{line.strip()}' in its NON_MATCHING region")
    raise ValueError(f"{name}: no #ifdef NON_MATCHING before its #else")


def put(args):
    p = ROOT / "src" / f"{args.unit}.c"
    src = p.read_bytes().decode("utf8")
    bad = 0
    for name, body in blocks(args.blocks):
        if args.only is not None and name not in args.only:
            continue
        body = body.strip("\n")
        if name == HEAD:
            # One piece (a struct's lone "}", an extern "C" { ... } pair), put in once: skipped
            # only when the same text is already in the source.
            if not body.strip():
                continue
            if body in src:
                print(f"put {HEAD}: already in the source, skipped")
                continue
            first = src.find("\nINCLUDE_ASM(")
            inc = [m.end() for m in re.finditer(r"^#include [^\n]*\n", src[:first if first >= 0 else len(src)],
                                                re.M)]
            at = inc[-1] if inc else 0
            src = src[:at] + body + "\n" + src[at:]
            print(f"put {HEAD}: {len(body.splitlines())} lines")
            continue
        m = re.search(r'(?<!#else\n)^INCLUDE_ASM\("([^"]+)", ' + re.escape(name) + r"\);$", src, re.M)
        if m:
            start, end, line, how = m.start(), m.end(), m.group(0), ""
        else:
            try:
                g = guarded_region(src, name)
            except ValueError as e:
                print(f"FAIL {e}")
                bad += 1
                continue
            if g is None:
                print(f"FAIL {name}: no INCLUDE_ASM line and no #ifdef NON_MATCHING body for it in src/{args.unit}.c")
                bad += 1
                continue
            start, end, line = g
            how = ", replacing its NON_MATCHING body"
        if body.startswith("#nm\n"):
            body = body[4:]
        elif not args.guard:
            src = src[:start] + body + src[end:]
            print(f"put {name}{how}")
            continue
        src = src[:start] + f"#ifdef NON_MATCHING\n{body}\n#else\n{line}\n#endif" + src[end:]
        print(f"put {name} (guarded{how})")
    if bad:
        print(f"put: {bad} block(s) failed; src/{args.unit}.c left unchanged")
        return 1
    p.write_bytes(src.encode("utf8"))
    return 0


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


def regions(nb, ne):
    """"regions: R0 ok, R1 3 diff, ..." for a function of REGION_MIN bytes or more: the
    normalised instructions compared by offset in the function, 0x100 bytes (64 words) a region
    (after a word inserted or lost every later region differs)."""
    out, n_ok, n = [], 0, max(len(nb), len(ne))
    for r in range(0, n, REGION):
        d = sum(1 for i in range(r, min(r + REGION, n))
                if i >= len(nb) or i >= len(ne) or nb[i] != ne[i])
        n_ok += d == 0
        out.append(f"R{r // REGION} {'ok' if d == 0 else f'{d} diff'}")
    return f"regions: {', '.join(out)} ({n_ok} of {len(out)} exact, 0x100 bytes each)"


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
    full = f"build/src/{args.unit}.c.o"
    r = subprocess.run([NINJA, base, exp], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        print(r.stdout[-3000:])
        print("score: build failed")
        return 1
    names = [l.split()[-1] for l in subprocess.run([NM, base], cwd=ROOT, capture_output=True, text=True)
             .stdout.splitlines() if " T " in l or " t " in l]
    b, e = funcs(str(ROOT / base)), funcs(str(ROOT / exp))
    # The full build's object (mwccgap: INCLUDE_ASM functions compiled as nop placeholders in the
    # same run, NON_MATCHING undefined) is what links. Its state can differ from the base
    # object's (fprcheck1: func_002C7CD0 exact in the base, $f13 for $f12 in the full build),
    # so a bare block is EXACT only when both objects have the original's code. It is built
    # only when a bare block is exact in the base (most tries are not; a big unit's compile is
    # slow), and its compiler output goes to build/try/UNIT.full.log.
    full_state = {}

    def load_full():
        if not full_state:
            fr = subprocess.run([NINJA, full], cwd=ROOT, capture_output=True, text=True)
            log = ROOT / "build" / "try" / f"{Path(args.unit).name}.full.log"
            log.parent.mkdir(parents=True, exist_ok=True)
            log.write_text(fr.stdout + fr.stderr, encoding="utf-8")
            ok = fr.returncode == 0
            # Function order in the full-build object (one .text section per function, laid
            # out in section order): a held-back body compares exact by symbol but shifts the
            # image (order1, gamemid2's func_003ABCB0 after func_003ABFA0's placeholder).
            full_state.update(ok=ok, f=funcs(str(ROOT / full)) if ok else {},
                              order=emit_order.out_of_order(ROOT / full, ROOT / exp) if ok else [],
                              w=mipsfn.load_functions(ROOT / full, "ours") if ok else {},
                              e=mipsfn.load_functions(ROOT / exp, "orig"))
        return full_state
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
        where = ""
        if body.startswith("#nm\n"):
            where = ", guarded: full build not checked" if nd == 0 else ""
        elif nd == 0:
            # Bytes outside the relocation fields: the full object names data by the unit's
            # own symbols (D_X+0x78 for the original's D_Y), the base object checked the names.
            fs = load_full()
            fo, xo = fs["w"].get(mn), fs["e"].get(xn)
            if not fs["ok"]:
                print(f"{fn} {mn}: full build failed ({len(bb)} vs {len(ee)}), objdiff base exact")
                continue
            if fo is None or xo is None:
                nd, where = 1, ", not found in the full build"
            else:
                bad, size = bytes_check.compare(fo, xo)
                nd = len(bad) + (1 if size else 0)
                if nd:
                    bb = fs["f"].get(mn, [])
                    nb = [f"b{i}" if i in bad else "" for i in range(len(bb))]
                    ne = [f"e{i}" if i in bad else "" for i in range(len(ee))]
                    where = ", in the full build (objdiff base exact)"
                elif fs["order"]:
                    # Not EXACT while any function of the unit is out of order: the tried one
                    # first, else the first one found.
                    n, after = next((x for x in fs["order"] if x[0] == mn), fs["order"][0])
                    print(f"{fn} {mn}: {emit_order.line(n, after)}")
                    continue
        nex += nd == 0
        print(f"{fn} {mn}: {'EXACT' if nd == 0 else f'{nd} diff'} ({len(bb)} vs {len(ee)}){where}")
        if nd and len(ee) * 4 >= REGION_MIN:
            print(f"{fn} {regions(nb, ne)}")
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
