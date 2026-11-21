#!/usr/bin/env python3
"""Equivalence gate: compare what each non-exact function does with what the original does.

    python tools/equiv_check.py [--report PATH] [--unit U] [--function F] [--no-detail]
    python tools/equiv_check.py --selftest

For every function below 100% in the objdiff report (default: the newest
build/*/report.json) that our objdiff base object defines, this reads the function from
our object and from the original's expected object, and compares their facts
(tools/mipsfn.py): calls (targets, count, order), data symbols, constants, memory accesses
(base, offset, width, signedness) and compares. Registers and instruction order do not
count. One line per function:

    OK    same facts
    NOTE  differences that cannot change behaviour, each named
    WARN  a likely behaviour difference, each named

--no-detail prints the WARN and KNOWN lines and the summary only. The exit code is 1 if
any function has a WARN that config/gate_known.txt does not list (a listed one prints as
KNOWN). Functions the report lists that our object does not define (still
INCLUDE_ASM) are counted as not decompiled and skipped.
A function config/linkcheck.txt lists is judged by tools/linkcheck.sh on the trial linked
object (ruling linkcheck1): here it prints as LINKED (with --no-detail only in the
summary's count), whatever its verdict on the base object, and never sets the exit code.
With --object (linkcheck.sh's own run) the list is not read.
"""
import argparse
import json
import os
import re
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mipsfn  # noqa: E402

ROOT = mipsfn.ROOT


# ---------------------------------------------------------------- comparing facts

def _fmt(items, n=4):
    items = list(items)
    s = ", ".join(_show(i) for i in items[:n])
    return s + (f" (+{len(items) - n} more)" if len(items) > n else "")


def _show(i):
    if isinstance(i, tuple):
        if i and i[0] == "const":
            return hex(i[1])
        if i and i[0] == "addr":
            return f"&{i[1]}"
        if i and i[0] == "shift":
            return f"{i[1]} {i[2]}"
        if len(i) == 5 and i[0] in ("load", "store"):
            k, b, o, w, s = i
            return f"{k} {b}{f'{o:+#x}' if o else ''}:{w}{'s' if s else ''}"
        if len(i) == 3 and isinstance(i[0], str):
            return f"{i[1]} {i[0]} {i[2]}"
        return " ".join(str(x) for x in i)
    return str(i)


def _diff(a, b):
    """(only in a, only in b) as Counters."""
    return a - b, b - a


def _rename(c, ren):
    """Apply a name map (our literal -> original symbol) to the strings inside a Counter."""
    if not ren:
        return c
    out = Counter()
    for k, n in c.items():
        out[_ren(k, ren)] += n
    return out


def _ren(v, ren):
    if isinstance(v, str):
        for a, b in ren.items():
            if a in v:
                v = re.sub(re.escape(a) + r"(?![0-9A-Za-z_])", b, v)
        return v
    if isinstance(v, tuple):
        return tuple(_ren(x, ren) for x in v)
    return v


def _has_unknown(item):
    return "?" in repr(item)


