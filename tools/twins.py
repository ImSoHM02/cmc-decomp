#!/usr/bin/env python3
"""Index functions with identical bodies ("twins") across the whole executable.

    python tools/twins.py [--out FILE] [--min-size BYTES] [--free]

Reads every function from the split (asm/<unit>.s for assembly units,
asm/matchings/<unit>/*.s and asm/nonmatchings/<unit>/*.s for C units, in
config/main.yaml's order) and groups them twice:

  exact   the same bytes;
  masked  the same bytes once the relocation fields are cleared: the 26-bit target
          of every j/jal, the 16-bit immediate of every %hi/%lo/%gp_rel operand, the
          offset of every branch whose target is outside the function, and any .word
          that names a symbol.

Writes build/tools-shared/twins.tsv (one row per function that has at least one
masked twin) and prints counts per region. A function decompiled once gives its
exact twins for free, and its masked twins up to the symbols they use.

The last column is the function's status, as tools/similar.py has it: matched (a C
unit's function its C file does not link from assembly), guarded (INCLUDE_ASM under
#else of #ifdef NON_MATCHING), untried (bare INCLUDE_ASM) or asm (an assembly unit).
--free also prints every guarded or untried function with a matched twin (exact first,
then masked only), with the twin and its source file: the cheapest matches there are.

The function reader (units(), functions()) is shared with tools/m2c_drafts.py; by
default functions() still reads asm/nonmatchings only, matched=True adds asm/matchings.
"""
import argparse
import re
import sys
from collections import defaultdict
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
UNIT_LINE = re.compile(r"^\s*-\s*\[\s*0x[0-9A-Fa-f]+\s*,\s*(asm|c)\s*,\s*([\w/]+)\s*\]")
INSN = re.compile(r"^\s*/\*\s*([0-9A-F]+)\s+([0-9A-F]{8})\s+([0-9A-F]{8})\s*\*/\s*(\S+)\s*(.*)$")
RELOC_OP = re.compile(r"%(hi|lo|gp_rel)\(")
CAP = 30


@dataclass
class Func:
    unit: str                      # e.g. alchemy/alchemy_1027F0
    name: str
    lines: list = field(default_factory=list)   # glabel .. endlabel, inclusive
    status: str = ""               # matched, guarded, untried, asm (statuses())

    @property
    def region(self):
        return self.unit.split("/")[0]


def units(root=ROOT):
    """(kind, name) of every code unit in config/main.yaml, in address order."""
    out = []
    for line in (root / "config" / "main.yaml").read_text().splitlines():
        m = UNIT_LINE.match(line)
        if m:
            out.append((m.group(1), m.group(2)))
    return out


def _split(unit, text):
    funcs, cur = [], None
    for line in text.splitlines():
        s = line.split()
        if not s:
            continue
        if s[0] == "glabel" and cur is None:
            cur = Func(unit, s[1], [line])
        elif cur is not None:
            cur.lines.append(line)
            if s[0] == "endlabel" and s[1] == cur.name:
                funcs.append(cur)
                cur = None
    return funcs


def functions(root=ROOT, matched=False):
    """Every function of the split, unit by unit in address order; matched=True adds the C
    units' matched functions (asm/matchings), which tools/m2c_drafts.py does not want."""
    dirs = ("matchings", "nonmatchings") if matched else ("nonmatchings",)
    for kind, unit in units(root):
        if kind == "asm":
            p = root / "asm" / f"{unit}.s"
            if p.exists():
                yield from _split(unit, p.read_text(errors="replace"))
        else:
            for d in dirs:
                for p in sorted((root / "asm" / d / unit).glob("*.s")):
                    yield from _split(unit, p.read_text(errors="replace"))


def statuses(funcs):
    """Set f.status on every function (tools/similar.py's rule, through tools/guarded.py) and
    return {unit: C source file} from objdiff.json."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import guarded
    asm, srcs = {}, {}
    for name, src in guarded._units():
        asm[name] = (guarded.asm_linked(name, src), guarded.guarded(name, src))
        srcs[name] = src or f"src/{name}.c"
    c_units = {u for k, u in units() if k == "c"}
    for f in funcs:
        if f.unit not in c_units:
            f.status = "asm"
            continue
        linked, guards = asm.get(f.unit, ({}, set()))
        f.status = "guarded" if f.name in guards else "untried" if f.name in linked else "matched"
    return srcs


def local_labels(f):
    labels = set()
    for line in f.lines:
        s = line.split()
        if s[0] in ("glabel", "alabel", "jlabel"):
            labels.add(s[1])
        elif s[0].endswith(":"):
            labels.add(s[0][:-1])
    return labels


def words(f):
    """(exact, masked) tuples of 32-bit words, and the function's address."""
    local = local_labels(f)
    exact, masked, addr = [], [], None
    for line in f.lines:
        m = INSN.match(line)
        if not m:
            continue
        vaddr, raw, op, args = m.group(2), m.group(3), m.group(4), m.group(5)
        if addr is None:
            addr = int(vaddr, 16)
        args = args.split("#")[0].split("/*")[0].strip()
        w = int.from_bytes(bytes.fromhex(raw), "little")
        mw = w
        if op in ("j", "jal"):
            mw = w & 0xFC000000
        elif RELOC_OP.search(args):
            mw = w & 0xFFFF0000
        elif op.startswith("b") and op != "break":
            target = args.split(",")[-1].strip()
            if target and not target.startswith("$") and not target[0].isdigit() and target not in local:
                mw = w & 0xFFFF0000
        elif op == ".word" and args and not args.startswith(("0x", "-")) and not args[0].isdigit():
            mw = 0
        exact.append(w)
        masked.append(mw)
    return tuple(exact), tuple(masked), addr


