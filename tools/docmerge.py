#!/usr/bin/env python3
"""Three-way merge of one Markdown doc, row by row, and a check of a merged doc.

    python tools/docmerge.py BASE OURS THEIRS [-o OUT]     merge (writes OURS unless -o)
    python tools/docmerge.py --check BASE OURS THEIRS MERGED
    python tools/docmerge.py --selftest

Table rows and bullet lines are items. An item's key is its first backticked word, so a
row that moved or changed on one side is still the same row; an item without one, and any
other line, is matched by the line diff and by similarity. A row whose key changed while
the rest kept the base text is a rename of the base row, not a new one.

Per item: changed on one side, that side wins; changed on both, the edits base -> theirs
are applied word by word onto ours (and base -> ours onto theirs, which must agree), else
that row alone becomes a conflict. Removed on one side and unchanged on the other: removed.
Changed on one side and removed on the other: a conflict for that row. New items stay in
place; theirs' new rows go after the row they followed in theirs, after ours' new rows of
the same kind there. Headings and prose lines merge as git merges them: a conflict when
both sides changed them. The exit status is 1 when conflict markers were written.

As git's merge driver (`.gitattributes`: `merge=docrows`; docs/building.md has the setup):
    git config merge.docrows.driver "python tools/docmerge.py %O %A %B"

--check reports rows a merge lost (changed or added on a side, missing or reverted in the
merge), rows duplicated (a key more often than in any parent), rows kept that one side
removed and the other left alone, and lines that are in no parent and are no clean
combination of them. Each path may also be REV:PATH, read with `git show`.
"""
import difflib
import os
import re
import subprocess
import sys

ROW = re.compile(r"^\s*\|")
SEP = re.compile(r"^\s*\|[\s:|-]*$")
BULLET = re.compile(r"^\s*(?:[-*+]|\d+\.)\s")
KEY = re.compile(r"`([^`]+)`")
TOKEN = re.compile(r"\w+|\s+|\\.|[^\w\s]")


def kind(line):
    if not line.strip():
        return "blank"
    if ROW.match(line):
        return "sep" if SEP.match(line) else "row"
    if BULLET.match(line):
        return "bullet"
    if line.startswith("#"):
        return "heading"
    return "prose"


def is_item(line):
    return kind(line) in ("row", "bullet")


def key(line):
    if not is_item(line):
        return None
    m = KEY.search(line)
    return m.group(1) if m else None


def first_cell(line):
    # Cells split on " | " as tools/hardkind.py does; an escaped "\|" stays inside its cell.
    return line.strip().strip("|").split(" | ")[0].strip() if ROW.match(line) else ""


WORDS = {}


def words(s):
    w = WORDS.get(s)
    if w is None:
        w = WORDS[s] = [x for x in TOKEN.findall(s) if not x.isspace()]
    return w


def ratio(a, b):
    """Similarity of two lines over their words (characters are too slow on long bullets)."""
    sm = difflib.SequenceMatcher(None, words(a), words(b))
    if sm.real_quick_ratio() < 0.3 or sm.quick_ratio() < 0.3:
        return 0.0
    return sm.ratio()


def masked(line, k):
    return line.replace("`%s`" % k, "`\0`", 1)


# --- matching lines across two versions ---------------------------------------------------