def compare(ours, orig):
    """(verdict, [(level, text)]) for two Facts."""
    out = []

    def warn(t):
        out.append(("WARN", t))

    def note(t):
        out.append(("NOTE", t))

    # --- literals: our own read-only data against the original's data symbols
    ren = {}
    o_refs, g_refs = Counter(ours.refs), Counter(orig.refs)
    only_o, only_g = set(o_refs) - set(g_refs), set(g_refs) - set(o_refs)
    o_vals = {}
    for (nm, w, hx), n in ours.refvals.items():
        o_vals.setdefault(nm, set()).add((w, hx))
    g_vals = {}
    for (nm, w, hx), n in orig.refvals.items():
        g_vals.setdefault(nm, set()).add((w, hx))
    for nm in sorted(only_o):
        if nm in o_vals and ours.literals:
            match = [g for g in sorted(only_g) if g_vals.get(g) == o_vals[nm] and g not in ren.values()]
            if match:
                ren[nm] = match[0]
                note(f"literal {nm} is the original's {match[0]} (same value)")
    o_refs = _rename(o_refs, ren)
    only_o, only_g = set(o_refs) - set(g_refs), set(g_refs) - set(o_refs)
    # by address (gatefp2): a symbol one side only puts in a base register for its accesses
    # is not a symbol of its own, and an address accessed through such a base counts as
    # referenced, so `lhu %lo(D_x+6)` and `addiu b, %lo(D_x); lhu 6(b)` agree. Unless the
    # two sides then reach the same addresses, the finding stays as it was, spelled as before.
    o_eff = (set(o_refs) - {_ren(n, ren) for n in ours.basesyms}) | set(_rename(ours.refacc, ren))
    g_eff = (set(g_refs) - orig.basesyms) | set(orig.refacc)
    spelled = (only_o | only_g) if o_eff == g_eff else set()
    if spelled:
        only_o, only_g = only_o - spelled, only_g - spelled
        note("the same data addresses spelled through a base register: " + _fmt(sorted(spelled)))
    o_consts, g_consts = ours.consts, orig.consts
    if only_o or only_g:
        warn("data symbols differ: " + "; ".join(
            x for x in (only_g and "original " + _fmt(sorted(only_g)),
                        only_o and "ours " + _fmt(sorted(only_o))) if x))
    elif o_refs != g_refs and not spelled:
        note("data symbol reference counts differ")

    # --- calls
    oc = [_ren(c.target, ren) for c in ours.calls]
    gc = [c.target for c in orig.calls]
    okind = Counter((c.kind, _ren(c.target, ren)) for c in ours.calls)
    gkind = Counter((c.kind, c.target) for c in orig.calls)
    a, b = _diff(Counter(gc), Counter(oc))
    if a or b:
        unk = all(_has_unknown(x) for x in list(a) + list(b))
        msg = []
        if a:
            msg.append("original " + _fmt(sorted(a.elements())))
        if b:
            msg.append("ours " + _fmt(sorted(b.elements())))
        if unk and a and b:
            note("call through a pointer of unknown origin differs: " + "; ".join(msg))
        elif set(Counter(gc)) == set(Counter(oc)):
            warn("call count differs: " + "; ".join(msg))
        else:
            warn("call targets differ: " + "; ".join(msg))
    else:
        if okind != gkind:
            note("call kinds differ (tail call against call): " + _fmt(sorted((okind - gkind) + (gkind - okind))))
        if oc != gc:
            if _rename(ours.order, ren) == orig.order:
                note("calls laid out in another order, same control-flow order")
            else:
                warn("call order differs: original " + " > ".join(gc[:6]) + "; ours " + " > ".join(oc[:6]))

    # --- arguments that are constants or addresses
    a, b = _diff(orig.argconsts, _rename(ours.argconsts, ren))
    if a or b:
        hard = [x for x in list(a) + list(b) if x[1] in ("a0", "a1", "a2", "a3", "f12", "f13", "f14", "f15")]
        msg = "; ".join(x for x in (a and "original " + _fmt(sorted(a)),
                                     b and "ours " + _fmt(sorted(b))) if x)
        if hard and not all(_has_unknown(x) for x in hard):
            # a constant argument the other side passes as a computed value is precision,
            # not a difference: only warn when both sides pass a constant to that slot
            g_slots = {(x[0], x[1]) for x in a if x in hard}
            o_slots = {(x[0], x[1]) for x in b if x in hard}
            clash = g_slots & o_slots
            if clash:
                warn("constant arguments differ: " + msg)
            else:
                note("constant arguments differ in where they are computed: " + msg)
        else:
            note("constant arguments differ (beyond a3, or unknown): " + msg)

    # --- constants
    oconst = Counter({k: v for k, v in o_consts.items()})
    if set(ours.shifts) == set(orig.shifts):
        # the same sra and srl in both: what the bits read showed of them differs only where one
        # side's value goes through a merge
        for c in (oconst, g_consts):
            for k in [k for k in c if k[0] == "shift" and k[1] in ("sra", "srl")]:
                del c[k]
    a, b = _diff(g_consts, oconst)
    if set(a) - set(oconst) or set(b) - set(g_consts):
        sa, sb = set(a) - set(oconst), set(b) - set(g_consts)
        walks = _walks(ours) + _walks(orig)
        form = {c for c in sa | sb if _loop_form(c, walks)}
        if form:
            sa, sb = sa - form, sb - form
            note("constants a loop's form accounts for: " + _fmt(sorted(form, key=repr), 3))
    else:
        sa, sb = set(), set()
    if sa or sb:
        warn("constants differ: " + "; ".join(x for x in (sa and "original " + _fmt(sorted(sa, key=repr)),
                                                         sb and "ours " + _fmt(sorted(sb, key=repr))) if x))
    elif a or b:
        note("constants used a different number of times: " + _fmt(sorted((a + b), key=repr)))

    # --- memory accesses
    om, gm = _rename(ours.mem, ren), orig.mem
    a, b = _diff(gm, om)
    if a or b:
        sa, sb = set(a) - set(om), set(b) - set(gm)
        if not sa and not sb:
            note("memory accesses repeated a different number of times: " + _fmt(sorted(a + b)))
        else:
            sa, sb = _pair_mem(sa, sb, warn, note)
            # an access through a walk on one side, where the other side reaches the same base:
            # another unrolling or a loop written out. behav_check compares each copy's value.
            copies = {x for x in sa if "[?]" in x[1] and _plain_base(x[1]) in {_plain_base(y[1]) for y in om}} | \
                     {y for y in sb if "[?]" in y[1] and _plain_base(y[1]) in {_plain_base(x[1]) for x in gm}} | \
                     {x for x in sa if _plain_base(x[1]) in {_plain_base(y[1]) for y in om if "[?]" in y[1]}} | \
                     {y for y in sb if _plain_base(y[1]) in {_plain_base(x[1]) for x in gm if "[?]" in x[1]}}
            if copies:
                sa, sb = sa - copies, sb - copies
                note("memory accesses a loop's form accounts for: " + _fmt(sorted(copies), 3))
            if sa or sb:
                warn("memory accesses differ: " + "; ".join(
                    x for x in (sa and "original " + _fmt(sorted(sa)), sb and "ours " + _fmt(sorted(sb))) if x))
            if (a - Counter(set(a))) or (b - Counter(set(b))):
                pass

    # --- compares
    a, b = _diff(_no_sra(orig.compares), _no_sra(_rename(ours.compares, ren)))
    if a or b:
        sa, sb = set(a) - set(_no_sra(ours.compares)), set(b) - set(_no_sra(orig.compares))
        known = [x for x in sa | sb if not _has_unknown(x)]
        if not sa and not sb:
            note("compares repeated a different number of times")
        elif not known:
            note("compares on values of unknown origin differ: " + _fmt(sorted(sa | sb)))
        else:
            unk_a = {x for x in sa if _has_unknown(x)}
            unk_b = {x for x in sb if _has_unknown(x)}
            ka, kb = sa - unk_a, sb - unk_b
            # a known compare on one side against an unknown-origin one of the same kind
            # on the other is analysis precision
            for x in sorted(ka):
                if any(y[0] == x[0] for y in unk_b):
                    ka.discard(x)
            for x in sorted(kb):
                if any(y[0] == x[0] for y in unk_a):
                    kb.discard(x)
            if ka or kb:
                warn("compares differ: " + "; ".join(
                    x for x in (ka and "original " + _fmt(sorted(ka)), kb and "ours " + _fmt(sorted(kb))) if x))
            else:
                note("compares differ only on values of unknown origin")

    # --- conditions: what runs only when a compare is true, and only when it is false
    oc_, gc_ = _rename(ours.conds, ren), orig.conds
    a, b = _diff(gc_, oc_)
    if a or b:
        inverted = []
        for (cmp, t, f_), n in sorted(a.items()):
            if t != f_ and b.get((cmp, f_, t)):
                inverted.append(f"{cmp[1]} {cmp[0]} {cmp[2]}" + (f" (true: {_fmt(t, 2)})" if t else
                                                                 f" (false: {_fmt(f_, 2)})"))
        if inverted:
            warn("condition inverted: " + _fmt(inverted, 3))
        else:
            note("code guarded by a condition differs in layout or content")

    # --- notes that never change behaviour
    if ours.frame != orig.frame:
        note(f"stack frame {ours.frame:#x} against {orig.frame:#x}")
    if ours.ninstr != orig.ninstr:
        note(f"{ours.ninstr} instructions against {orig.ninstr}")
    if ours.unknown or orig.unknown:
        note(f"undecoded words: ours {len(ours.unknown)}, original {len(orig.unknown)}")

    if any(l == "WARN" for l, _ in out):
        return "WARN", out
    return ("NOTE" if out else "OK"), out


