#!/usr/bin/env python3
"""Find open known compiler differences in the game's own assembly, before anyone drafts C.

    python tools/kindscan.py                 one line per game function that shows any:
                                             "UNIT NAME STATE D:COUNT ..." (STATE asm, guarded)
    python tools/kindscan.py NAME...         the same for these functions (any state, exact too)
    python tools/kindscan.py --report        also write build/kindscan.tsv (every function)
    python tools/kindscan.py --measure       fires per difference on exact functions (must be 0)
                                             and on rows docs/hard-kinds.tsv gives a kind
    python tools/kindscan.py --selftest      the named functions of matching-notes' list fire,
                                             and no exact function fires a strict rule

The target's instructions come from asm/nonmatchings/game (functions still linked from assembly,
bare or guarded) and asm/matchings/game (exact functions, the false-positive check). Numbers are
docs/matching-notes.md "Known compiler differences"; a function showing a strict one can reach a
guarded draft at best. An advisory rule (ADVISORY) also fires on an exact function: it marks a
function, it does not rule it out. Rules, each on the target alone:
  16   loop unrolled by 8: inside a loop (a label and a backward branch to it), 8 loads or stores
       of one opcode, base register (and stored register) at offsets o, o+d, ..., o+7d, and a
       register the loop steps by 8 and compares (`slt`/`slti`). A loop stepping its counter by 1
       over 8-byte records (`battle_script_begin`, exact) does not count.
  19   advisory. An instruction left after a branch-likely slot fill: a non-`nop` after an
       unconditional `b`/`j`/`jr` and its slot, with no label and no jump-table entry (asm/data
       `jtbl_*`: case blocks carry no label) before it (cdraft18's d19.py), counted only when the
       same instruction is the slot of a branch-likely in the function. The build's compiler
       leaves one in `script_resolve_ref` too.
  20   a loaded value zero-extended to 64 bits: `dsll32 r, s, 0`, then `dsrl32 r, r, 0` within six
       instructions, s last written by `lbu`/`lhu`/`lw` in the same block. The sign-extending
       `dsll32`/`dsra32` pairs some "20" rows describe are not counted.
  22   the second pipeline: `mult1`, `multu1`, `div1`, `divu1`, `mflo1`, `mfhi1`, `madd1`.
  25   0.0f stored from a compare register: `swc1 $fN` whose last write was `mtc1 $zero, $fN`,
       with a `c.*.s` reading $fN in between.
  15   a low-half mask through a register: `ori r, $zero, 0xFFFF`, then `and` reading r.
  34   a wrap to zero kept as a branch: `slt/slti $at`; `beql $at, $zero, L` with slot
       `X = 0`; `addiu X, X, 1`; label L.
  33b  a loop's back branch with a `nop` slot, its target a `lui` right after an unconditional
       `b` and its slot, and the branch's own block at an 8-aligned label padded by a `nop`
       (gamefree8's `hit_area_build`; without the padded label the build's compiler leaves the
       slot empty too: `snd_cmd_song`, `movie_read_pump`, `script_op_light_remove`, exact).
  12   an address-taken byte parameter stored whole and read signed: `sw $aN/$tN, X($sp)`, later
       `lb r, X($sp)` (`track_set_alpha`; 2.3 stores `sb` at X+3 and reads `lbu`).
Tried and dropped (fire on exact functions): 14 as `lbu` at o+3, o+2, o+1, o from one base
(`script_op_script_select` reads its bytes that way, exact; `colornode_set_color` reads 0..3);
21 as `mtc1`, `nop`, then an instruction not reading the register (7 exact functions); 6 as
`beqz`/`bnez`, `nop`, `b`, `nop` over to the next label (23); 18 as `slt`/`sltu`, `bnel`/`beql`
on its result, `andi 0xFF` in the slot (3).
"""
import argparse
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ASM = ROOT / "asm"
SRC = ROOT / "src" / "game"
TSV = ROOT / "build" / "kindscan.tsv"
KINDS_TSV = ROOT / "docs" / "hard-kinds.tsv"
DIFFS = ["16", "19", "20", "22", "25", "15", "34", "33b", "12"]
# Advisory rules: the shape is the difference's, but the build's compiler also gives it in an exact
# function (listed), so a hit marks a function, it does not rule it out. The rest are strict.
ADVISORY = {"19": {"script_resolve_ref"}}