def pair(B, S):
    """Map line indices of base B to line indices of side S that hold the same line."""
    m, used = {}, set()

    def take(i, j):
        m[i] = j
        used.add(j)

    bk, sk = {}, {}
    for i, l in enumerate(B):
        k = key(l)
        if k is not None:
            bk.setdefault(k, []).append(i)
    for j, l in enumerate(S):
        k = key(l)
        if k is not None:
            sk.setdefault(k, []).append(j)
    for k in bk.keys() & sk.keys():
        bi, si = bk[k], sk[k]
        if len(bi) == 1 and len(si) == 1:
            take(bi[0], si[0])
            continue
        cands = []
        for i in bi:
            for j in si:
                s = 2.0 if B[i] == S[j] else ratio(B[i], S[j])
                if first_cell(B[i]) == first_cell(S[j]):
                    s += 0.25
                cands.append((-s, abs(i - j), i, j))
        for s, _, i, j in sorted(cands):
            if -s >= 0.3 and i not in m and j not in used:
                take(i, j)
    # Identical lines in the same order (blank lines, headings, prose, separators).
    ops = difflib.SequenceMatcher(None, B, S, autojunk=False).get_opcodes()
    for tag, i1, i2, j1, j2 in ops:
        if tag == "equal":
            for d in range(i2 - i1):
                if i1 + d not in m and j1 + d not in used:
                    take(i1 + d, j1 + d)
    # Renames: an item whose key changed and whose other text is (nearly) the base row's.
    lone_b = [i for i, l in enumerate(B) if i not in m and key(l) is not None]
    lone_s = [j for j, l in enumerate(S) if j not in used and key(l) is not None and key(l) not in bk]
    cands = []
    for i in lone_b:
        for j in lone_s:
            if kind(B[i]) != kind(S[j]):
                continue
            s = ratio(masked(B[i], key(B[i])), masked(S[j], key(S[j])))
            if s >= 0.75:
                cands.append((-s, i, j))
    for s, i, j in sorted(cands):
        if i not in m and j not in used:
            take(i, j)
    # Lines edited in place: pair what is left inside each changed block by similarity.
    for tag, i1, i2, j1, j2 in ops:
        if tag == "equal":
            continue
        js = [j for j in range(j1, j2) if j not in used and kind(S[j]) != "blank"]
        p = 0
        for i in range(i1, i2):
            if i in m or kind(B[i]) == "blank":
                continue
            for q in range(p, min(p + 6, len(js))):
                j = js[q]
                if j in used or is_item(B[i]) != is_item(S[j]):
                    continue
                if ratio(B[i], S[j]) >= 0.6:
                    take(i, j)
                    p = q + 1
                    break
    return m


def increasing(seq):
    """Indices into seq of one longest increasing subsequence."""
    tails, prev, at = [], [None] * len(seq), []
    import bisect
    for n, v in enumerate(seq):
        k = bisect.bisect_left(tails, v)
        if k == len(tails):
            tails.append(v)
            at.append(n)
        else:
            tails[k] = v
            at[k] = n
        prev[n] = at[k - 1] if k else None
    out, n = set(), at[-1] if at else None
    while n is not None:
        out.add(n)
        n = prev[n]
    return out


def moved(ids):
    """Base ids that one side moved: those off the longest run kept in base order."""
    pos = [(n, x[1]) for n, x in enumerate(ids) if x[0] == "b"]
    keep = increasing([b for _, b in pos])
    return {("b", pos[n][1]) for n in range(len(pos)) if n not in keep}


# --- merging one line -----------------------------------------------------------------------

def spans(s):
    out, at = [], 0
    for t in TOKEN.findall(s):
        out.append((at, at + len(t)))
        at += len(t)
    return out


def apply(b, t, o):
    """Apply the word edits b -> t onto o where each lands at one place; None when one doesn't."""
    bs, ts = spans(b), spans(t)
    bw = [b[x:y] for x, y in bs]
    tw = [t[x:y] for x, y in ts]
    out = o
    ops = difflib.SequenceMatcher(None, bw, tw, autojunk=False).get_opcodes()
    for tag, i1, i2, j1, j2 in reversed(ops):
        if tag == "equal":
            continue
        c1 = bs[i1][0] if i1 < len(bs) else len(b)
        c2 = bs[i2 - 1][1] if i2 > i1 else c1
        new = t[ts[j1][0]:ts[j2 - 1][1]] if j2 > j1 else ""
        old = b[c1:c2]
        if not old and c1 in (0, len(b)):
            out = new + out if c1 == 0 else out + new  # an insertion at either end of the line
            continue
        done = False
        for n in (40, 24, 12, 6, 3):
            left, right = b[max(0, c1 - n):c1], b[c2:c2 + n]
            for cl, cr in ((left, ""), ("", right), (left, right)):
                pat = cl + old + cr
                if not pat or out.count(pat) != 1:
                    continue
                if not cl and c1 > 0 and not old:
                    continue
                k = out.find(pat) + len(cl)
                out = out[:k] + new + out[k + len(old):]
                done = True
                break
            if done:
                break
        if not done:
            return None
    return out


def merge_line(b, o, t):
    """The merged text of one line present on both sides, or None for a conflict."""
    if o == t or t == b:
        return o
    if o == b:
        return t
    if b is None or not (is_item(o) and is_item(t)):
        return None
    a, c = apply(b, t, o), apply(b, o, t)
    return a if a is not None and a == c else None


