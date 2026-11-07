#!/usr/bin/env python3
"""Read a tools/mwdump.py dump: what the allocator did with each virtual register.

    python tools/mwdump_read.py DUMP [--class GPR|FPR|all] [--vreg N] [--stage NAME] [--sched]
    python tools/mwdump_read.py DUMP --sim [--what renum:vA:vB ...] [--target v35=s3,v41=s5]

DUMP is the folder mwdump.py printed. The default output is, per allocator pass of the class:
the colouring order (first coloured first), each virtual register's register, spill weight,
neighbour count, neighbours and where the PCode before allocation defines and uses it. --stage
prints one PCode stage (by a part of its name), --sched the scheduler's picks. --sim replays the
colourer on the captured graph and tries what-ifs (see what_if); the graph is fixed, so a what-if
says what a new numbering or edge would do, not whether a source edit gives it.
"""
import argparse
import json
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path

GPR = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
       "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]
SPILLED = 0x1
COALESCED = 0x4
SKIP = ("nop", ".start", ".end", "jal", "jalr")  # calls hide their target register in the PCode


def reg_name(cls, n):
    if n is None or n < 0:
        return "SPILL"
    if cls == "GPR" and n < 32:
        return GPR[n]
    if cls == "FPR":
        return f"f{n}"
    return f"{cls.lower()}{n}"


def instance(artifact):
    """The number of the function in the compile: the prefix of its dump files (same-named C++
    members of different classes are told apart by it)."""
    return int(artifact["json"].split("-", 1)[0])


class Dump:
    def __init__(self, folder):
        folder = Path(folder)
        self.dir = folder / "capture" if (folder / "capture").is_dir() else folder
        self.manifest = json.loads((self.dir / "manifest.json").read_text(encoding="utf-8"))
        self.functions = sorted({(instance(a), a["function"]) for a in self.manifest["artifacts"] if a["kind"] == "pcode"})

    def pick(self, want=None):
        """(number, name) from a function number or name; the first one by default."""
        if want is None:
            return self.functions[0]
        for f in self.functions:
            if str(f[0]) == want or f[1] == want:
                return f
        sys.exit("functions in this dump: " + ", ".join(f"{n} {m}" for n, m in self.functions))

    def stages(self, f):
        return [a for a in self.manifest["artifacts"] if a["kind"] == "pcode" and instance(a) == f[0]]

    def stage(self, f, part):
        for a in self.stages(f):
            if part in a["stage"]:
                return a
        return None

    def graph(self, f, part):
        a = self.stage(f, part)
        return json.loads((self.dir / a["json"]).read_text(encoding="utf-8"))["graph"] if a else None

    def passes(self, f):
        return [json.loads((self.dir / a["json"]).read_text(encoding="utf-8"))
                for a in self.manifest["artifacts"] if a["kind"] == "regalloc" and instance(a) == f[0]]


def references(graph, cls):
    """{vreg: [(instruction id, mnemonic, is_def)]} from a PCode stage."""
    refs = {}
    for b in graph["blocks"]:
        for ins in b["instructions"]:
            for op in ins["operands"]:
                if op.get("kind") == "register" and op.get("register_class_name") == cls:
                    is_def = bool(int(op["attributes"], 16) & 2)
                    refs.setdefault(op["register"], []).append((ins["id"], ins["opcode"]["mnemonic"], is_def))
    return refs


def describe_refs(rs):
    defs = [f"{i}:{m}" for i, m, d in rs if d]
    uses = [f"{i}:{m}" for i, m, d in rs if not d]
    return "def " + (",".join(defs[:3]) or "-") + (",+" if len(defs) > 3 else "") + \
           " use " + (",".join(uses[:4]) or "-") + (",+" if len(uses) > 4 else "")


def print_pass(p, refs):
    cls = p["class"]["name"]
    g = p.get("graph")
    print(f"\n== {cls}: {p['node_count']} registers, colouring order (first coloured first)"
          + ("" if p.get("colorgraph_result", 1) else "; SPILLED, the allocator runs this class again"))
    if not g:
        for n in p["nodes"]:
            print(f"  {n['priority']:3d} v{n['virtual_register']} -> {reg_name(cls, n['physical_register'])} [{n['flags']}]")
        return
    nodes = g["nodes"]
    first = g["first_virtual"]

    def show(i):
        if i < first:
            return f"${reg_name(cls, i)}"
        c = nodes[i]["color"]
        return f"v{i}={reg_name(cls, c)}"
    hidden = 0
    for n in p["nodes"]:
        i = n["virtual_register"]
        node = nodes[i] if 0 <= i < len(nodes) else None
        if node is None:
            continue
        nb = sorted(node["neighbours"])
        if i not in refs and not nb:
            hidden += 1
            continue
        weight = f" weight {node['weight']}" if node["weight"] else ""
        flags = " SPILL" if node["flags"] & SPILLED else ""
        print(f"  {n['priority']:3d} v{i:<4d} -> {reg_name(cls, node['color']):5s} degree {len(nb):<3d}{weight}{flags} {describe_refs(refs.get(i, []))}")
        virt = [show(x) for x in nb if x >= first]
        phys = [reg_name(cls, x) for x in nb if x < first and not (cls == "GPR" and x == 0)]
        print(f"       against: {' '.join(virt) or '-'}" + (f" | {' '.join(phys)}" if phys else ""))
    if hidden:
        print(f"  ({hidden} virtual registers with no uses left are not shown)")
    gone = [x for x in nodes[first:] if x["flags"] & COALESCED]
    if gone:
        print("  coalesced away: " + " ".join(f"v{x['reg']}" for x in gone))