def group(funcs, keys, prefix):
    by = defaultdict(list)
    for f, k in zip(funcs, keys):
        by[k].append(f)
    gid = {}
    n = 0
    for f, k in zip(funcs, keys):
        members = by[k]
        if len(members) > 1 and id(members) not in gid:
            n += 1
            gid[id(members)] = f"{prefix}{n:04d}"
    return {f.name: (gid.get(id(by[k])), by[k]) for f, k in zip(funcs, keys)}


def fmt(names):
    if len(names) > CAP:
        return ",".join(names[:CAP]) + f",+{len(names) - CAP}"
    return ",".join(names) or "-"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", type=Path, default=ROOT / "build" / "tools-shared" / "twins.tsv")
    ap.add_argument("--min-size", type=int, default=0, help="leave out functions smaller than this (bytes)")
    ap.add_argument("--free", action="store_true",
                    help="print the guarded or untried functions that have a matched twin")
    args = ap.parse_args()

    funcs, ex_keys, mk_keys, info = [], [], [], {}
    for f in functions(matched=True):
        ex, mk, addr = words(f)
        if not ex or len(ex) * 4 < args.min_size:
            continue
        funcs.append(f)
        ex_keys.append(ex)
        mk_keys.append(mk)
        info[f.name] = (addr, len(ex) * 4)
    if not funcs:
        sys.exit("no functions found under asm/: run configure.py first")
    srcs = statuses(funcs)
    exact = group(funcs, ex_keys, "E")
    masked = group(funcs, mk_keys, "M")

    rows = ["function\tunit\taddress\tsize\texact_group\tmasked_group\texact_twins\tmasked_only_twins\tstatus"]
    stats = defaultdict(lambda: defaultdict(int))
    for f in funcs:
        egid, emembers = exact[f.name]
        mgid, mmembers = masked[f.name]
        st = stats[f.region]
        st["functions"] += 1
        if not mgid:
            continue
        en = {g.name for g in emembers}
        e_others = [g.name for g in emembers if g.name != f.name]
        m_others = [g.name for g in mmembers if g.name not in en]
        st["masked"] += 1
        if info[f.name][1] >= 32:
            st["masked32"] += 1
        if egid:
            st["exact"] += 1
        if any(g.region != f.region for g in mmembers):
            st["cross_region"] += 1
        addr, size = info[f.name]
        rows.append(f"{f.name}\t{f.unit}\t{addr:08X}\t{size}\t{egid or '-'}\t{mgid}\t{fmt(e_others)}\t{fmt(m_others)}\t{f.status}")
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text("\n".join(rows) + "\n", newline="\n")

    n_ex = len({gid for gid, _ in exact.values() if gid})
    n_mk = len({gid for gid, _ in masked.values() if gid})
    print(f"{'region':10} {'functions':>9} {'exact twin':>10} {'masked twin':>11} {'of them >=32B':>13} {'cross-region':>12}")
    tot = defaultdict(int)
    for region, st in stats.items():
        print(f"{region:10} {st['functions']:9} {st['exact']:10} {st['masked']:11} {st['masked32']:13} {st['cross_region']:12}")
        for k, v in st.items():
            tot[k] += v
    print(f"{'all':10} {tot['functions']:9} {tot['exact']:10} {tot['masked']:11} {tot['masked32']:13} {tot['cross_region']:12}")
    print(f"groups: {n_ex} exact, {n_mk} masked; wrote {args.out}")
    if args.free:
        free(funcs, exact, masked, info, srcs)


def free(funcs, exact, masked, info, srcs):
    """Every guarded or untried function with a matched twin, exact before masked only."""
    out = []
    for f in funcs:
        if f.status not in ("guarded", "untried"):
            continue
        egid, emembers = exact[f.name]
        mgid, mmembers = masked[f.name]
        ex = [g for g in emembers if g.status == "matched"] if egid else []
        mk = [g for g in mmembers if g.status == "matched" and g not in ex] if mgid else []
        kind, found = ("exact", ex) if ex else ("masked", mk)
        if found:
            out.append((kind, f, found[0], len(found)))
    print("\nfree matches: kind, region, unit, function, size, status, matched twin (+others), its unit, source")
    for kind, f, t, n in sorted(out, key=lambda x: (x[0], x[1].region, -info[x[1].name][1])):
        more = f" (+{n - 1})" if n > 1 else ""
        print(f"{kind}\t{f.region}\t{f.unit}\t{f.name}\t{info[f.name][1]}\t{f.status}\t{t.name}{more}\t{t.unit}\t{srcs.get(t.unit, '-')}")
    counts = defaultdict(int)
    for kind, f, _, _ in out:
        counts[(kind, f.region)] += 1
    print(f"{len(out)} functions: " + ", ".join(f"{k} {r} {n}" for (k, r), n in sorted(counts.items())))


if __name__ == "__main__":
    main()
