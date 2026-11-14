#!/usr/bin/env python3
"""Try orders of a function's local declarations through tools/lane/try.sh, keeping the best.

    python tools/declsweep.py UNIT FUNC BLOCKS [--max N] [--out FILE] [--dry]

UNIT and BLOCKS are try.sh's (src/UNIT.c, a blocks file); FUNC names the block whose function is
swept. 2.3 colours by virtual-register number (parameters lowest, then inner-block locals, then
outer locals with the first-declared highest, the highest coloured first: refit4, gamenear4,
gamenear6), so the order of declarations alone can set the registers (func_0034A4F0,
func_0035A3A0, func_00344260, func_0030E8B0 went exact that way).

Moves, and only these (every candidate is the same C with declarations moved):
- reorder the declarations of one scope (the run of declarations at the top of a block);
- move a declaration without an initialiser between its block and the function level, when the
  name is used only inside that block (gamenear6's `UnkCardData *data;`); never into a loop body;
- split `T a, b;` (no initialisers) into one line each.
A declaration with an initialiser (its initialiser is code), or `static`, stays where it is
relative to the other such declarations and the statements: only the movable ones go round it.

Search: when the candidates number 24 or fewer, all of them, nearest to the original first;
otherwise adjacent swaps and single moves around the best so far, re-centred on each
improvement (hill climbing). It stops at --max tries (default 40) or on EXACT. The tries run one
after another (try.sh restores the source after each); the score is try.sh's diff count for
FUNC's block. Prints a table (try, diff, score, order) and writes the best candidate as a blocks
file (--out, default build/declsweep/FUNC.best.txt). --dry lists the candidates without trying.
"""
import argparse
import itertools
import math
import re
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
QUALS = r"(?:(?:const|volatile|register|struct|union|enum|unsigned|signed)\s+)*"
NOT_TYPE = {"return", "goto", "break", "continue", "case", "default", "else", "do", "if", "while",
            "for", "switch", "sizeof", "static"}
DECL = re.compile(r"^(" + QUALS + r"[A-Za-z_]\w*)\b(\s*\*[\s*]*|\s+)([A-Za-z_]\w*)\b(.*);$", re.S)
STATIC = re.compile(r"^static\s+")
SPLIT = False


def blocks(path):
    parts = re.split(r"^(//== \S+[^\n]*\n)", Path(path).read_bytes().decode("utf8"), flags=re.M)
    return parts[0], list(zip(parts[1::2], parts[2::2]))


def skip_ws(s, i):
    while i < len(s) and s[i] in " \t\r\n":
        i += 1
    return i


def skip_lit(s, i):
    """i at a quote or comment start: the index after it, or None when s[i] starts neither."""
    if s.startswith("//", i):
        e = s.find("\n", i)
        return len(s) if e < 0 else e
    if s.startswith("/*", i):
        return s.index("*/", i) + 2
    if s[i] in "\"'":
        q, j = s[i], i + 1
        while s[j] != q:
            j += 2 if s[j] == "\\" else 1
        return j + 1
    return None


def read_stmt(s, i):
    """End (after ';') of a declaration-shaped statement from i, or None (a compound statement,
    comment or preprocessor line first)."""
    if s.startswith(("/*", "//", "#"), i) or i >= len(s) or s[i] == "}":
        return None
    depth, j = 0, i
    while j < len(s):
        k = skip_lit(s, j)
        if k is not None:
            j = k
            continue
        c = s[j]
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif c == "{":
            if depth == 0 and "=" not in s[i:j]:
                return None
            depth += 1
        elif c == "}":
            if depth == 0:
                return None
            depth -= 1
        elif c == ";" and depth == 0:
            return j + 1
        j += 1
    return None


def split_top(s, sep=","):
    out, depth, cur, j = [], 0, 0, 0
    while j < len(s):
        k = skip_lit(s, j)
        if k is not None:
            j = k
            continue
        if s[j] in "([{":
            depth += 1
        elif s[j] in ")]}":
            depth -= 1
        elif s[j] == sep and depth == 0:
            out.append(s[cur:j])
            cur = j + 1
        j += 1
    out.append(s[cur:])
    return out