def print_vreg(passes, refs_by_cls, want):
    for p in passes:
        g = p.get("graph")
        cls = p["class"]["name"]
        if not g or want >= len(g["nodes"]):
            continue
        n = g["nodes"][want]
        if not n["neighbours"] and want not in refs_by_cls.get(cls, {}):
            continue
        order = [x["virtual_register"] for x in p["nodes"]]
        pos = order.index(want) if want in order else None
        print(f"{cls} v{want}: register {reg_name(cls, n['color'])}, colouring position {pos} of {len(order)}, "
              f"weight {n['weight']}, flags 0x{n['flags']:04x}")
        print("  neighbours: " + " ".join((f"${reg_name(cls, x)}" if x < g["first_virtual"]
                                           else f"v{x}={reg_name(cls, g['nodes'][x]['color'])}") for x in sorted(n["neighbours"])))
        print("  refs: " + describe_refs(refs_by_cls.get(cls, {}).get(want, [])))


def print_sched(d):
    """The scheduler's picks: the chosen instruction and the others that were ready."""
    p = d.dir / "scheduler.json"
    if not p.is_file():
        return print("no scheduler picks")
    current = None
    for e in json.loads(p.read_text(encoding="utf-8")):
        ready = e["ready"]
        if e["function"] != current:
            current = e["function"]
            print(f"== {current}")
        if e["selected_index"] is None:  # nothing can start: the next cycle
            continue
        n = ready[e["selected_index"]]

        def show(x):
            return f"{x.get('text', '?'):32s} earliest {x['earliest_issue_cycle']:<3d} deadline {x['critical_deadline_cycle']:<3d} " \
                   f"height {x['critical_path_length']:<3d} waits {x['pending_predecessors']}"
        print(f"{e['sequence']:5d} {show(n)}")
        for i, x in enumerate(ready):
            if i != e["selected_index"] and x["pending_predecessors"] == 0:
                print(f"        over {show(x)}")


def simulate(g, sweep_key=None, add=(), remove=()):
    """Replay the colourer's simplify and select phases on a captured graph (Coloring.c as the
    disassembly shows it, the same in 2.3 and 3.0): sweeps over ascending virtual registers push
    every node with fewer than k neighbours left, the last pushed is coloured first, and each
    takes the lowest free register of the volatile set, widened by the next saved register when
    none is free. sweep_key changes the sweep order (a what-if renumbering). Returns (order,
    {vreg: colour})."""
    first, end, nodes = g["first_virtual"], g["end"], g["nodes"]
    adj = {n["reg"]: set(n["neighbours"]) for n in nodes}
    for a, b in add:
        adj[a].add(b)
        adj[b].add(a)
    for a, b in remove:
        adj[a].discard(b)
        adj[b].discard(a)
    paired = {n["reg"] for n in nodes if n["flags"] & 0x200}
    weight = {n["reg"]: n["weight"] for n in nodes}
    flags = {n["reg"]: n["flags"] for n in nodes}
    live = [n["reg"] for n in nodes[first:end] if not n["flags"] & COALESCED]
    live.sort(key=sweep_key or (lambda r: r))
    degree = {}
    for n in nodes:
        r = n["reg"]
        degree[r] = sum(2 if (r in paired or x in paired) else 1 for x in adj[r])
    gone, stack = set(), []

    def push(r):
        gone.add(r)
        stack.append(r)
        for x in adj[r]:
            degree[x] -= 2 if (r in paired or x in paired) else 1
    while True:
        changed = False
        rest = []
        for r in live:
            if r in gone:
                continue
            if degree[r] < g["k"]:
                push(r)
                changed = True
            else:
                rest.insert(0, r)
        if changed:
            continue
        if not rest:
            break

        def cost(r):
            if flags[r] & 0x80:
                return float("inf")
            if flags[r] & 0x400:
                return 1e30
            return weight[r] / degree[r] if degree[r] else 0.0
        best = rest[0]
        for r in rest[1:]:
            if cost(r) < cost(best):
                best = r
        push(best)
    colour = {n["reg"]: n["reg"] for n in nodes[:first]}
    avail = 0
    for r in g["volatile"]:
        avail |= 1 << r
    next_saved = g["saved_start"]
    order = stack[::-1]
    for r in order:
        while True:
            free = avail
            for x in adj[r]:
                c = colour.get(x)
                if c is None or c < 0:
                    continue
                free &= ~((3 if x in paired else 1) << c)
            if free:
                if r in paired:
                    c = next((i for i in range(0, first, 2) if free >> i & 3 == 3), -1)
                else:
                    c = (free & -free).bit_length() - 1
                colour[r] = c
                break
            if next_saved < len(g["saved"]):
                avail |= 1 << g["saved"][next_saved]
                next_saved += 1
                continue
            colour[r] = -1
            break
    return order, colour