def _plain_base(text):
    return text.replace("[?]", "")


def _walks(f):
    """(base description, stride) of each memory access through a walk."""
    return [(mipsfn.describe(r[1][1], 2), r[1][3]) for r in list(f.stores) + list(f.loads)
            if r[1] is not None and r[1][0] == "x"]


def _loop_form(c, walks):
    """Is this constant one that a loop's form makes up: its stride or a multiple or part of it,
    the shift scaling an index, a count of trips, or the address of what it walks?"""
    if not walks:
        return False
    strides = {s for _, s in walks if s}
    if c[0] == "shift":
        return c[1] == "sll" and c[2] < 32 and any(not s % (1 << c[2]) for s in strides | {16})
    if c[0] == "addr":
        return any(c[1] == b or b.startswith(c[1] + "+") for b, _ in walks)
    if c[0] == "const":
        v = c[1] - (1 << 32) if c[1] >> 31 else c[1]
        return v != 0 and (abs(v) in (1, 8) or any(not v % s or not s % abs(v) for s in strides))
    return False


def _no_sra(compares):
    """Compares with sra read as srl: a shift under a mask, where the sign reaches no bit that
    is read. behav_check evaluates them, so a sign that does matter is still caught there."""
    out = Counter()
    for k, n in compares.items():
        out[tuple(t.replace("sra(", "srl(") if isinstance(t, str) else t for t in k)] += n
    return out


def _pair_mem(sa, sb, warn, note):
    """Name width, signedness and base differences among unmatched memory accesses."""
    sa, sb = set(sa), set(sb)
    for x in sorted(sa):
        for y in sorted(sb):
            if x[0] == y[0] and x[1] == y[1] and x[2] == y[2]:
                if x[3] != y[3]:
                    warn(f"{x[0]} width differs at {x[1]}{x[2]:+#x}: original {x[3]}, ours {y[3]}")
                elif x[4] != y[4] and x[3] == "w":
                    # both `lw`, one read in full: the sign only shows above bit 31
                    note(f"word load at {x[1]}{x[2]:+#x} read in full on one side only")
                elif x[4] != y[4]:
                    warn(f"load signedness differs at {x[1]}{x[2]:+#x}:{x[3]}: original "
                         f"{'signed' if x[4] else 'unsigned'}, ours {'signed' if y[4] else 'unsigned'}")
                else:
                    continue
                sa.discard(x), sb.discard(y)
                break
    for x in sorted(sa):
        for y in sorted(sb):
            if x[0] == y[0] and x[2:] == y[2:] and x[1] != y[1]:
                if "?" in x[1] or "?" in y[1]:
                    note(f"{x[0]} {x[2]:+#x}:{x[3]}: base {x[1]} against {y[1]} (unknown origin)")
                else:
                    warn(f"{x[0]} {x[2]:+#x}:{x[3]}: base differs, original {x[1]}, ours {y[1]}")
                sa.discard(x), sb.discard(y)
                break
    return sa, sb


# ---------------------------------------------------------------- the project run

def newest_report():
    reps = sorted(ROOT.glob("build/*/report.json"), key=lambda p: p.stat().st_mtime, reverse=True)
    return reps[0] if reps else None


def load_units():
    cfg = json.loads((ROOT / "objdiff.json").read_text())
    return {u["name"]: u for u in cfg["units"]}


def find_ours(funcs, name):
    if name in funcs:
        return funcs[name]
    for n, f in funcs.items():
        if mipsfn.demangle_base(n) == name:
            return f
    return None