class Decl:
    def __init__(self, text, name, fixed):
        self.text, self.name, self.fixed = text, name, fixed
        self.split = None
        self.homes = []
        self.id = None


def parse_decl(text):
    """A list of Decl for a declaration statement, or None when it is not one."""
    t = " ".join(text.split())
    static = bool(STATIC.match(t))
    t2 = STATIC.sub("", t)
    m = DECL.match(t2)
    if not m or m.group(1).split()[-1] in NOT_TYPE or m.group(3) in NOT_TYPE:
        return None
    typ = m.group(1)
    rest = m.group(2).strip() + m.group(3) + m.group(4)
    parts = [p.strip() for p in split_top(rest)]
    names = []
    for p in parts:
        q = re.match(r"^((?:\*\s*)*)([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)(=.*)?$", p, re.S)
        if not q:
            return None
        names.append((q.group(1).replace(" ", ""), q.group(2), q.group(3).strip(), q.group(4)))
    if static or any(n[3] for n in names):
        # Fixed in place: one piece, whatever its declarators.
        d = Decl(text.strip(), names[0][1], True)
        st, nm, arr, init = names[0]
        if (not static and len(names) == 1 and not arr and not re.search(r"\bconst\b", typ)
                and not init[1:].strip().startswith("{")):
            d.split = (f"{typ} {st}{nm};", f"{nm} {init.strip()};")
        return [d]
    return [Decl(f"{typ} {st}{nm}{arr};", nm, False) for st, nm, arr, _ in names]


class Block:
    def __init__(self, parent, open_at, head):
        self.parent, self.open, self.head = parent, open_at, head
        self.children, self.decls = [], []
        self.close = None
        self.run = None        # (start, end) of the declaration run, whole lines
        self.assigns = []      # --split-init: the initialisers, as statements after the run
        self.indent = ""
        self.blank = False     # a blank line between the run and the first statement
        self.ok = True         # may receive declarations
        self.loop = False


def line_start(s, i):
    return s.rfind("\n", 0, i) + 1


def scan_block(s, i, parent, head):
    """i just after '{'."""
    b = Block(parent, i - 1, head)
    b.loop = bool(re.match(r"(for|while|do)\b", head.strip().split("}")[-1].strip() or "x"))
    nl = s.find("\n", i)
    if nl < 0 or s[i:nl].strip():
        b.ok = False
    j = skip_ws(s, i)
    while True:
        e = read_stmt(s, j)
        d = parse_decl(s[j:e - 1] + ";") if e else None
        if not d:
            break
        b.decls.extend(d)
        if b.indent == "":
            b.indent = s[line_start(s, j):j]
        j = skip_ws(s, e)
    first = j
    if re.match(r"(case\b|default\s*:)", s[first:]):
        b.ok = False
    if b.ok:
        rs = nl + 1
        re_ = line_start(s, first) if s[line_start(s, first):first].strip() == "" else first
        if re_ < rs:
            b.ok = False
        else:
            b.run = (rs, re_)
            b.blank = bool(b.decls) and s[rs:re_].rstrip(" \t").endswith("\n\n")
            if not b.indent:
                b.indent = s[line_start(s, first):first] if s[line_start(s, first):first].strip() == "" else "    "
    if SPLIT and b.ok and any(d.fixed for d in b.decls) and all(d.split for d in b.decls if d.fixed):
        # --split-init: `T x = e;` becomes a movable `T x;` and the statement `x = e;`, kept
        # in place after the run's declarations (in their order, C89).
        for d in b.decls:
            if d.fixed:
                b.assigns.append(d.split[1])
                d.text, d.fixed = d.split[0], False
    if b.decls and not b.ok:
        for d in b.decls:
            d.fixed = True
    # Statements and nested blocks.
    k, stmt_start, depth = first, first, 0
    while k < len(s):
        x = skip_lit(s, k)
        if x is not None:
            k = x
            continue
        c = s[k]
        if c == "{":
            child = scan_block(s, k + 1, b, s[stmt_start:k])
            b.children.append(child)
            k = child.close + 1
            stmt_start = k
            continue
        if c == "}":
            b.close = k
            return b
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif c == ";" and depth == 0:
            stmt_start = k + 1
        k += 1
    raise ValueError("unbalanced braces")