INS = re.compile(r"\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*)")
LABEL = re.compile(r"\s*(\.L\w+|L\w+):")
MEM = re.compile(r"(-?(?:0x[0-9A-Fa-f]+|\d+))\((\$\w+)\)$")
STORES = {"sb", "sh", "sw", "sd", "sq", "swc1", "sqc2"}
LOADS = {"lb", "lbu", "lh", "lhu", "lw", "lwu", "ld", "lq", "lwc1", "lqc2"}
UNCOND = {"b", "j", "jr"}
BRANCH = re.compile(r"^(b\w*|j|jal|jalr|jr|bc1\w+)$")
LIKELY = re.compile(r"^b\w*l$")
PIPE1 = {"mult1", "multu1", "div1", "divu1", "mflo1", "mfhi1", "madd1", "maddu1", "mtlo1", "mthi1"}
ZERO_MOVE = {"paddub", "addu", "daddu", "or", "move"}


class Ins:
    __slots__ = ("addr", "op", "args", "label_before", "text")

    def __init__(self, addr, op, args):
        self.addr, self.op = addr, op
        self.args = [a.strip() for a in args.split(",")] if args else []
        self.label_before = None
        self.text = op + " " + ",".join(self.args)


def parse(path):
    """The function's instructions in order; each knows the label (if any) right before it."""
    out, pending, started = [], None, False
    for l in path.read_text(encoding="utf8", errors="replace").splitlines():
        s = l.strip()
        if s.startswith("glabel") or s.startswith("alabel"):
            started = True
            continue
        if s.startswith("endlabel"):
            break
        m = LABEL.match(l)
        if m:
            pending = m.group(1)
            continue
        m = INS.match(l)
        if m and started:
            i = Ins(int(m.group(1), 16), m.group(2), m.group(3).split("#")[0].strip())
            i.label_before = pending
            pending = None
            out.append(i)
    return out


def num(s):
    return int(s, 0)


def mem(i):
    m = MEM.match(i.args[-1]) if i.args else None
    return (num(m.group(1)), m.group(2)) if m else None


def dest(i):
    """The register an instruction writes (first operand), or None."""
    if not i.args or i.op in STORES or BRANCH.match(i.op) or i.op.startswith("c.") or i.op in ("mtc1", "ctc1"):
        return i.args[1] if i.op in ("mtc1", "ctc1") and len(i.args) > 1 else None
    return i.args[0]


def targets(ins):
    lab = {i.label_before: n for n, i in enumerate(ins) if i.label_before}
    return lab


def branch_target(i):
    if BRANCH.match(i.op) and i.args and i.args[-1].startswith(".L"):
        return i.args[-1]
    return None


def d16(ins, lab):
    hits = 0
    seen = set()
    for j, b in enumerate(ins):
        t = branch_target(b)
        if t is None or t not in lab or lab[t] > j:
            continue
        body = ins[lab[t]:j + 2]
        # the loop's counter: stepped by 8 and compared in the loop
        stepped = {x.args[0] for x in body if x.op in ("addiu", "daddiu") and len(x.args) == 3
                   and x.args[0] == x.args[1] and x.args[2] == "0x8"}
        if not any(x.op in ("slt", "slti", "sltu", "sltiu") and x.args[1] in stepped for x in body):
            continue
        groups = defaultdict(set)
        for x in body:
            if x.op in STORES or x.op in LOADS:
                m = mem(x)
                if m:
                    key = (x.op, m[1], x.args[0] if x.op in STORES else "")
                    groups[key].add(m[0])
        for key, offs in groups.items():
            if len(offs) < 8:
                continue
            so = sorted(offs)
            ok = False
            for a in so:
                for c in so:
                    d = c - a
                    if d <= 0:
                        continue
                    if all(a + k * d in offs for k in range(8)):
                        ok = True
                        break
                if ok:
                    break
            if ok and (lab[t], j) not in seen:
                seen.add((lab[t], j))
                hits += 1
    return hits