def parse_reg(cls, text):
    t = text.lstrip("$")
    if cls == "GPR" and t in GPR:
        return GPR.index(t)
    return int(t.lstrip("fr"))


def what_if(p, what, target, k=None):
    """--what renum:vA:vB (A takes its place in the sweep just after B), swap:vA:vB, add:vA:vB,
    del:vA:vB, several joined by +; --target v35=s3,v41=s5 also searches single renumberings that give the target;
    --k N reports the effect of another register count on the simplify phase."""
    cls = p["class"]["name"]
    g = p["graph"]
    print(f"k = {g['k']}, reserved: {' '.join(reg_name(cls, r) for r in g.get('reserved', []))}")
    order, colour = simulate(g)
    actual = [n["virtual_register"] for n in p["nodes"]]
    actual_colour = {n["reg"]: n["color"] for n in g["nodes"][g["first_virtual"]:] if n["reg"] in order}
    same_order = order == actual
    same_colour = all(colour[r] == actual_colour[r] for r in order)
    print(f"simulator on the unchanged graph: order {'reproduced' if same_order else 'DIFFERS'}, "
          f"registers {'reproduced' if same_colour else 'DIFFER'} ({len(order)} nodes, k = {g['k']})")
    if not same_colour or not same_order:
        print("  first order difference: " + next((f"position {i}: sim v{a}, actual v{b}" for i, (a, b) in enumerate(zip(order, actual)) if a != b), "-"))

    def report(name, key=None, add=(), remove=()):
        _, c = simulate(g, key, add, remove)
        changes = [f"v{r} {reg_name(cls, colour[r])}->{reg_name(cls, c[r])}" for r in order if c[r] != colour[r]]
        print(f"{name}: " + (" ".join(changes) or "no register changes"))
        return c
    if k is not None:
        _, c = simulate(dict(g, k=k))
        print(f"k = {k}: " + (" ".join(f"v{r} {reg_name(cls, colour[r])}->{reg_name(cls, c[r])}" for r in order if c[r] != colour[r]) or "no register changes"))
    for w in what:
        key, add, remove = None, [], []
        seq = sorted(order)
        for part in w.split("+"):
            kind, a, b = part.split(":")
            a, b = int(a.lstrip("v")), int(b.lstrip("v"))
            if kind == "renum":
                seq.remove(a)
                seq.insert(seq.index(b) + 1, a)
            elif kind == "swap":
                i, j = seq.index(a), seq.index(b)
                seq[i], seq[j] = seq[j], seq[i]
            elif kind == "add":
                add.append((a, b))
            elif kind == "del":
                remove.append((a, b))
            else:
                sys.exit(f"unknown what-if {part}")
        place = {r: i for i, r in enumerate(seq)}
        report(w, lambda r: place[r], add, remove)
    if target:
        want = {}
        for part in target.split(","):
            v, r = part.split("=")
            want[int(v.lstrip("v"))] = parse_reg(cls, r)
        print("target " + target + ": single renumberings that give it:")
        found = 0
        for a in order:
            for b in order:
                if a == b:
                    continue
                _, c = simulate(g, lambda r: (b, 1) if r == a else (r, 0))
                if all(c.get(v) == x for v, x in want.items()):
                    side = [f"v{r} {reg_name(cls, colour[r])}->{reg_name(cls, c[r])}" for r in order if c[r] != colour[r] and r not in want]
                    print(f"  v{a} just after v{b}" + (f" (also {' '.join(side)})" if side else ""))
                    found += 1
                    if found >= 20:
                        print("  ...")
                        return
        if not found:
            print("  none")