def all_blocks(b):
    yield b
    for c in b.children:
        yield from all_blocks(c)


class Func:
    def __init__(self, body):
        self.src = body
        m = re.search(r"^[A-Za-z_][^;{}]*\)\s*\{[ \t]*$", body, re.M)
        if not m:
            raise ValueError("no function definition in the block")
        self.header = m.group(0)
        self.root = scan_block(body, m.end(), None, "")
        self.blocks = list(all_blocks(self.root))
        for n, b in enumerate(self.blocks):
            b.id = n
        self.decls = [d for b in self.blocks for d in b.decls]
        for n, d in enumerate(self.decls):
            d.id = n
        self.orig = {b.id: [d.id for d in b.decls] for b in self.blocks}
        params = self.header[self.header.find("("):]
        names = [d.name for d in self.decls]
        for b in self.blocks:
            for d in b.decls:
                d.homes = [b.id]
                if d.fixed or names.count(d.name) > 1 or re.search(rf"\b{d.name}\b", params):
                    continue
                uses = [u.start() for u in re.finditer(rf"(?<![.>\w]){re.escape(d.name)}\b",
                                                      body[self.root.open:self.root.close])]
                uses = [u + self.root.open for u in uses]
                if b is not self.root:
                    if self.root.ok and all(b.open < u < b.close for u in uses):
                        d.homes.append(self.root.id)
                else:
                    tgt = self.innermost(uses)
                    if tgt is not None and tgt is not self.root and tgt.ok and not self.in_loop(tgt):
                        d.homes.append(tgt.id)

    def innermost(self, uses):
        best = None
        for b in self.blocks:
            if uses and all(b.open < u < b.close for u in uses):
                if best is None or b.open > best.open:
                    best = b
        return best

    def in_loop(self, b):
        while b is not None and b is not self.root:
            if b.loop:
                return True
            b = b.parent
        return False

    def render(self, state):
        """state: block id -> list of decl ids; None: the block as given."""
        if state is None:
            return self.src
        s = self.src
        edits = []
        for b in self.blocks:
            if b.run is None:
                continue
            ds = state.get(b.id, [])
            if ds == self.orig[b.id] and b.decls and not b.assigns:
                continue
            if not ds and not b.decls:
                continue
            txt = "".join(b.indent + self.decls[i].text + "\n" for i in ds)
            if ds:
                txt += "\n" if (b.blank or not b.decls or b.assigns) else ""
            if b.assigns:
                txt += "".join(b.indent + x + "\n" for x in b.assigns) + ("\n" if b.blank else "")
            edits.append((b.run[0], b.run[1], txt))
        for a, e, t in sorted(edits, reverse=True):
            s = s[:a] + t + s[e:]
        return s

    def label(self, state):
        if state is None:
            return "as given"
        out = []
        for b in self.blocks:
            ds = state.get(b.id, [])
            if ds:
                out.append(("" if b is self.root else f"B{b.id}:") + ",".join(self.decls[i].name for i in ds))
        return " | ".join(out)


def valid(func, state):
    for b in func.blocks:
        fixed = [i for i in state.get(b.id, []) if func.decls[i].fixed]
        if fixed != [i for i in func.orig[b.id] if func.decls[i].fixed]:
            return False
    return True


def key(state):
    return tuple(tuple(state.get(b, ())) for b in sorted(state))


def distance(func, state):
    pos = {}
    for b, ds in state.items():
        for n, i in enumerate(ds):
            pos[i] = (b, n)
    dist = 0
    for b, ds in func.orig.items():
        for n, i in enumerate(ds):
            dist += 4 if pos[i][0] != b else abs(pos[i][1] - n)
    return dist


def count_all(func):
    movable = [d for d in func.decls if not d.fixed]
    total = 0
    for homes in itertools.product(*[d.homes for d in movable]):
        n = 1
        for b in func.blocks:
            fixed = sum(1 for d in func.decls if d.fixed and d.homes[0] == b.id)
            mov = sum(1 for h in homes if h == b.id)
            n *= math.factorial(fixed + mov) // math.factorial(fixed)
        total += n
        if total > 10000:
            return total
    return total