_JTBL = None


def jtbl_targets():
    """Every address a jump table in asm/data names: case blocks carry no label in asm/."""
    global _JTBL
    if _JTBL is None:
        _JTBL = set()
        for p in (ASM / "data").glob("*.s"):
            inside = False
            for l in p.read_text(encoding="utf8", errors="replace").splitlines():
                if l.startswith("dlabel"):
                    inside = l.split()[1].startswith("jtbl_")
                elif inside:
                    m = re.search(r"\.word 0x([0-9A-Fa-f]{8})", l)
                    if m:
                        _JTBL.add(int(m.group(1), 16))
    return _JTBL


def d19(ins, lab):
    slots = {ins[n + 1].text for n, i in enumerate(ins[:-1]) if LIKELY.match(i.op)}
    jt = jtbl_targets()
    n = 0
    for k in range(2, len(ins)):
        x = ins[k]
        if ins[k - 2].op in UNCOND and x.label_before is None and x.addr not in jt \
                and x.op != "nop" and x.text in slots:
            n += 1
    return n


def d20(ins, lab):
    n = 0
    for k in range(1, len(ins) - 1):
        a = ins[k]
        if a.op != "dsll32" or len(a.args) != 3 or a.args[2] not in ("0", "0x0"):
            continue
        b = None
        for x in ins[k + 1:k + 7]:
            if x.op == "dsrl32" and x.args[0] == x.args[1] == a.args[0] and x.args[2] in ("0", "0x0"):
                b = x
                break
            if dest(x) == a.args[0] or reads(x, a.args[0]) or x.label_before is not None:
                break
        if b is not None:
            src = a.args[1]
            for p in range(k - 1, max(-1, k - 12), -1):
                if dest(ins[p]) == src:
                    if ins[p].op in ("lbu", "lhu", "lw"):
                        n += 1
                    break
                if ins[p].label_before is not None:
                    break
    return n


def d22(ins, lab):
    return sum(1 for i in ins if i.op in PIPE1)


def d25(ins, lab):
    n = 0
    for k, i in enumerate(ins):
        if i.op != "swc1":
            continue
        f = i.args[0]
        compared = False
        for p in range(k - 1, -1, -1):
            x = ins[p]
            if x.op in ("jal", "jalr"):
                break
            if x.op.startswith("c.") and f in x.args:
                compared = True
            if dest(x) == f:
                if x.op == "mtc1" and x.args[0] == "$zero" and compared:
                    n += 1
                break
    return n


def d15(ins, lab):
    n = 0
    for k, i in enumerate(ins):
        if i.op == "ori" and len(i.args) == 3 and i.args[1] == "$zero" and i.args[2] == "0xFFFF":
            r = i.args[0]
            for x in ins[k + 1:]:
                if x.op == "and" and r in x.args[1:]:
                    n += 1
                    break
                if dest(x) == r:
                    break
    return n


def is_zero_move(i, x):
    return i.op in ZERO_MOVE and i.args and i.args[0] == x and all(a == "$zero" for a in i.args[1:])


def d34(ins, lab):
    n = 0
    for k in range(len(ins) - 3):
        a, b, s, c = ins[k:k + 4]
        if a.op in ("slt", "slti", "sltu", "sltiu") and a.args[0] == "$at" and b.op == "beql" \
                and b.args[:2] == ["$at", "$zero"] and s.args and is_zero_move(s, s.args[0]) \
                and c.op == "addiu" and c.args[0] == c.args[1] == s.args[0] and c.args[2] == "0x1" \
                and k + 4 < len(ins) and ins[k + 4].label_before == b.args[2]:
            n += 1
    return n