# --- merging a doc --------------------------------------------------------------------------

def split(text):
    text = text.replace("\r\n", "\n").replace("\r", "\n")
    end = text.endswith("\n")
    lines = text[:-1].split("\n") if end else text.split("\n")
    return ([] if text == "" else lines), end


def run_kind(lines):
    for l in lines:
        if kind(l) != "blank":
            return kind(l)
    return "blank"


def merge(B, O, T):
    """Merge line lists; returns (lines, conflict count)."""
    po, pt = pair(B, O), pair(B, T)
    oi = {j: ("b", i) for i, j in po.items()}
    ti = {j: ("b", i) for i, j in pt.items()}
    O_ids = [oi.get(j, ("o", j)) for j in range(len(O))]
    T_ids = [ti.get(j, ("t", j)) for j in range(len(T))]
    text = {}
    for j, x in enumerate(O_ids):
        text.setdefault(x, {})["o"] = O[j]
    for j, x in enumerate(T_ids):
        text.setdefault(x, {})["t"] = T[j]
    for i in range(len(B)):
        text.setdefault(("b", i), {})["b"] = B[i]
    o_set, t_set = set(O_ids), set(T_ids)
    mo, mt = moved(O_ids), moved(T_ids)
    t_moves = mt - mo

    M = []  # entries: an id, or ("c", ours lines, theirs lines)
    for x in O_ids:
        if x[0] == "b" and x not in t_set:
            if text[x]["o"] == text[x]["b"]:
                continue  # removed by theirs, unchanged by ours
            M.append(("c", [text[x]["o"]], []))
            continue
        if x in t_moves:
            continue
        M.append(x)

    def insertable(x):
        if x[0] == "t" or x in t_moves:
            return True
        return x[0] == "b" and x not in o_set and text[x]["t"] != text[x]["b"]

    def gap_rewritten(lo, hi):
        """Whether both sides removed or rewrote a heading or prose line of base[lo:hi]."""
        for i in range(lo + 1, hi):
            if kind(B[i]) in ("heading", "prose") and ("b", i) not in o_set and ("b", i) not in t_set:
                return True
        return False

    n = 0
    while n < len(T_ids):
        if not insertable(T_ids[n]):
            n += 1
            continue
        start = n
        while n < len(T_ids) and insertable(T_ids[n]):
            n += 1
        run = T_ids[start:n]
        anchor = None
        for q in range(start - 1, -1, -1):
            if T_ids[q] in M:
                anchor = T_ids[q]
                break
        pos = M.index(anchor) + 1 if anchor is not None else 0
        rk = run_kind([text[x]["t"] for x in run])
        end = pos
        while end < len(M) and isinstance(M[end], tuple) and M[end][0] == "o":
            k = kind(text[M[end]]["o"])
            if rk in ("row", "bullet") and k != rk:
                break
            end += 1
        entries = []
        for x in run:
            if x[0] == "b" and x not in o_set:
                entries.append(("c", [], [text[x]["t"]]))
            else:
                entries.append(x)
        nxt = next((T_ids[q] for q in range(n, len(T_ids)) if T_ids[q][0] == "b"), ("b", len(B)))
        lo = anchor[1] if anchor is not None and anchor[0] == "b" else -1
        if rk in ("heading", "prose") and end > pos and gap_rewritten(lo, nxt[1]):
            ours = [text[x]["o"] for x in M[pos:end]]
            M[pos:end] = [("c", ours, [text[x]["t"] for x in run])]
        else:
            M[end:end] = entries

    out, conflicts, pend = [], 0, None

    def flush():
        nonlocal pend, conflicts
        if pend:
            conflicts += 1
            out.append("<<<<<<< ours")
            out.extend(pend[0])
            out.append("=======")
            out.extend(pend[1])
            out.append(">>>>>>> theirs")
        pend = None

    for e in M:
        if e[0] == "c":
            c = (e[1], e[2])
        else:
            v = text[e]
            if e[0] != "b":
                line = v.get("o", v.get("t"))
            else:
                line = merge_line(v["b"], v["o"], v["t"])
            if line is not None:
                flush()
                out.append(line)
                continue
            c = ([v["o"]], [v["t"]])
        pend = (pend[0] + c[0], pend[1] + c[1]) if pend else c
    flush()
    return out, conflicts