def all_states(func):
    movable = [d for d in func.decls if not d.fixed]
    for homes in itertools.product(*[d.homes for d in movable]):
        per = []
        for b in func.blocks:
            items = [d.id for d in func.decls if d.fixed and d.homes[0] == b.id]
            items += [d.id for d, h in zip(movable, homes) if h == b.id]
            want = [i for i in func.orig[b.id] if func.decls[i].fixed]
            per.append([(b.id, p) for p in itertools.permutations(items)
                        if [i for i in p if func.decls[i].fixed] == want])
        for combo in itertools.product(*per):
            st = {b: list(p) for b, p in combo}
            if valid(func, st):
                yield st


def neighbours(func, state):
    out = []
    for b, ds in state.items():
        for n in range(len(ds) - 1):
            if func.decls[ds[n]].fixed and func.decls[ds[n + 1]].fixed:
                continue
            t = {k: list(v) for k, v in state.items()}
            t[b][n], t[b][n + 1] = t[b][n + 1], t[b][n]
            out.append(t)
    for d in func.decls:
        if d.fixed:
            continue
        cur = next(b for b, ds in state.items() if d.id in ds)
        for h in d.homes:
            base = [i for i in state[h] if i != d.id]
            for n in range(len(base) + 1):
                t = {k: [i for i in v if i != d.id] for k, v in state.items()}
                t[h] = base[:n] + [d.id] + base[n:]
                if h == cur and t[h] == state[h]:
                    continue
                out.append(t)
    out = [t for t in out if valid(func, t)]
    out.sort(key=lambda t: distance(func, t) - distance(func, state))
    return out


def run_try(unit, path):
    cmd = ["nice", "-n", "19", "bash", str(ROOT / "tools" / "lane" / "try.sh"), unit, str(path)]
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    return r.stdout + r.stderr