def objdump_functions(obj, root):
    """{symbol: [(mnemonic, operands)]} of an object, from the project's objdump."""
    exe = root / "build" / "tools-shared" / "binutils" / "mips-ps2-decompals-objdump.exe"
    out = subprocess.run([str(exe), "-d", "-M", "gpr-names=numeric,fpr-names=numeric", "--no-show-raw-insn", str(obj)],
                         capture_output=True, text=True, creationflags=0x08000000, stdin=subprocess.DEVNULL).stdout
    funcs, rows = {}, None
    for line in out.splitlines():
        m = re.match(r"^[0-9a-f]+ <(.+)>:$", line)
        if m:
            rows = funcs.setdefault(m.group(1), [])
            continue
        m = re.match(r"^\s*[0-9a-f]+:\s+(\S+)\s*(.*)$", line)
        if rows is not None and m:
            rows.append((m.group(1), m.group(2)))
    return funcs


def regs_of_asm(text):
    """Register operands of an objdump line (numeric names), in order, without $zero."""
    out = []
    for f, n in re.findall(r"\$(f?)(\d+)", text):
        if not f and n == "0":
            continue
        out.append(("f" if f else "r") + n)
    return tuple(out)


def regs_of_pcode(ins):
    out = []
    for op in ins["operands"]:
        if op.get("kind") == "register" and op.get("register_class_name") in ("GPR", "FPR"):
            if op["register_class_name"] == "GPR" and op["register"] == 0:
                continue
            out.append(("r" if op["register_class_name"] == "GPR" else "f") + str(op["register"]))
    return tuple(out)


def check_against_object(capture, obj, root):
    """Do the last dump stage's instructions use the object's registers? Delay slots are filled
    after that stage, so this compares the two as multisets of register lists, nops aside. Each
    dumped function must agree with an object function of its name (or its mangled name)."""
    d = Dump(capture)
    funcs = objdump_functions(obj, root)
    results, good = [], True
    for f in d.functions:
        last = d.stages(f)[-1]
        g = json.loads((d.dir / last["json"]).read_text(encoding="utf-8"))["graph"]
        pcode = [i for b in g["blocks"] for i in b["instructions"] if i["opcode"]["mnemonic"] not in SKIP]
        have = Counter(regs_of_pcode(i) for i in pcode)
        names = [n for n in funcs if n == f[1] or n.startswith(f[1] + "__")]
        match, why = None, f"{f[1]} is not in the object"
        for n in names:
            asm = [t for m, t in funcs[n] if m not in SKIP]
            want = Counter(regs_of_asm(t) for t in asm)
            if have == want:
                match = (n, len(asm))
                break
            only_dump, only_obj = list((have - want).elements()), list((want - have).elements())
            why = (f"{f[1]} differs at {last['stage']}: {len(only_dump)} register lists only in the dump "
                   f"({only_dump[:3]}), {len(only_obj)} only in the object ({only_obj[:3]})")
        if match:
            results.append(f"OK, {match[0]}: {match[1]} instructions at {last['stage']}")
        else:
            good = False
            results.append("FAILED, " + why)
    return good, "; ".join(results)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("dump")
    ap.add_argument("--class", dest="cls", default="GPR", help="GPR, FPR or all (default GPR)")
    ap.add_argument("--vreg", type=int)
    ap.add_argument("--stage")
    ap.add_argument("--sched", action="store_true")
    ap.add_argument("--sim", action="store_true", help="replay the colourer; with --what and --target")
    ap.add_argument("--what", action="append", default=[])
    ap.add_argument("--target")
    ap.add_argument("--k", type=int, help="with --sim: try another register count in simplify")
    ap.add_argument("--function", help="a function's number or name, when the dump has several")
    args = ap.parse_args()
    d = Dump(args.dump)
    if args.sched:
        return print_sched(d)
    if not d.functions:
        sys.exit("no function in this dump")
    func = d.pick(args.function)
    if len(d.functions) > 1:
        print("functions in this dump (--function N): " + ", ".join(f"{n} {m}" for n, m in d.functions))
    if args.stage:
        a = d.stage(func, args.stage)
        if not a:
            sys.exit("stages: " + ", ".join(x["stage"] for x in d.stages(func)))
        print((d.dir / a["text"]).read_text(encoding="utf-8"))
        return
    print(f"{func[1]}: {', '.join(a['stage'] for a in d.stages(func))}")
    before = d.graph(func, "before-register-allocation")
    passes = d.passes(func)
    refs_by_cls = {c: references(before, c) for c in ("GPR", "FPR")} if before else {}
    if args.vreg is not None:
        return print_vreg(passes, refs_by_cls, args.vreg)
    if args.sim:
        for p in passes:
            if p["class"]["name"] == args.cls and p.get("graph"):
                what_if(p, args.what, args.target, args.k)
        return
    for p in passes:
        if args.cls != "all" and p["class"]["name"] != args.cls:
            continue
        print_pass(p, refs_by_cls.get(p["class"]["name"], {}))


if __name__ == "__main__":
    main()