def merge_text(b, o, t):
    B, _ = split(b)
    O, end = split(o)
    T, tend = split(t)
    lines, n = merge(B, O, T)
    return "\n".join(lines) + ("\n" if (end or tend) and lines else ""), n


# --- checking a merged doc ------------------------------------------------------------------

def check(B, O, T, M):
    """Problems of merged M against base B and sides O, T, as printable lines."""
    found = []
    pb = {"o": pair(B, O), "t": pair(B, T)}
    inv = {s: {j: i for i, j in pb[s].items()} for s in pb}
    pm = {"o": pair(O, M), "t": pair(T, M), "b": pair(B, M)}
    sides = {"o": O, "t": T}
    mset = set(M)
    combos = set()
    for i in range(len(B)):
        jo, jt = pb["o"].get(i), pb["t"].get(i)
        if jo is not None and jt is not None:
            line = merge_line(B[i], O[jo], T[jt])
            if line is not None:
                combos.add(line)
            if O[jo] != T[jt] and B[i] not in (O[jo], T[jt]) and line not in (O[jo], T[jt]) \
                    and O[jo] in mset and T[jt] in mset:
                found.append("both versions kept: " + T[jt][:110])
    for s, other in (("o", "t"), ("t", "o")):
        S = sides[s]
        name = "ours" if s == "o" else "theirs"
        for j, l in enumerate(S):
            if kind(l) == "blank":
                continue
            i = inv[s].get(j)
            if i is not None and B[i] == l:
                continue
            mj = pm[s].get(j)
            what = "added" if i is None else "changed"
            if i is not None and pb[other].get(i) is None:
                what = "changed (removed by %s)" % ("theirs" if s == "o" else "ours")
            if mj is None:
                found.append("lost: %s %s %s" % (name, what, l[:110]))
                continue
            if M[mj] == l or M[mj] in combos:
                continue
            x = pb[other].get(i) if i is not None else None
            if x is not None and M[mj] == sides[other][x]:
                found.append("lost: %s's change to %s" % (name, l[:110]))
    # A base line a side removed or rewrote that is still in the merge, word for word.
    sets = {"ours": set(O), "theirs": set(T)}
    for i, l in enumerate(B):
        if kind(l) in ("blank", "sep") or l not in mset:
            continue
        for s, other in (("ours", "theirs"), ("theirs", "ours")):
            if l not in sets[s]:
                how = "removed" if pb[s[0]].get(i) is None else "changed"
                found.append("kept: %s by %s, still in the merge: %s" % (how, s, l[:110]))
                break
    count = {}
    for name, L in (("b", B), ("o", O), ("t", T), ("m", M)):
        for l in L:
            k = key(l)
            if k is not None:
                count.setdefault(k, {}).setdefault(name, 0)
                count[k][name] += 1
    for k, c in count.items():
        if c.get("m", 0) > max(c.get("b", 0), c.get("o", 0), c.get("t", 0)):
            found.append("duplicated: `%s` %d times in the merge" % (k, c["m"]))
    known = set(B) | set(O) | set(T) | combos
    for l in M:
        if l.startswith(("<<<<<<< ", ">>>>>>> ")) or l == "=======":
            found.append("conflict marker: " + l)
        elif l not in known:
            found.append("in no parent: " + l[:110])
    return found


def read(arg):
    if os.path.exists(arg) or ":" not in arg[2:]:
        with open(arg, "rb") as f:
            return f.read().decode("utf-8")
    return subprocess.run(["git", "show", arg], capture_output=True, check=True).stdout.decode("utf-8")


# --- self-test ------------------------------------------------------------------------------

HEAD = "| Unit | Function | Status |\n|---|---|---|\n"


def table(*rows):
    return HEAD + "".join("| u | `%s` | %s |\n" % r for r in rows)


