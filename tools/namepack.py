#!/usr/bin/env python3
"""Write an evidence sheet for naming one unit: build/namepack/UNIT.txt.

    python tools/namepack.py UNIT [UNIT ...]      (game_317E20 or game/game_317E20)

For the naming lanes (docs/contributing.md "Naming"). One block per function of the unit, in
bottom-up call order (callees inside the unit before their callers), each with:

- address, size, state (C, guarded, asm; tools/guarded.py), current name and any proposed name
  (a pending config/renames.tsv row, else an unapplied docs/proposed-names.md row);
- callers and callees with their names (`jal`/`j` and function addresses taken with %hi/%lo),
  across the whole split, with the unit of each caller outside this one;
- the globals it reads, writes or takes the address of (the mnemonic at each %lo/%gp_rel);
- the strings it references (a %lo of a label whose data is an .asciz);
- the docs/game-engine.md lines that name it (symbol, Class::method, func_XXXXXXXX or 0x...);
- the comment above it in the C file.

The sheet quotes the game's strings, so it lives under build/ and is never committed. It reads
the split (asm/), so run it after `python configure.py --split`. Standard library only.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import fnindex  # noqa: E402
import guarded  # noqa: E402

INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+([a-z0-9.]+)\s*(.*)$")
GLABEL = re.compile(r'^\s*(?:glabel|\.globl)\s+"?([^"\s]+)"?')
REF = re.compile(r'%(hi|lo|gp_rel)\("?([^")+]+)"?(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?\)')
JUMP = re.compile(r'^(jal|j)$')
DLABEL = re.compile(r'^\s*dlabel\s+"?([^"\s]+)"?')
ASCIZ = re.compile(r'^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) \*/\s+\.asciz\s+(".*")\s*$')
LOADS = ("lb", "lbu", "lh", "lhu", "lw", "lwu", "ld", "lq", "lwc1", "ldc1", "lwl", "lwr", "ldl", "ldr")
STORES = ("sb", "sh", "sw", "sd", "sq", "swc1", "sdc1", "swl", "swr", "sdl", "sdr")
STRING_MAX = 70


def parse_fn(path):
    """(name, vram, size, [(mnemonic, operands)]) of one function .s file."""
    name, vram, insns = None, None, []
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        if name is None:
            m = GLABEL.match(line)
            if m:
                name = m.group(1)
            continue
        m = INSN.match(line)
        if m:
            if vram is None:
                vram = int(m.group(1), 16)
            insns.append((m.group(2), m.group(3)))
    return name, vram, 4 * len(insns), insns


def all_functions():
    """{name: (unit, vram, size, insns)} over asm/(non)matchings/; the first file wins."""
    out = {}
    for d in ("matchings", "nonmatchings"):
        base = ROOT / "asm" / d
        for p in sorted(base.rglob("*.s")):
            rel = p.relative_to(base).parts
            if len(rel) < 3:
                continue
            name, vram, size, insns = parse_fn(p)
            if name and vram is not None and name not in out:
                out[name] = ("/".join(rel[:-1]), vram, size, insns)
    return out


def strings():
    """{label: text} for data labels whose first item is an .asciz."""
    out = {}
    for p in (ROOT / "asm" / "data").rglob("*.s"):
        label = None
        for line in p.read_text(encoding="utf-8", errors="replace").splitlines():
            m = DLABEL.match(line)
            if m:
                label = m.group(1)
                continue
            if label:
                a = ASCIZ.match(line)
                if a:
                    out[label] = a.group(2)
                if line.strip() and not line.strip().startswith((".align", ".size")):
                    label = None if not a else None
    return out


def pending_renames():
    """{old: new} of config/renames.tsv rows whose new name the symbols do not have yet."""
    out = {}
    tsv = ROOT / "config" / "renames.tsv"
    syms = (ROOT / "config" / "symbol_addrs.txt").read_text(encoding="utf-8", errors="replace")
    if tsv.is_file():
        for line in tsv.read_text(encoding="utf-8").splitlines():
            parts = line.split("\t")
            if line.startswith("#") or len(parts) < 3:
                continue
            if not re.search(r"^" + re.escape(parts[1].strip()) + r"\s*=", syms, re.M):
                out[parts[0].strip()] = parts[1].strip() + " (renames.tsv" + (
                    f", {parts[3].strip()}" if len(parts) > 3 and parts[3].strip() else "") + ")"
    return out


def bottom_up(names, callees):
    """Names ordered callees first (a DFS post-order over calls inside the set; cycles cut)."""
    order, seen = [], set()

    def visit(n, stack):
        if n in seen:
            return
        seen.add(n)
        stack.add(n)
        for c in sorted(callees.get(n, ())):
            if c in names and c not in stack:
                visit(c, stack)
        stack.discard(n)
        order.append(n)
    for n in names:
        visit(n, set())
    return order


def unit_name(arg, units):
    arg = arg.replace("\\", "/").removesuffix(".c")
    for u, _, _ in units:
        if u == arg or u.split("/")[-1] == arg.split("/")[-1]:
            return u
    return None


def main(argv):
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    if not (ROOT / "asm").is_dir():
        sys.exit("asm/ is missing: run python configure.py --split")
    units = fnindex.units()
    fns = all_functions()
    by_vram = {v[1]: n for n, v in fns.items()}
    strs = strings()
    prop_name, prop_addr = fnindex.proposed_names()
    pend = pending_renames()
    hb_where, hb_first, hb_lines = fnindex.handbook()
    callers = {}
    calls = {}
    for n, (_, _, _, insns) in fns.items():
        cs = set()
        for mn, ops in insns:
            if JUMP.match(mn):
                t = ops.split(",")[-1].strip().strip('"')
                if t in fns and t != n:
                    cs.add(t)
            for m in REF.finditer(ops):
                if m.group(1) != "hi" and m.group(2) in fns and m.group(2) != n:
                    cs.add(m.group(2))
        calls[n] = cs
        for c in cs:
            callers.setdefault(c, set()).add(n)

    def label(n):
        p = pend.get(n) or (prop_name.get(n) or (None,))[0]
        return n + (f" [-> {p}]" if p else "")

    out_dir = ROOT / "build" / "namepack"
    out_dir.mkdir(parents=True, exist_ok=True)
    for arg in argv:
        unit = unit_name(arg, units)
        if unit is None:
            print(f"{arg}: not a code unit of config/main.yaml", file=sys.stderr)
            continue
        is_c = any(u == unit and c for u, _, c in units)
        src_rel = f"src/{unit}.c"
        src = fnindex.Source(ROOT / src_rel) if is_c else None
        linked = guarded.asm_linked(unit, src_rel) if is_c else {}
        guards = guarded.guarded(unit, src_rel) if is_c else set()
        names = [n for n, v in sorted(fns.items(), key=lambda kv: kv[1][1]) if v[0] == unit]
        lines = [f"namepack {unit}: {len(names)} functions, bottom-up (callees first). "
                 "Proposed names in [-> ...]. Never commit this file (it quotes the game's strings).", ""]
        for n in bottom_up(names, calls):
            _, vram, size, insns = fns[n]
            if not is_c:
                state = "asm"
            elif n in guards:
                state = "guarded"
            elif n in linked:
                state = "asm"
            else:
                state = "C"
            prop = pend.get(n) or (prop_name.get(n) or prop_addr.get(vram) or (None,))[0]
            lines.append(f"== {n}  0x{vram:06X}  {size} bytes  {state}" + (f"  proposed: {prop}" if prop else ""))
            if src is not None:
                i = src.line_of(n)
                c = src.comment_above(i) if i is not None else ""
                if c:
                    lines.append(f"  comment: {c}")
            cin = sorted(callers.get(n, ()), key=lambda x: fns[x][1])
            if cin:
                lines.append("  callers: " + ", ".join(
                    label(c) + ("" if fns[c][0] == unit else f" ({fns[c][0].split('/')[-1]})") for c in cin))
            cout = sorted(calls.get(n, ()), key=lambda x: fns[x][1])
            if cout:
                lines.append("  calls: " + ", ".join(
                    label(c) + ("" if fns[c][0] == unit else f" ({fns[c][0].split('/')[-1]})") for c in cout))
            reads, writes, addrs, used = [], [], [], []
            for mn, ops in insns:
                for m in REF.finditer(ops):
                    sym = m.group(2)
                    if sym in fns or m.group(1) == "hi":
                        continue
                    key = sym + (f"+{m.group(3)}" if m.group(3) else "")
                    if sym in strs:
                        if sym not in used:
                            used.append(sym)
                        continue
                    lst = reads if mn in LOADS else writes if mn in STORES else addrs
                    if key not in lst:
                        lst.append(key)
            for title, lst in (("reads", reads), ("writes", writes), ("address of", addrs)):
                if lst:
                    lines.append(f"  {title}: " + ", ".join(label(x) if x in prop_name or x in pend else x for x in lst))
            for s in used:
                t = strs[s]
                lines.append(f"  string {s}: {t if len(t) <= STRING_MAX else t[:STRING_MAX] + '...'}")
            keys = [n, vram] + ([fnindex.demangle(n)] if fnindex.demangle(n) else [])
            seen = set()
            for k in keys:
                if k in hb_first and hb_first[k][0] not in seen:
                    ln = hb_first[k][0]
                    seen.add(ln)
                    secs = ", ".join(hb_where.get(k, []))
                    text = " ".join(hb_lines[ln].split())
                    lines.append(f"  handbook ({secs}) line {ln + 1}: {text[:220]}")
            lines.append("")
        path = out_dir / f"{unit.split('/')[-1]}.txt"
        path.write_text("\n".join(lines), encoding="utf-8", newline="\n")
        print(f"wrote {path.relative_to(ROOT).as_posix()} ({len(names)} functions)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