def run(args):
    report = Path(args.report).resolve() if args.report else newest_report()
    units = load_units()
    pct = {}
    if report and report.exists():
        rep = json.loads(report.read_text())
        for u in rep.get("units", []):
            for fn in u.get("functions", []):
                pct[(u["name"], fn["name"])] = float(fn.get("fuzzy_match_percent", 0.0))
    ctx = mipsfn.Context(map_locals=True)
    counts = Counter()
    obj = mipsfn.object_arg(args)
    known = mipsfn.KnownFindings("equiv", complete=not (args.unit or args.function), linked=obj is None)
    for uname, u in sorted(units.items()):
        if args.unit and args.unit not in (uname, uname.split("/")[-1]):
            continue
        base, target = u.get("base_path"), u.get("target_path")
        if not base or not target:
            continue
        bp, tp = obj or ROOT / base, ROOT / target
        if not bp.exists() or not tp.exists():
            counts["missing objects"] += 1
            continue
        ours_f = mipsfn.load_functions(bp, "ours")
        if not ours_f:
            continue
        orig_f = mipsfn.load_functions(tp, "orig")
        for name in sorted(orig_f, key=lambda n: orig_f[n].start):
            if args.function and args.function != name:
                continue
            p = pct.get((uname, name), 0.0 if report else None)
            if p is not None and p >= 100.0:
                counts["exact"] += 1
                continue
            mine = find_ours(ours_f, name)
            if mine is None:
                counts["not decompiled"] += 1
                continue
            try:
                ctx.pair_locals(mine, orig_f[name])
                verdict, items = compare(mipsfn.analyze(mine, ctx), mipsfn.analyze(orig_f[name], ctx))
            except Exception as e:  # report and carry on: one bad function must not hide the rest
                verdict, items = "WARN", [("WARN", f"analysis failed: {type(e).__name__}: {e}")]
            verdict, tag = known.judge(verdict, "WARN", f"{uname}:{name}", items, mipsfn.code_key(mine), mipsfn.code_of(mine))
            counts[verdict] += 1
            pc = f" {p:.1f}%" if p is not None else ""
            line = mipsfn.gate_line(f"{uname} {name}{pc}", verdict, tag, items, "WARN", args.no_detail)
            if line is not None:
                print(line)
    for line in known.finish():
        print(line)
    checked = counts["OK"] + counts["NOTE"] + counts["WARN"] + counts["KNOWN"]
    print(f"equiv_check: {checked} checked, OK {counts['OK']}, NOTE {counts['NOTE']}, "
          f"WARN {counts['WARN']}, KNOWN {counts['KNOWN']}, LINKED {counts['LINKED']}; {counts['exact']} exact, "
          f"{counts['not decompiled']} not decompiled (report {mipsfn.report_label(report)})")
    return 1 if counts["WARN"] or known.errors else 0


# ---------------------------------------------------------------- selftest

MWCC = ROOT / "build" / "tools-shared" / "mwcps2" / "3.0b38-030307" / "mwccps2.exe"
AS = ROOT / "build" / "tools-shared" / "binutils" / "mips-ps2-decompals-as.exe"
LD = ROOT / "build" / "tools-shared" / "binutils" / "mips-ps2-decompals-ld.exe"
IMAGE_ASM = (".data\n.globl D_00400100\nD_00400100: .word 0x3DCCCCCD\n"
             ".globl D_00400104\nD_00400104: .word 0x3E4CCCCD\n")
CFLAGS = ["-c", "-O4,p", "-sdatathreshold", "0", "-lang", "c++"]

C_PRELUDE = r"""
typedef struct S { int a; int b; short h; signed char sc; unsigned char uc; float f; } S;
extern "C" { void fa(int); void fb(int); void fc(S *); extern int D_00400000; }
"""

# (name, reference C, changed C, expected verdict, expected words in a WARN/NOTE)
C_CASES = [
    ("swapped call order",
     "extern \"C\" void t(int x) { fa(x); fb(x); }",
     "extern \"C\" void t(int x) { fb(x); fa(x); }", "WARN", "call order"),
    ("wrong constant",
     "extern \"C\" int t(int x) { return x * 3 + 100; }",
     "extern \"C\" int t(int x) { return x * 3 + 101; }", "WARN", "constants differ"),
    ("wrong field offset",
     "extern \"C\" int t(S *s) { return s->a + 1; }",
     "extern \"C\" int t(S *s) { return s->b + 1; }", "WARN", "memory accesses differ"),
    ("wrong store width",
     "extern \"C\" void t(S *s, int v) { s->h = v; }",
     "extern \"C\" void t(S *s, int v) { *(int *)&s->h = v; }", "WARN", "width differs"),
    ("wrong load signedness",
     "extern \"C\" int t(S *s) { return s->sc + 2; }",
     "extern \"C\" int t(S *s) { return *(unsigned char *)&s->sc + 2; }", "WARN", "signedness"),
    ("wrong call target",
     "extern \"C\" void t(S *s) { fa(s->a); fc(s); }",
     "extern \"C\" void t(S *s) { fb(s->a); fc(s); }", "WARN", "call targets"),
    ("wrong data symbol",
     "extern int D_00400010; extern \"C\" int t(void) { return D_00400000; }",
     "extern int D_00400010; extern \"C\" int t(void) { return D_00400010; }", "WARN", "data symbols"),
    ("swapped compare operands",
     "extern \"C\" int t(int a, int b) { if (a < b) fa(1); return 0; }",
     "extern \"C\" int t(int a, int b) { if (b < a) fa(1); return 0; }", "WARN", "compares differ"),
    ("inverted condition",
     "extern \"C\" void t(S *s) { if (s->a == 5) fa(1); fb(2); }",
     "extern \"C\" void t(S *s) { if (s->a != 5) fa(1); fb(2); }", "WARN", "condition inverted"),
    ("if/else written the other way round",
     "extern \"C\" void t(S *s) { if (s->a < 7) fa(1); else fb(2); }",
     "extern \"C\" void t(S *s) { if (!(s->a < 7)) fb(2); else fa(1); }", "NOTE", "same control-flow order"),
    ("virtual call through another slot",
     "struct V { virtual void m0(); virtual void m1(); };\n"
     "extern \"C\" void t(V *v) { v->m0(); }",
     "struct V { virtual void m0(); virtual void m1(); };\n"
     "extern \"C\" void t(V *v) { v->m1(); }", "WARN", "call targets"),
    ("switch with a wrong case value",
     "extern \"C\" void t(int x) { switch (x) { case 0: fa(1); break; case 1: fa(2); break;"
     " case 2: fb(3); break; case 3: fb(4); break; case 4: fa(7); break; default: fb(9); } }",
     "extern \"C\" void t(int x) { switch (x) { case 0: fa(1); break; case 1: fa(2); break;"
     " case 2: fb(3); break; case 3: fb(5); break; case 4: fa(7); break; default: fb(9); } }",
     "WARN", "constant arguments differ"),
    ("independent stores reordered",
     "extern \"C\" void t(S *s, int x, int y) { s->a = x; s->b = y; }",
     "extern \"C\" void t(S *s, int x, int y) { s->b = y; s->a = x; }", "OK", ""),
    ("float literal",
     "extern \"C\" float t(S *s) { return s->f * 0.1f; }",
     "extern \"C\" float t(S *s) { return s->f * 0.2f; }", "WARN", ""),
]

