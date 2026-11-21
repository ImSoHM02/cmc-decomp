#!/usr/bin/env python3
"""List C++ virtual slot families (Alchemy's and the game's overrides), and write a family's rename rows.

    python tools/slotfam.py [--unnamed | --named] [--family SYM] [--calls]
    python tools/slotfam.py --rows OLD NEW [--lane L] [--evidence TEXT]

A family is what tools/rename.py renames together: a virtual member and every override of it,
keyed by the top-most class of the chain that declares the member (the introducing class). The
members come from the mangled `member__<n>Class<sig>` symbols in config/symbol_addrs.txt, the
classes and bases from rename.py's class bodies (include/ and unit-local classes); a member is
virtual when a class of its chain declares it `virtual`. The slot is the `vfuncXX` of an unnamed
member, or of the `vfuncXX__...` row in config/renames.tsv that named it.

The list ranks unnamed families first, by symbols plus calls: the introducing class, the slot,
every symbol (address, name), and the calls whose object rename.py resolves to a family class
(`obj->m(` / `obj.m(`, per unit), or the reason rename.py would refuse the family (a call on an
object it can't type while another family declares the same member name, as igNode's and
igAttr's vfunc68). Calls are counted per family, not per slot number.

--rows OLD NEW prints the config/renames.tsv rows for OLD's whole family (rename.py refuses a
family unless every override has its row): OLD is any symbol of the family, NEW the new member
name (`hasChildren`) or OLD's full new symbol. The introducing class's row carries --evidence;
each override's row says "override of <its old symbol> (same slot, see its row)" (avname1).
"""
import argparse
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import rename as R  # noqa: E402

VFUNC = re.compile(r"^vfunc([0-9A-F]+)$")


def families(texts):
    cl = R.Classes(texts)
    virt = defaultdict(set)                     # class -> members it declares virtual
    for c, spans in cl.bodies.items():
        for p, s, e in spans:
            code = R.COMMENT.sub(" ", texts[p][s:e])
            for m in re.finditer(r"\bvirtual\b[^;{}()]*?\b(\w+)\s*\(", code):
                virt[c].add(m.group(1))
    slot_of = {}                                # symbol -> slot, from the renames.tsv rows that named it
    for r in R.load_rows():
        a, b = R.member_parts(r["old"]), R.member_parts(r["new"])
        if a and b and VFUNC.match(a[0]):
            slot_of[r["new"]] = VFUNC.match(a[0]).group(1)
    fam = {}
    for name, addr in R.SYM_LINE.findall(texts[R.SYMS]):
        parts = R.member_parts(name)
        if not parts:
            continue
        m, c = parts[0], R.class_base(parts[1])
        if c not in cl.bodies or not any(m in virt.get(k, ()) for k in cl.chain(c)):
            continue
        top = c
        for k in cl.chain(c):
            if cl.declares(k, m):
                top = k
        f = fam.setdefault((top, m), {"syms": [], "slot": None})
        f["syms"].append((int(addr, 16), name, c))
        v = VFUNC.match(m)
        f["slot"] = f["slot"] or (v.group(1) if v else slot_of.get(name))
    for (top, m), f in fam.items():
        f["syms"].sort(key=lambda s: (s[2] != top, s[0]))
    return fam


def calls(texts, fam):
    """{family key: ({unit: calls}, why rename.py refuses it or None)} from rename.member_edits."""
    rows, key_of = [], {}
    for i, ((top, m), f) in enumerate(sorted(fam.items())):
        dummy = f"zzslotfam{i}"
        key_of[dummy] = (top, m)
        rows += [{"old": s, "new": dummy + s[len(m):], "kind": "function"} for _, s, _ in f["syms"]]
    edits, refused = R.member_edits(rows, texts)
    out = {k: (defaultdict(int), None) for k in fam}
    for p, spans in edits.items():
        for s, e, new in spans:
            pre = texts[p][max(0, s - 40):s].rstrip()
            if pre.endswith("->") or pre.endswith("."):
                out[key_of[new]][0][p.stem] += 1
    for r in rows:
        if r["old"] in refused:
            k = key_of[r["new"].split("__")[0]]
            out[k] = (out[k][0], refused[r["old"]])
    return out


def find(fam, sym):
    for k, f in fam.items():
        if sym in (s for _, s, _ in f["syms"]) or sym == f"{k[0]}::{k[1]}":
            return k
    return None


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    g = ap.add_mutually_exclusive_group()
    g.add_argument("--unnamed", action="store_true", help="only families still named vfuncXX")
    g.add_argument("--named", action="store_true", help="only named families")
    ap.add_argument("--family", metavar="SYM", help="one family: any of its symbols, or Class::member")
    ap.add_argument("--no-calls", action="store_true", help="skip the call count (faster)")
    ap.add_argument("--rows", nargs=2, metavar=("OLD", "NEW"))
    ap.add_argument("--lane", default="LANE")
    ap.add_argument("--evidence", default="EVIDENCE")
    a = ap.parse_args(argv)
    texts = {p: R.rd(p) for p in R.files()}
    texts.setdefault(R.SYMS, R.rd(R.SYMS))
    fam = families(texts)

    if a.rows:
        old, new = a.rows
        k = find(fam, old)
        if not k:
            sys.exit(f"slotfam: {old} is not a virtual member symbol in config/symbol_addrs.txt")
        top, m = k
        new_m = R.member_parts(new)[0] if R.member_parts(new) else new
        if not R.IDENT.match(new_m):
            sys.exit(f"slotfam: {new} is not a member name")
        syms = [s for _, s, _ in fam[k]["syms"]]
        head = old if old in syms else syms[0]
        for s in [head] + [s for s in syms if s != head]:
            ev = a.evidence if s == head else f"override of {head} (same slot, see its row)"
            print("\t".join([s, new_m + s[len(m):], "function", a.lane, ev]))
        return 0

    keys = [find(fam, a.family)] if a.family else list(fam)
    if keys == [None]:
        sys.exit(f"slotfam: no family has {a.family}")
    keys = [k for k in keys if not (a.unnamed and not VFUNC.match(k[1])) and not (a.named and VFUNC.match(k[1]))]
    cs = calls(texts, {k: fam[k] for k in keys}) if not a.no_calls else {}
    rank = lambda k: (not VFUNC.match(k[1]), -(len(fam[k]["syms"]) + sum(cs.get(k, ({}, 0))[0].values())), k)
    for k in sorted(keys, key=rank):
        f = fam[k]
        units, why = cs.get(k, ({}, None))
        slot = f"0x{f['slot']}" if f["slot"] else "?"
        print(f"{k[0]}::{k[1]} slot {slot}: {len(f['syms'])} symbols, {sum(units.values())} calls")
        for addr, s, _ in f["syms"]:
            print(f"    {addr:08X} {s}")
        if units:
            print("    calls: " + ", ".join(f"{u} {n}" for u, n in sorted(units.items())))
        if why:
            print(f"    rename.py refuses it: {why}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