def reads(i, r):
    args = i.args if dest(i) is None else i.args[1:]
    return any(r == a or ("(" + r + ")") in a for a in args)


def d33b(ins, lab):
    n = 0
    for j, b in enumerate(ins[:-1]):
        t = branch_target(b)
        if t is None or t not in lab or lab[t] > j or b.op in UNCOND or LIKELY.match(b.op) or b.op.startswith("j"):
            continue
        if ins[j + 1].op != "nop":
            continue
        h = lab[t]
        if h < 2 or ins[h - 2].op != "b":
            continue
        head = ins[h]
        r = dest(head)
        if head.op != "lui":
            continue
        # the back branch's own block starts at an 8-aligned label padded by a `nop`
        q = j
        while q > 0 and ins[q].label_before is None:
            q -= 1
        if q == h or ins[q].addr % 8 or ins[q - 1].op != "nop":
            continue
        # the head is safe on the fall-through path when it is overwritten before it is read
        safe = False
        for x in ins[j + 2:j + 30]:
            if reads(x, r):
                break
            if dest(x) == r:
                safe = True
                break
        if safe:
            n += 1
    return n


ARGREGS = {"$a0", "$a1", "$a2", "$a3", "$t0", "$t1", "$t2", "$t3"}


def d12(ins, lab):
    stored, n = set(), 0
    for i in ins:
        if i.op == "sw" and len(i.args) == 2 and i.args[0] in ARGREGS and i.args[1].endswith("($sp)"):
            stored.add(i.args[1])
        elif i.op == "lb" and len(i.args) == 2 and i.args[1] in stored:
            n += 1
    return n


RULES = {"16": d16, "19": d19, "20": d20, "22": d22, "25": d25, "15": d15, "34": d34, "33b": d33b, "12": d12}


def scan_file(path):
    ins = parse(path)
    lab = targets(ins)
    return {d: c for d, f in RULES.items() if (c := f(ins, lab))}


def functions():
    """(unit, name, state, path) for every game function with assembly: asm, guarded, exact."""
    out = []
    for c in sorted(SRC.glob("game_*.c")):
        lines = c.read_text(encoding="utf8", errors="replace").splitlines()
        for n, l in enumerate(lines):
            m = re.match(r'\s*INCLUDE_ASM\("([^"]+)", (\w+)\);', l)
            if not m:
                continue
            p = ROOT / m.group(1) / (m.group(2) + ".s")
            if p.exists():
                state = "guarded" if n > 0 and lines[n - 1].startswith("#else") else "asm"
                out.append((c.stem, m.group(2), state, p))
    for p in sorted((ASM / "matchings" / "game").glob("*/*.s")):
        out.append((p.parent.name, p.stem, "exact", p))
    return out


def fmt(r):
    return " ".join(f"{d}:{r[d]}" for d in DIFFS if d in r)


def load_kinds():
    """function -> (kind, difference) from docs/hard-kinds.tsv (every name of a row)."""
    out = {}
    for l in KINDS_TSV.read_text(encoding="utf8").splitlines():
        p = l.split("\t")
        if len(p) >= 4 and not l.startswith("#") and p[0] not in ("unit", "override"):
            for f in p[1].split(","):
                out.setdefault(f, (p[2], p[3]))
    return out