# Fixed instruction lists, assembled with the build's GNU as. Each pair: reference, changed.
ASM_HEAD = ".set noreorder\n.set noat\n.text\n.globl t\n.type t, @function\nt:\n"
ASM_TAIL = ".size t, .-t\n"
LIT2_ORIG = """
    lui   $at, %hi(D_00400104)
    lwc1  $f0, %lo(D_00400104)($at)
    lui   $at, %hi(D_00400100)
    lwc1  $f2, %lo(D_00400100)($at)
    jr    $ra
    add.s $f0, $f0, $f2
"""
LIT2_OURS = """
    lui   $at, %hi(lit_b)
    lwc1  $f0, %lo(lit_b)($at)
    lui   $at, %hi(lit_a)
    lwc1  $f2, %lo(lit_a)($at)
    jr    $ra
    add.s $f0, $f0, $f2
    .section .lit4,"a",@progbits,unique,1
lit_a: .word {a}
    .section .lit4,"a",@progbits,unique,2
lit_b: .word {b}
    .text
"""
RO2_ORIG = """
    lui   $at, %hi(D_00400100)
    addiu $a0, $at, %lo(D_00400100)
    lwc1  $f0, 0($a0)
    jr    $ra
    nop
"""
RO2_OURS = """
    lui   $at, %hi(tbl)
    addiu $a0, $at, %lo(tbl)
    lwc1  $f0, 0($a0)
    jr    $ra
    nop
    .section .rodata,"a",@progbits,unique,1
other: .word 0x11111111
    .section .rodata,"a",@progbits,unique,2
tbl: .word {b}
    .text
"""
ASM_CASES = [
    ("same code, other registers and order",
     """
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    lw    $v0, 8($a0)
    lw    $v1, 12($a0)
    addu  $a0, $v0, $v1
    jal   fa
    nop
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
""", """
    addiu $sp, $sp, -32
    sd    $ra, 16($sp)
    lw    $t1, 12($a0)
    lw    $t0, 8($a0)
    jal   fa
    addu  $a0, $t1, $t0
    ld    $ra, 16($sp)
    jr    $ra
    addiu $sp, $sp, 32
""", "NOTE", "stack frame"),
    ("%hi/%lo pair split across a branch",
     """
    lui   $v1, %hi(D_00400000+0x18008)
    beq   $a0, $zero, 1f
    nop
1:  lw    $v0, %lo(D_00400000+0x18008)($v1)
    jr    $ra
    nop
""", """
    lui   $v1, %hi(D_00400000+0x18008)
    beq   $a0, $zero, 1f
    nop
    lw    $v0, %lo(D_00400000+0x18008)($v1)
    jr    $ra
    nop
1:  lw    $v0, %lo(D_00400000+0x18008)($v1)
    jr    $ra
    nop
""", "NOTE", ""),
    ("%hi/%lo split across a branch, wrong addend",
     """
    lui   $v1, %hi(D_00400000+0x18008)
    beq   $a0, $zero, 1f
    nop
    lw    $v0, %lo(D_00400000+0x18008)($v1)
    jr    $ra
    nop
1:  lw    $v0, %lo(D_00400000+0x18008)($v1)
    jr    $ra
    nop
""", """
    lui   $v1, %hi(D_00400000+0x18008)
    beq   $a0, $zero, 1f
    nop
    lw    $v0, %lo(D_00400000+0x18008)($v1)
    jr    $ra
    nop
1:  lw    $v0, %lo(D_00400000+0x1800C)($v1)
    jr    $ra
    nop
""", "WARN", "D_00400000+0x1800c"),
    ("call through a loaded pointer, other slot",
     """
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    lw    $v0, 0($a0)
    lw    $v0, 0x10($v0)
    jalr  $v0
    nop
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
""", """
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    lw    $t0, 0($a0)
    lw    $t0, 0x14($t0)
    jalr  $t0
    nop
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
""", "WARN", "call targets"),
    ("wrong tail-call target",
     """
    j     fa
    nop
""", """
    j     fb
    nop
""", "WARN", "call targets"),
    ("quadword and FPU accesses",
     """
    lq    $v0, 0x20($a0)
    sq    $v0, 0x30($a1)
    lwc1  $f0, 4($a0)
    jr    $ra
    swc1  $f0, 8($a1)
""", """
    lq    $t0, 0x20($a0)
    lwc1  $f2, 4($a0)
    sq    $t0, 0x30($a1)
    jr    $ra
    swc1  $f2, 12($a1)
""", "WARN", "memory accesses differ"),
    ("our literal against the original's data symbol",
     """
    lui   $at, %hi(D_00400100)
    lwc1  $f0, %lo(D_00400100)($at)
    lwc1  $f2, 0($a0)
    jr    $ra
    mul.s $f0, $f0, $f2
""", """
    lui   $at, %hi(.Llit)
    lwc1  $f0, %lo(.Llit)($at)
    lwc1  $f2, 0($a0)
    jr    $ra
    mul.s $f0, $f0, $f2
    .pushsection .rodata
.Llit: .word 0x3DCCCCCD
    .popsection
""", "NOTE", "is the original's D_00400100"),
    ("our literal with another value",
     """
    lui   $at, %hi(D_00400100)
    lwc1  $f0, %lo(D_00400100)($at)
    lwc1  $f2, 0($a0)
    jr    $ra
    mul.s $f0, $f0, $f2
""", """
    lui   $at, %hi(.Llit)
    lwc1  $f0, %lo(.Llit)($at)
    lwc1  $f2, 0($a0)
    jr    $ra
    mul.s $f0, $f0, $f2
    .pushsection .rodata
.Llit: .word 0x3E4CCCCD
    .popsection
""", "WARN", "data symbols differ"),
    # arkRegisterFields__7igAABoxFv: MWCC puts each literal in its own .lit4 section.
    # Paired by section name, both loads read the first section's bytes and the second
    # literal found no partner; each load now names its own literal.
    ("two literals in two sections of one name",
     LIT2_ORIG, LIT2_OURS.format(a="0x3DCCCCCD", b="0x3E4CCCCD"), "NOTE",
     "lit_b is the original's D_00400104"),
    ("two literals in two sections of one name, one with another value",
     LIT2_ORIG, LIT2_OURS.format(a="0x3DCCCCCD", b="0x3E99999A"), "WARN", "data symbols differ"),
    # func_00342C40, func_003C1CE0: 2.3 gives a unit's tables their own .rodata (or .data)
    # sections; keyed by section name, a load from the second read the first one's bytes.
    # The load goes through a base register, so its name comes from shifted() and must be
    # the name of the reference (tbl), not the section's (.rodata).
    ("a table in the second of two .rodata sections, loaded through a base",
     RO2_ORIG, RO2_OURS.format(b="0x3DCCCCCD"), "NOTE", "tbl is the original's D_00400100"),
    ("a table in the second of two .rodata sections, another value",
     RO2_ORIG, RO2_OURS.format(b="0x3E99999A"), "WARN", "data symbols differ"),
    # func_002AA750: the game builds 0x185DC whole for the load; MWCC 2.3 adds 0x20000
    # and puts -0x7A24 in the offset. The same address, so only the count differs.
    ("big offset built whole against lui plus a negative offset",
     """
    lui   $v1, 1
    ori   $v1, $v1, 0x85DC
    addu  $v1, $a0, $v1
    lw    $v0, 0($v1)
    jr    $ra
    nop
""", """
    lui   $at, 2
    addu  $at, $a0, $at
    lw    $v0, -0x7A24($at)
    jr    $ra
    nop
""", "NOTE", "instructions"),
    ("big offset, the neighbouring field",
     """
    lui   $v1, 1
    ori   $v1, $v1, 0x85DC
    addu  $v1, $a0, $v1
    lw    $v0, 0($v1)
    jr    $ra
    nop
""", """
    lui   $at, 2
    addu  $at, $a0, $at
    lw    $v0, -0x7A20($at)
    jr    $ra
    nop
""", "WARN", "memory accesses differ"),
    # board_add_terrain_bonus: the game puts D_x in a base register and reads 6 off it;
    # MWCC 2.3 folds the 6 into the %lo. The same address (gatefp2).
    ("data address through a base register against the folded %lo",
     """
    lui   $v1, %hi(D_00400000)
    addiu $v1, $v1, %lo(D_00400000)
    addiu $v1, $v1, 2
    lhu   $v0, 4($v1)
    jr    $ra
    nop
""", """
    lui   $v1, %hi(D_00400000+6)
    lhu   $v0, %lo(D_00400000+6)($v1)
    jr    $ra
    nop
""", "NOTE", "spelled through a base register"),
    ("data address through a base register, the neighbouring field",
     """
    lui   $v1, %hi(D_00400000)
    addiu $v1, $v1, %lo(D_00400000)
    lhu   $v0, 6($v1)
    jr    $ra
    nop
""", """
    lui   $v1, %hi(D_00400000+8)
    lhu   $v0, %lo(D_00400000+8)($v1)
    jr    $ra
    nop
""", "WARN", "data symbols differ"),
    # patterns mipsfn reads as the same operation (toolsfix1)
    ("fptosi call against inline cvt.w.s", mipsfn.pattern_asm("cvt", CVT=".word 0x46006024"),
     mipsfn.pattern_asm("fptosi"), "NOTE", "stack frame"),
    ("fptosi call against inline trunc.w.s", mipsfn.pattern_asm("cvt", CVT="trunc.w.s $f0, $f12"),
     mipsfn.pattern_asm("fptosi"), "NOTE", "stack frame"),
    ("fptosi call, result stored elsewhere", mipsfn.pattern_asm("cvt", CVT=".word 0x46006024"),
     mipsfn.pattern_asm("fptosi").replace("sw    $v0, 4($s0)", "sw    $v0, 8($s0)"),
     "WARN", "memory accesses differ"),
    ("switch whose index the analysis loses", mipsfn.pattern_asm("switch_deep", TEMP="5").replace(
        "    addu  $v1, $v1, $a2\n    subu  $v1, $v1, $a2\n", ""),
     mipsfn.pattern_asm("switch_deep", TEMP="5"), "NOTE", "instructions"),
    ("lb, xori, andi against lbu, nor before sb", mipsfn.pattern_asm("lb_not"),
     mipsfn.pattern_asm("lbu_nor"), "NOTE", "instructions"),
    ("lb, sra against lbu, srl, masked before sb",
     mipsfn.pattern_asm("byte_shift", SIGN="lb ", SHIFT="sra", MASK="andi  $t0, $t0, 0x1f"),
     mipsfn.pattern_asm("byte_shift", SIGN="lbu", SHIFT="srl", MASK="andi  $t0, $t0, 0x1f"), "OK", ""),
    ("lb, sra against lbu, srl, unmasked before sb",
     mipsfn.pattern_asm("byte_shift", SIGN="lb ", SHIFT="sra", MASK="nop"),
     mipsfn.pattern_asm("byte_shift", SIGN="lbu", SHIFT="srl", MASK="nop"), "WARN", "load signedness"),
    ("lh against lhu into a halfword local", mipsfn.pattern_asm("half_local", LOAD="lh "),
     mipsfn.pattern_asm("half_local", LOAD="lhu"), "OK", ""),
    ("lh against lhu into a word local", mipsfn.pattern_asm("half_local", LOAD="lh ").replace("sh  ", "sw  "),
     mipsfn.pattern_asm("half_local", LOAD="lhu").replace("sh  ", "sw  "), "WARN", "load signedness"),
    ("and 0x0FFFFFFF against dsll32/dsrl32 4", mipsfn.pattern_asm("mask28"), mipsfn.pattern_asm("shift28"),
     "NOTE", "instructions"),
]