def selftest():
    fails = []

    def case(name, b, o, t, want, conflicts=0):
        got, n = merge_text(b, o, t)
        if got != want or n != conflicts:
            fails.append("%s:\n--- want (%d)\n%s--- got (%d)\n%s" % (name, conflicts, want, n, got))
        if not conflicts:
            probs = check(split(b)[0], split(o)[0], split(t)[0], split(got)[0])
            if probs:
                fails.append("%s: check of the clean merge: %s" % (name, probs))

    # Incident 1: theirs rewrote every log anchor; ours edited two of those lines and
    # added a fact. No old line may come back and the heading stays where it is.
    b = ("# Handbook\n\n## Actors (SL12)\n\n"
         + "".join("- `f%d` does thing %d (SL%d) [likely]\n" % (n, n, n) for n in range(8))
         + "\n## Cards\n\nProse about cards (SL3).\n")
    t = b.replace("## Actors (SL12)", "## Actors").replace("Prose about cards (SL3).", "Prose about cards.")
    for n in range(8):
        t = t.replace("(SL%d) [likely]" % n, "[likely]; log: SL%d" % n)
    o = b.replace("does thing 2", "does the second thing").replace("thing 5 (SL5) [likely]", "thing 5 (SL5) [confirmed]")
    o = o.replace("\n## Cards", "- `f9` is new (SL9) [guess]\n\n## Cards")
    want = t.replace("does thing 2", "does the second thing").replace("[likely]; log: SL5", "[confirmed]; log: SL5")
    want = want.replace("\n## Cards", "- `f9` is new (SL9) [guess]\n\n## Cards")
    case("anchor rewrite", b, o, t, want)

    # Incident 2: ours renamed rows; theirs edited a neighbour and the renamed row's cell.
    b = table(("func_A", "open"), ("func_B", "open"), ("func_C", "open"))
    o = table(("actor_init", "open"), ("func_B", "open"), ("actor_free", "open"))
    t = table(("func_A", "parked"), ("func_B", "kind: colour"), ("func_C", "open"))
    want = table(("actor_init", "parked"), ("func_B", "kind: colour"), ("actor_free", "open"))
    case("renamed on ours", b, o, t, want)

    # Incident 3: theirs removed a row (the function matched) while ours edited another.
    b = table(("func_A", "open"), ("func_B", "open"), ("func_C", "open"))
    o = table(("func_A", "open"), ("func_B", "open"), ("func_C", "kind: sched"))
    t = table(("func_A", "open"), ("func_C", "open"))
    want = table(("func_A", "open"), ("func_C", "kind: sched"))
    case("removed by theirs", b, o, t, want)

    # Both sides append rows at the end of the same table: ours' first, then theirs'.
    b = table(("func_A", "open")) + "\n## Done\n"
    o = table(("func_A", "open"), ("func_O1", "open"), ("func_O2", "open")) + "\n## Done\n"
    t = table(("func_A", "open"), ("func_T1", "open")) + "\n## Done\n"
    want = table(("func_A", "open"), ("func_O1", "open"), ("func_O2", "open"), ("func_T1", "open")) + "\n## Done\n"
    case("both append", b, o, t, want)

    # One side edits a cell while the other renames the row's function.
    b = table(("func_A", "open, 12 diff"), ("func_B", "open"))
    o = table(("func_A", "open, 4 diff"), ("func_B", "open"))
    t = table(("stage_load", "open, 12 diff"), ("func_B", "open"))
    case("edit vs rename", b, o, t, table(("stage_load", "open, 4 diff"), ("func_B", "open")))
    case("rename vs edit", b, t, o, table(("stage_load", "open, 4 diff"), ("func_B", "open")))

    # One side moves a row to another table (and edits it); the other edits a neighbour.
    b = "## Open\n\n" + table(("func_A", "open"), ("func_B", "open")) + "\n## Parked\n\n" + table(("func_P", "parked"))
    o = "## Open\n\n" + table(("func_A", "open, 3 diff"), ("func_B", "open")) + "\n## Parked\n\n" + table(("func_P", "parked"))
    t = "## Open\n\n" + table(("func_A", "open")) + "\n## Parked\n\n" + table(("func_P", "parked"), ("func_B", "parked"))
    want = "## Open\n\n" + table(("func_A", "open, 3 diff")) + "\n## Parked\n\n" + table(("func_P", "parked"), ("func_B", "parked"))
    case("move to another table", b, o, t, want)

    # CRLF in, LF out.
    b = table(("func_A", "open"), ("func_B", "open"))
    o = table(("func_A", "open"), ("func_B", "parked")).replace("\n", "\r\n")
    t = table(("func_A", "kind: slot"), ("func_B", "open"))
    case("crlf", b, o, t, table(("func_A", "kind: slot"), ("func_B", "parked")))

    # An escaped pipe in a cell; both sides edit the same row in different places.
    b = HEAD + "| u | `func_A` | `a \\| b` keeps both | open |\n"
    o = HEAD + "| u | `func_A` | `a \\| b` keeps both bits | open |\n"
    t = HEAD + "| u | `func_A` | `a \\| b` keeps both | kind: colour |\n"
    case("escaped pipe", b, o, t, HEAD + "| u | `func_A` | `a \\| b` keeps both bits | kind: colour |\n")

    # Both edit the same words of a row: that row alone is a conflict.
    b = table(("func_A", "open"), ("func_B", "open"))
    o = table(("func_A", "parked"), ("func_B", "open"))
    t = table(("func_A", "retired"), ("func_B", "kind: type"))
    want = (HEAD + "<<<<<<< ours\n| u | `func_A` | parked |\n=======\n| u | `func_A` | retired |\n"
            ">>>>>>> theirs\n| u | `func_B` | kind: type |\n")
    case("row conflict", b, o, t, want, 1)

    # A changed row the other side removed is a conflict, not a silent drop.
    b = table(("func_A", "open"), ("func_B", "open"))
    o = table(("func_A", "open"))
    t = table(("func_A", "open"), ("func_B", "parked"))
    want = HEAD + "| u | `func_A` | open |\n<<<<<<< ours\n=======\n| u | `func_B` | parked |\n>>>>>>> theirs\n"
    case("changed vs removed", b, o, t, want, 1)

    # Prose and headings merge as git does: both changed is a conflict.
    b = "# T\n\nThe pool grows by eight.\n"
    o = "# T\n\nThe pool grows by sixteen.\n"
    t = "# T\n\nThe pool grows by four.\n"
    want = "# T\n\n<<<<<<< ours\nThe pool grows by sixteen.\n=======\nThe pool grows by four.\n>>>>>>> theirs\n"
    case("prose conflict", b, o, t, want, 1)

    # Both sides append a section at the end of the doc: ours', then theirs'.
    b = "# Log\n\n## a1\n\nText.\n"
    o = b + "\n## o1\n\nOurs.\n"
    t = b + "\n## t1\n\nTheirs.\n"
    case("both append sections", b, o, t, b + "\n## o1\n\nOurs.\n\n## t1\n\nTheirs.\n")

    # The check finds the three incident shapes in a bad merge.
    b = table(("func_A", "open"), ("func_B", "open"), ("func_C", "open"))
    o = table(("actor_init", "open"), ("func_B", "open"), ("func_C", "open"))
    t = table(("func_A", "open"), ("func_B", "kind: slot"))
    bad = table(("actor_init", "open"), ("func_A", "open"), ("func_B", "open"), ("func_C", "open"), ("func_C", "open"))
    probs = check(*(split(x)[0] for x in (b, o, t, bad)))
    for want in ("lost: theirs's change", "kept: removed by theirs", "kept: changed by theirs", "duplicated: `func_C`"):
        if not any(p.startswith(want) for p in probs):
            fails.append("check misses %r in %s" % (want, probs))

    for f in fails:
        print("FAIL", f)
    print("selftest: %d failures" % len(fails))
    return 1 if fails else 0


def main(argv):
    if argv[:1] == ["--selftest"]:
        return selftest()
    if argv[:1] == ["--check"] and len(argv) == 5:
        B, O, T, M = (split(read(a))[0] for a in argv[1:])
        probs = check(B, O, T, M)
        for p in probs:
            print(p)
        print("check: %d problems" % len(probs))
        return 1 if probs else 0
    out = None
    if "-o" in argv:
        k = argv.index("-o")
        out = argv[k + 1]
        argv = argv[:k] + argv[k + 2:]
    if len(argv) != 3 or argv[0].startswith("-"):
        print(__doc__.split("\n\n")[1])
        return 2
    b, o, t = (read(a) for a in argv)
    text, n = merge_text(b, o, t)
    with open(out or argv[1], "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    if n:
        print("docmerge: %d conflicts in %s" % (n, out or argv[1]))
    return 1 if n else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