def measure(res):
    kinds = load_kinds()
    print("diff  exact  open  same-row  other-compiler  other-kind  no-row  | rows-with-N  found")
    for d in DIFFS:
        ex = [f for (u, f, s), r in res.items() if s == "exact" and d in r]
        op = [(f, kinds.get(f)) for (u, f, s), r in res.items() if s != "exact" and d in r]
        same = sum(1 for f, k in op if k and k[0] == "compiler" and k[1] in (d, d.rstrip("b")))
        othc = sum(1 for f, k in op if k and k[0] == "compiler" and k[1] not in (d, d.rstrip("b")))
        othk = sum(1 for f, k in op if k and k[0] != "compiler")
        nor = sum(1 for f, k in op if not k)
        labelled = [f for (u, f, s) in res if s != "exact" and kinds.get(f, ("", ""))[0] == "compiler"
                    and kinds[f][1] in (d, d.rstrip("b"))]
        found = sum(1 for (u, f, s), r in res.items() if f in labelled and s != "exact" and d in r)
        print(f"{d:4}  {len(ex):5}  {len(op):4}  {same:8}  {othc:14}  {othk:10}  {nor:6}  | {len(labelled):11}  {found:5}"
              + ("   exact: " + " ".join(ex[:6]) if ex else ""))


SELFTEST = {"16": ["__ct__5StageFv", "ai_crit23_value", "ai_weigh_attack_criteria", "file_init",
                   "battle_effect_damage_list", "ai_weigh_walk_criteria"],
            "19": ["sprite_record_get_corners"],
            "22": ["script_op_obj_fit_window", "board_cell_side_value_at", "board_cell_side_value_add_at",
                   "script_op_players_points_init"],
            "25": ["script_op_wait_or_button"],
            "20": ["script_op_416100_5", "layer2d_unit_set_flags"],
            "15": ["anim2d_key_msg_color"],
            "34": ["script_op_settings_menu", "script_op_ring_choice", "script_op_side1_choice"],
            "33b": ["hit_area_build"],
            "12": ["track_set_alpha"]}


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("names", nargs="*")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--measure", action="store_true")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args()
    fns = functions()
    if a.names:
        want = set(a.names)
        for u, f, s, p in fns:
            if f in want:
                print(u, f, s, fmt(scan_file(p)) or "-")
        return 0
    res = {(u, f, s): scan_file(p) for u, f, s, p in fns}
    if a.selftest:
        bad = 0
        by = {f: r for (u, f, s), r in res.items()}
        for d, names in SELFTEST.items():
            for f in names:
                ok = f in by and d in by[f]
                bad += not ok
                print(("ok   " if ok else "FAIL ") + f"{d:4} {f}" + ("" if f in by else " (no assembly)"))
        ex = []
        for (u, f, s), r in res.items():
            if s != "exact":
                continue
            strict = [d for d in r if d not in ADVISORY]
            extra = [d for d in r if d in ADVISORY and f not in ADVISORY[d]]
            if strict or extra:
                ex.append(f)
                print(f"FAIL exact function fires: {f} {fmt(r)}")
        bad += len(ex)
        n_ex = sum(1 for k in res if k[2] == "exact")
        known = sum(len(v) for v in ADVISORY.values())
        print(f"selftest: OK ({n_ex} exact functions, none fires a strict rule; {known} known advisory fires)"
              if not bad else f"selftest: {bad} failures")
        return 1 if bad else 0
    if a.measure:
        measure(res)
        return 0
    for (u, f, s), r in res.items():
        if r and s != "exact":
            print(u, f, s, fmt(r))
    cnt = Counter(d for (u, f, s), r in res.items() if s != "exact" for d in r)
    n = sum(1 for (u, f, s), r in res.items() if s != "exact" and r)
    print(f"{n} of {sum(1 for k in res if k[2] != 'exact')} asm/guarded functions: "
          + ", ".join(f"{d} {cnt[d]}" for d in DIFFS))
    if a.report:
        TSV.parent.mkdir(exist_ok=True)
        lines = ["unit\tfunction\tstate\t" + "\t".join(DIFFS) + "\n"]
        lines += [f"{u}\t{f}\t{s}\t" + "\t".join(str(r.get(d, "")) for d in DIFFS) + "\n"
                  for (u, f, s), r in res.items()]
        TSV.write_text("".join(lines), encoding="utf8", newline="\n")
        print(f"written {TSV.relative_to(ROOT).as_posix()}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