# Our own .data against the original's data label, with map_locals and no linker map (the
# function is still assembly in the linked build): pair_locals() places the section at the
# label when the bytes are the same (func_002B27F0's string, func_002E7D50's table).
LOCAL_ORIG = """
    lui   $v0, %hi(D_00400100)
    addiu $v0, $v0, %lo(D_00400100)
    lui   $v1, %hi(D_00400000)
    jr    $ra
    sw    $v0, %lo(D_00400000)($v1)
"""
LOCAL_OURS = """
    lui   $v0, %hi(.Ltab)
    addiu $v0, $v0, %lo(.Ltab)
    lui   $v1, %hi(D_00400000)
    jr    $ra
    sw    $v0, %lo(D_00400000)($v1)
    .pushsection .data
.Ltab: .word 0x3DCCCCCD
    .popsection
"""
LOCAL_CASES = [
    ("our .data at the original's label (same bytes)", LOCAL_ORIG, LOCAL_OURS, "OK", ""),
    ("our .data with other bytes", LOCAL_ORIG, LOCAL_OURS.replace("0x3DCCCCCD", "0x3DCCCCCE"), "WARN", "data symbols differ"),
]


def _quiet_run(cmd, cwd):
    flags = getattr(subprocess, "CREATE_NO_WINDOW", 0)
    return subprocess.run(cmd, cwd=cwd, stdin=subprocess.DEVNULL, capture_output=True,
                          text=True, timeout=60, creationflags=flags)