def parse_score(out, fn):
    for line in out.splitlines():
        if not line.startswith(fn + " ") or line.startswith(fn + " regions:"):
            continue
        if ": EXACT" in line:
            m = re.search(r"\((\d+) vs (\d+)\)", line)
            return 0, line.split(": ", 1)[1]
        m = re.search(r": (\d+) diff \((\d+) vs (\d+)\)", line)
        if m:
            return int(m.group(1)), line.split(": ", 1)[1]
        m = re.search(r"\((\d+) vs (\d+)\)", line)
        return 10 ** 6, line.split(": ", 1)[1]
    if "TRY FAILED" in out or "Error: " in out:
        return 10 ** 6, "compile or put failed"
    return 10 ** 6, "no score line"


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("unit")
    ap.add_argument("func")
    ap.add_argument("blocks")
    ap.add_argument("--max", type=int, default=40)
    ap.add_argument("--out")
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--split-init", action="store_true",
                    help="also split `T x = e;` into a movable `T x;` and `x = e;` in place "
                         "(outside gamenear6's ruling: keeping one needs an orchestrator ruling)")
    a = ap.parse_args()
    global SPLIT
    SPLIT = a.split_init
    pre, blks = blocks(a.blocks)
    idx = next((n for n, (h, _) in enumerate(blks) if h.split()[1] == a.func), None)
    if idx is None:
        sys.exit(f"declsweep: no //== {a.func} block in {a.blocks}")
    body = blks[idx][1]
    func = Func(body)
    work = ROOT / "build" / "declsweep"
    work.mkdir(parents=True, exist_ok=True)
    out = Path(a.out) if a.out else work / f"{a.func}.best.txt"

    def write(path, state):
        nb = list(blks)
        nb[idx] = (blks[idx][0], func.render(state))
        Path(path).write_bytes((pre + "".join(h + b for h, b in nb)).encode("utf8"))

    orig = {k: list(v) for k, v in func.orig.items()}
    print(f"declsweep {a.func}: {len(func.decls)} declarations, "
          f"{sum(1 for d in func.decls if not d.fixed)} movable")
    for d in func.decls:
        homes = ",".join("fn" if h == func.root.id else f"B{h}" for h in d.homes)
        print(f"  {'fixed  ' if d.fixed else 'movable'} {d.name:12} homes {homes:8} {d.text}")
    total = count_all(func)
    mode = "all" if total <= 24 else "hill"
    print(f"candidates: {total if total <= 10000 else '>10000'}; search: "
          f"{'all orders' if mode == 'all' else 'adjacent swaps and single moves, hill climbing'}")
    tried, rows = {}, []
    best = [None, 10 ** 9, ""]
    cand = work / f"{a.func}.cand.txt"

    def attempt(state):
        k = func.render(state)
        if k in tried:
            return None
        if a.dry:
            tried[k] = 0
            rows.append((len(rows), "-", "-", func.label(state)))
            return None
        t0 = time.time()
        write(cand, state)
        res = run_try(a.unit, cand)
        nd, txt = parse_score(res, a.func)
        tried[k] = nd
        rows.append((len(rows), nd, txt, func.label(state)))
        print(f"try {len(rows):3} {('EXACT' if nd == 0 else nd) if nd < 10**6 else 'fail':>6}  "
              f"{time.time() - t0:5.1f}s  {func.label(state)}   [{txt}]", flush=True)
        if nd < best[1]:
            best[:] = [state, nd, txt]
        return nd

    def budget():
        return len(rows) < a.max and best[1] != 0

    src = ROOT / "src" / f"{a.unit}.c"
    saved = src.read_bytes() if not a.dry else None
    if saved is not None:
        text = saved.decode("utf8")
        if not re.search(rf'INCLUDE_ASM\("[^"]+", {a.func}\);', text):
            # A function already in C (a matched one, for a test): wrapped for the run in the
            # guarded form try.py replaces, put back afterwards.
            m = re.search(rf"^[A-Za-z_][^;{{}}\n]*\b{a.func}\([^;{{}}]*\)\s*\{{[ \t]*\n(?:.*\n)*?\}}\n",
                          text, re.M)
            if not m:
                sys.exit(f"declsweep: {a.func} is neither INCLUDE_ASM nor defined in {src}")
            print(f"{a.func} is defined in C in {src}: wrapped for the run, restored at the end")
            (work / f"{Path(a.unit).name}.c.declsweep").write_bytes(saved)
            text = (text[:m.start()] + "#ifdef NON_MATCHING\n" + m.group(0)
                    + f'#else\nINCLUDE_ASM("asm/nonmatchings/{a.unit}", {a.func});\n#endif\n'
                    + text[m.end():])
            src.write_bytes(text.encode("utf8"))
        else:
            saved = None
    try:
        search(a, func, attempt, budget, mode, orig, tried, best)
    finally:
        if saved is not None:
            src.write_bytes(saved)
            (work / f"{Path(a.unit).name}.c.declsweep").unlink()
    print()
    print("| try | diff | score | order |")
    print("|---|---|---|---|")
    for n, nd, txt, lab in rows:
        print(f"| {n} | {nd if nd != 10**6 else 'fail'} | {txt} | {lab} |")
    if a.dry:
        print(f"dry: {len(rows)} candidates listed")
        return 0
    if best[1] < 10 ** 6:
        write(out, best[0])
        print(f"best: {'EXACT' if best[1] == 0 else best[1]} ({func.label(best[0])}), written to {out}")
    return 0


def search(a, func, attempt, budget, mode, orig, tried, best):
    if SPLIT and attempt(None) == 10 ** 6 or attempt(orig) == 10 ** 6:
        print("declsweep: the block does not score; stopping (run try.sh on it)")
        return
    if mode == "all":
        states = sorted(all_states(func), key=lambda t: distance(func, t))
        for st in states:
            if not budget():
                break
            attempt(st)
    else:
        center = orig
        while budget():
            improved = False
            for t in neighbours(func, center):
                if not budget():
                    break
                attempt(t)
            if best[0] is not None and best[0] is not center and tried.get(func.render(best[0]), 10**6) < tried.get(func.render(center), 10**6):
                center, improved = best[0], True
            if not improved or a.dry:
                break


if __name__ == "__main__":
    sys.exit(main())