def selftest():
    for tool in (MWCC, AS, LD):
        if not tool.exists():
            print(f"selftest: {tool} is missing (run tools/lane/setup.sh or download_tools.py)")
            return 2
    failed = 0
    with tempfile.TemporaryDirectory(prefix="equiv_") as tmp:
        tmp = Path(tmp)
        env = dict(os.environ, MWCIncludes=str(tmp))
        # a tiny linked image holding the original's data symbols D_00400100 (0.1f) and
        # D_00400104 (0.2f); the other cases' symbols are not in it and compare by name
        (tmp / "img.s").write_text(IMAGE_ASM, newline="\n")
        for cmd in ([str(AS), "-EL", "-march=r5900", "-mabi=eabi", "-G", "0", "-o", "img.o", "img.s"],
                    [str(LD), "-EL", "-Tdata=0x400100", "-e", "0", "-o", "img.elf", "img.o"]):
            r = _quiet_run(cmd, tmp)
            if r.returncode:
                print(f"selftest: cannot build the test image: {r.stdout}{r.stderr}")
                return 2
        ctx = mipsfn.Context(mipsfn.Image(tmp / "img.elf"))

        def compile_c(src, out):
            (tmp / "x.c").write_text(C_PRELUDE + src + "\n", newline="\n")
            r = subprocess.run([str(MWCC), *CFLAGS, "-o", str(out), "x.c"], cwd=tmp, env=env,
                               stdin=subprocess.DEVNULL, capture_output=True, text=True, timeout=60,
                               creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
            if r.returncode:
                raise RuntimeError(r.stdout + r.stderr)

        def assemble(src, out):
            (tmp / "x.s").write_text(ASM_HEAD + src + ASM_TAIL, newline="\n")
            r = _quiet_run([str(AS), "-EL", "-march=r5900", "-mabi=eabi", "-G", "0", "-o", str(out), "x.s"], tmp)
            if r.returncode:
                raise RuntimeError(r.stdout + r.stderr)

        local = mipsfn.Context(ctx.image, map_locals=True)
        cases = [(n, a, b, v, w, compile_c, ctx) for n, a, b, v, w in C_CASES] + \
                [(n, a, b, v, w, assemble, ctx) for n, a, b, v, w in ASM_CASES] + \
                [(n, a, b, v, w, assemble, local) for n, a, b, v, w in LOCAL_CASES]
        for name, ref, new, want, words, build, ctx in cases:
            try:
                build(ref, tmp / "ref.o")
                build(new, tmp / "new.o")
                ref_f = mipsfn.load_functions(tmp / "ref.o", "orig")["t"]
                new_f = mipsfn.load_functions(tmp / "new.o", "ours")["t"]
                ctx.pair_locals(new_f, ref_f)
                same = compare(mipsfn.analyze(ref_f, ctx), mipsfn.analyze(ref_f, ctx))[0]
                verdict, items = compare(mipsfn.analyze(new_f, ctx), mipsfn.analyze(ref_f, ctx))
            except Exception as e:
                print(f"selftest FAIL {name}: {type(e).__name__}: {e}")
                failed += 1
                continue
            text = "; ".join(t for _, t in items)
            ok = verdict == want and words in text and same == "OK"
            failed += not ok
            print(f"selftest {'ok  ' if ok else 'FAIL'} {name}: {verdict}" + (f" ({text})" if text else "")
                  + ("" if ok else f" [wanted {want} with '{words}'; self-compare {same}]"))
        # a known finding's fingerprint ignores the number of an anonymous label (@131): a
        # literal of an earlier function (as from a header) renumbers t's, a new value does not
        try:
            fps, labels = [], []
            for n, src in enumerate(('extern "C" const char *t(void) { return "abc"; }',
                                     'const char *h(void) { return "xyz"; }\n'
                                     'extern "C" const char *t(void) { return "abc"; }',
                                     'extern "C" const char *t(void) { return "abd"; }')):
                compile_c(src, tmp / f"fp{n}.o")
                f = mipsfn.load_functions(tmp / f"fp{n}.o", "ours")["t"]
                labels.append({s.name for rs in f.relocs.values() for _, s, _ in rs
                               if mipsfn.ANON_LABEL.fullmatch(s.name)})
                fps.append(mipsfn.KnownFindings("equiv").fingerprint(
                    [f"constants differ: {sorted(labels[-1])}"], mipsfn.code_of(f)))
            ok = labels[0] and labels[0] != labels[1] and fps[0] == fps[1] != fps[2]
        except Exception as e:
            ok, fps, labels = False, [f"{type(e).__name__}: {e}"], []
        failed += not ok
        print(f"selftest {'ok  ' if ok else 'FAIL'} fingerprint ignores renumbered @NNN labels"
              + ("" if ok else f": labels {labels}, fingerprints {fps}"))
        # scheme 2: a split label, the object it folds into plus an addend, and a renamed
        # label give one fingerprint; another field of the object does not
        try:
            fps = []
            mipsfn.CANON_ADDRS.update({"g_fold": 0x4FE910, "g_renamed": 0x4FE914})
            for n, (src, txt) in enumerate((
                    ('extern int D_004FE914; extern "C" int t(void) { return D_004FE914 + 1; }',
                     "ours D_004FE914"),
                    ('struct M { int a, b; }; extern M g_fold;\n'
                     'extern "C" int t(void) { return g_fold.b + 1; }', "ours g_fold+0x4"),
                    ('extern int g_renamed; extern "C" int t(void) { return g_renamed + 1; }',
                     "ours g_renamed"),
                    ('struct M { int a, b; }; extern M g_fold;\n'
                     'extern "C" int t(void) { return g_fold.a + 1; }', "ours g_fold"))):
                compile_c(src, tmp / f"fp2_{n}.o")
                f = mipsfn.load_functions(tmp / f"fp2_{n}.o", "ours")["t"]
                fps.append(mipsfn.KnownFindings("equiv").fingerprint([txt], mipsfn.code_key(f)))
            ok = fps[0] == fps[1] == fps[2] != fps[3]
        except Exception as e:
            ok, fps = False, [f"{type(e).__name__}: {e}"]
        finally:
            for k in ("g_fold", "g_renamed"):
                mipsfn.CANON_ADDRS.pop(k, None)
        failed += not ok
        print(f"selftest {'ok  ' if ok else 'FAIL'} fingerprint keeps a folded or renamed label"
              + ("" if ok else f": fingerprints {fps}"))
    bad = mipsfn.KnownFindings.selftest()
    failed += bool(bad)
    print(f"selftest {'FAIL' if bad else 'ok  '} config/gate_known.txt handling" + (": " + "; ".join(bad) if bad else ""))
    print(f"selftest: {len(cases) + 3 - failed}/{len(cases) + 3} passed")
    return 1 if failed else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--report", help="objdiff report (default: newest build/*/report.json)")
    ap.add_argument("--unit", help="only this unit (alchemy/alchemy_1027F0 or alchemy_1027F0)")
    ap.add_argument("--function", help="only this function")
    ap.add_argument("--object", help="read our function from this object (a trial linked object, tools/lane/trycheck.sh) instead of the objdiff base object; needs --unit and --function")
    ap.add_argument("--no-detail", action="store_true", help="WARN lines and the summary only")
    ap.add_argument("--selftest", action="store_true", help="run the built-in cases")
    args = ap.parse_args()
    sys.exit(selftest() if args.selftest else run(args))


if __name__ == "__main__":
    main()
