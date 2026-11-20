#!/usr/bin/env python3
"""Checks the prose people read (C/C++ comments and the docs) against the writing rules.

    python tools/proselint.py [PATH ...] [--check ID,...] [--all] [--list] [--count] [--sample N [--seed S]]

With no PATH it scans the comments of src/ and include/ (not zlib and libpng, whose comments
are upstream text) and the Markdown of docs/ (not the logs: docs/matching-log.md,
docs/hard-functions-done.md, docs/renamed-symbols.md, docs/function-index.md, nor the generated
docs/units/). A PATH may be a file or a folder. Each hit prints as `FILE:LINE: id: text`;
the exit code is 1 when anything is reported.

The rules are CLAUDE.md "Design and writing for people" and docs/contributing.md "Naming"
(comments), with Wikipedia's "Signs of AI writing" as the reference. The patterns are kept
narrow on purpose: a reported line should usually need rewriting. `--list` prints each check
with the precision measured when it was written (proselint1, 2026-11-20: 30 random hits read
by hand). bold-lead runs only when asked for (--check bold-lead, or --all), since most lists it
finds are reference lists whose labels are a judgement call.

--count prints the hits per check instead of the hits; --sample N prints N random hits (seed
--seed, default 1), which is how the precision notes were measured.
"""

import argparse
import os
import random
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

SKIP_DOCS = {"matching-log.md", "hard-functions-done.md", "renamed-symbols.md", "function-index.md"}
SKIP_DIRS = {"zlib", "libpng", "units"}
SKIP_FILES = {"zlib.h", "zconf.h", "png.h", "pngconf.h"}

# id: (what it finds, precision note). Measured by proselint1 (2026-11-20) on the tree at
# cc824826: --sample 30 --seed 1 of the 37 hits, each read by hand; the checks with no hits there
# were tried on a test page of known tells (build/proselint1/fixture.md and fixture.c in that lane).
CHECKS = {
    "restates-name": ("a function comment that only restates the function's name "
                      "(`/* Card init. */` above card_init)",
                      "7 of 7 sampled restated the name; 10 in the tree once comments above #ifdef and @name markers were read, all rewritten"),
    "stale-name": ("a function, data or project-wide type name that docs/renamed-symbols.md "
                   "says was renamed", "5 of 6 sampled were stale (7 in the tree, 6 fixed); the "
                   "miss is a note quoting what a lane tried. Unit-scoped type rows, types a "
                   "source still defines and sentences giving the old name on purpose ('was "
                   "UnkFoo') are not reported"),
    "bold-lead": ("a list where every item (3 or more) opens with a short bold label "
                  "(off by default: run it with --check bold-lead or --all)",
                  "15 of 15 sampled had the shape, but only 3 (contributing.md's rule lists, "
                  "rewritten) needed rewriting: the rest are reference lists keyed by topic "
                  "(build stages, compiler versions, SDK libraries), a judgement call"),
    "empty-todo": ("TODO, FIXME, XXX or HACK with nothing after it, or only 'fix'/'check'/"
                   "'later'", "no hits in the tree; func_XXXXXXXX placeholders are not matched"),
    "name-the": ("'Name, the thing' titles: a heading, a bold label or the first line of an "
                 "own-line comment of the form 'Foo, the bar'",
                 "no hits after tightening; field comments beside code ('unk00, the points') "
                 "and list continuations are not read"),
    "not-x": ("a heading built on ', not X', and the 'not just X but Y' / 'it's not X, it's Y' "
              "shapes anywhere", "no hits after tightening; the plain ', not X' of technical "
              "prose (12 sampled, none a tell) and bold finding sentences are not reported"),
    "canned-heading": ("canned headings (Introduction, Conclusion, Key takeaways, Why it "
                       "matters, Final thoughts), and generic ones repeated in one file (Notes, "
                       "Details, Examples)", "no hits after tightening; a lone Overview or "
                       "Summary as the first section, and a specific subsection repeated per "
                       "section ('Blind spots' per gate), are not reported"),
    "tagline": ("a heading whose first paragraph is a one-line slogan (under 12 words, no code, "
                "no number) followed by more text, in a file where most headings have one",
                "no hits; only reported where at least half the headings (and 3 or more) carry one"),
    "self-ref": ("text about the page itself: 'this section describes', 'in this document', "
                 "'as mentioned above', 'let's look'", "no hits; a unit's opening comment "
                 "saying what the unit holds is not matched"),
    "filler": ("filler openers and phrases: 'it's worth noting', 'it is important to note', "
               "'in summary', 'in conclusion', 'needless to say', 'essentially,'", "no hits"),
    "serves-as": ("'serves as', 'plays a ... role' where 'is' says the same",
                  "no hits after tightening ('stands as' dropped: rulings use it for 'stays')"),
    "intensifier": ("empty intensifiers and inflated words: crucial, seamless, pivotal, robust, "
                    "delve, leverage, utilize, meticulous, intricate, 'a testament to', tapestry",
                    "no hits after tightening ('underscore' dropped: the character)"),
    "triad": ("rule-of-three padding: three abstract qualities in a row ('clear, simple and "
              "consistent')", "no hits; only abstract adjectives count, so lists of fields "
              "never hit"),
}
OFF_BY_DEFAULT = {"bold-lead"}

FILLER = re.compile(r"\b(it'?s worth noting|it is worth noting|worth mentioning|it is important to note|"
                    r"it'?s important to note|in summary\b|to summari[sz]e\b|in conclusion\b|"
                    r"needless to say|essentially,|at the end of the day|first and foremost)", re.I)
SERVES = re.compile(r"\b(serves as|serving as|plays an? (\w+ )?role)\b", re.I)
INTENS = re.compile(r"\b(crucial(ly)?|seamless(ly)?|pivotal|robust(ly|ness)?|delves?|delving|leverag(e|es|ed|ing)|"
                    r"utili[sz](e|es|ed|ing|ation)|meticulous(ly)?|intricate|intricacies|a testament to|"
                    r"tapestry|game[- ]changer|cutting[- ]edge|state[- ]of[- ]the[- ]art|empower\w*|"
                    r"streamlin\w+|showcas\w+|vibrant|nestled|groundbreaking)\b", re.I)
ABSTRACT = (r"(clear|simple|consistent|readable|reliable|efficient|maintainable|flexible|robust|"
            r"powerful|elegant|scalable|intuitive|clean|fast|safe|accurate|concise|thorough|"
            r"comprehensive|modular|portable)")
TRIAD = re.compile(r"\b%s, %s,? (and|or) %s\b" % (ABSTRACT, ABSTRACT, ABSTRACT), re.I)
NOTJUST = re.compile(r"\bnot (just|only|merely|simply) [^.;:]{1,60}?,? but\b|\bit'?s not [^.;]{1,40}, it'?s\b", re.I)
HEAD_NOT = re.compile(r", not ")
SELFREF = re.compile(r"\b(this (section|page|document|chapter|guide|handbook|file) (describes|explains|covers|"
                     r"lists|outlines|aims|will|is (meant|intended|designed))|in this (section|document|page|"
                     r"chapter|guide)\b|as (mentioned|noted|discussed|described) (above|below|earlier|previously)|"
                     r"below,? we |let'?s (look|take|dive)|we will (now )?(look|see|discuss))", re.I)
CANNED = re.compile(r"^(overview|introduction|conclusion|conclusions|summary|in summary|key takeaways?|"
                    r"takeaways|why (this|it) matters|final thoughts|wrapping up|background and context|"
                    r"the big picture)$", re.I)
GENERIC = re.compile(r"^(notes?|details|examples?|background|context|how it works|what it does|"
                     r"key points|usage|discussion|remarks|caveats|summary|overview)$", re.I)
TODO = re.compile(r"\b(TODO|FIXME|XXX|HACK)\b[\s:.\-!]*(fix( this| me)?|check( this)?|later|tbd|\?+)?[\s.!]*$")
NAME_THE = re.compile(r"^`?[A-Za-z_][\w:.]*(\(\))?`?, the [a-z]")
OLDNAME_CONTEXT = re.compile(r"\b(was|were|formerly|old name|renamed|previously|now)\b", re.I)

STOP = set("a an the of to for and or in on at this that it its is are be by with from into as "
           "one two all each any function routine helper does do which".split())


def name_tokens(name):
    name = name.split("::")[-1]
    parts = []
    for p in re.split(r"[_\W]+", name):
        parts += re.findall(r"[A-Z]?[a-z]+|[A-Z]+(?![a-z])|\d+", p)
    return [p.lower() for p in parts if p]


def word_in(word, tokens):
    for t in tokens:
        if word == t:
            return True
        n = min(len(word), len(t))
        if n >= 3 and word[:max(3, min(5, n))] == t[:max(3, min(5, n))]:
            return True
    return False


def load_renames():
    path = os.path.join(ROOT, "docs", "renamed-symbols.md")
    old = {}
    if not os.path.exists(path):
        return old
    # function and data rows, and type rows for the whole project (unit "-"); a unit-scoped or
    # field row leaves the old name valid elsewhere, and a name some row reuses as a new name is
    # not stale
    row = re.compile(r"^\| `([A-Za-z_]\w*)` \| `([^`]+)` \| (\w+) \| ([^|]*) \|")
    new = set()
    with open(path, encoding="utf-8") as f:
        for line in f:
            m = row.match(line)
            if not m or m.group(1) == m.group(2):
                continue
            new.add(m.group(2))
            if m.group(3) in ("function", "data") or (m.group(3) == "type" and m.group(4).strip() == "-"):
                old[m.group(1)] = m.group(2)
    for name in new:
        old.pop(name, None)
    # a type name some source still defines is another type of the same name: not stale
    types = [k for k in old if not re.match(r"(func|D|jtbl)_[0-9A-Fa-f]{8}$", k)]
    if types:
        define = re.compile(r"\b(?:struct|union|class|enum)\s+(%s)\b|\}\s*(%s)\s*;" %
                            ("|".join(types), "|".join(types)))
        for d in ("src", "include"):
            for base, dirs, files in os.walk(os.path.join(ROOT, d)):
                for fn in files:
                    if fn.endswith((".c", ".cpp", ".h", ".hpp")):
                        with open(os.path.join(base, fn), encoding="utf-8", errors="replace") as f:
                            for m in define.finditer(f.read()):
                                old.pop(m.group(1) or m.group(2), None)
    return old


RENAMED = {}
OLDRE = None


def strip_code(text):
    """Drops code spans and short quotations: a quoted phrase is mentioned, not used."""
    text = re.sub(r"`[^`]*`", "``", text)
    return re.sub(r'"[^"]{1,80}"', '""', text)


# ---------------------------------------------------------------- C comments

def own_line(src, i):
    """True when nothing but blanks comes before position i on its line."""
    return not src[src.rfind("\n", 0, i) + 1:i].strip()


def c_comments(src):
    """Yields (line, text, is_first_line, end_line) per comment line; blocks are grouped."""
    blocks = []
    i, n, line = 0, len(src), 1
    while i < n:
        c = src[i]
        if c == "\n":
            line += 1
            i += 1
        elif c in "\"'":
            q = c
            i += 1
            while i < n and src[i] != q:
                if src[i] == "\\":
                    i += 1
                elif src[i] == "\n":
                    break
                i += 1
            i += 1
        elif src.startswith("/*", i):
            j = src.find("*/", i + 2)
            if j < 0:
                j = n
            body = src[i + 2:j]
            blocks.append((line, body.split("\n"), "block", own_line(src, i)))
            line += body.count("\n")
            i = j + 2
        elif src.startswith("//", i):
            j = src.find("\n", i)
            if j < 0:
                j = n
            body = src[i + 2:j]
            if blocks and blocks[-1][2] == "line" and blocks[-1][0] + len(blocks[-1][1]) == line:
                blocks[-1][1].append(body)
            else:
                blocks.append((line, [body], "line", own_line(src, i)))
            i = j
        else:
            i += 1
    return blocks


FUNC_DEF = re.compile(r"^[A-Za-z_][\w\s\*&:<>,]*?\b([A-Za-z_]\w*(?:::~?\w+)?)\s*\([^;]*$")
INCLUDE_ASM = re.compile(r"^\s*INCLUDE_(?:ASM|RODATA)\([^,]+,\s*(\w+)\)")


def check_c(path, rel, out):
    with open(path, encoding="utf-8", errors="replace") as f:
        src = f.read()
    lines = src.split("\n")
    for start, body, kind, own in c_comments(src):
        clean = [re.sub(r"^\s*\*+\s?", "", b).rstrip() for b in body]
        clean = [c.rstrip("*").rstrip() for c in clean]
        for k, text in enumerate(clean):
            ln = start + k
            check_text(rel, ln, text, out)
            if own and (k == 0 or (k == 1 and not clean[0].strip())):
                if NAME_THE.match(text.strip()):
                    out.append((rel, ln, "name-the", text))
        # the line after the comment: a function definition or INCLUDE_ASM
        end = start + len(body) - 1
        nxt = end  # index of next line (0-based = end)
        while nxt < len(lines) and not lines[nxt].strip():
            nxt += 1
        if nxt >= len(lines) or nxt - end > 1:
            continue
        code = lines[nxt]
        if code.startswith("#if") and nxt + 1 < len(lines):
            code = lines[nxt + 1]  # a guarded body: #ifdef NON_MATCHING, then the definition
        m = INCLUDE_ASM.match(code) or (FUNC_DEF.match(code) if not code.startswith((" ", "\t", "#")) else None)
        if not m:
            continue
        name = m.group(1)
        if name in ("if", "while", "for", "switch", "return", "sizeof"):
            continue
        words = re.findall(r"[A-Za-z]+", " ".join(clean))
        content = [w.lower() for w in words if w.lower() not in STOP]
        if not content or len(words) > 8:
            continue
        toks = name_tokens(name)
        if toks and all(word_in(w, toks) for w in content):
            out.append((rel, start, "restates-name", " ".join(c.strip() for c in clean).strip()))


def check_text(rel, ln, text, out, stale=True):
    """The checks that apply to any line of prose."""
    plain = strip_code(text)
    for cid, rx in (("filler", FILLER), ("serves-as", SERVES), ("intensifier", INTENS),
                    ("triad", TRIAD), ("not-x", NOTJUST), ("self-ref", SELFREF)):
        if rx.search(plain):
            if cid == "serves-as" and re.search(r"\bserves \d", plain):
                continue
            out.append((rel, ln, cid, text))
    if TODO.search(text) and not re.search(r"XXXX", text):
        out.append((rel, ln, "empty-todo", text))
    if stale and OLDRE is not None:
        for m in OLDRE.finditer(text):
            before = text[max(0, m.start() - 80):m.start()]
            after = text[m.end():m.end() + 40]
            if (OLDNAME_CONTEXT.search(before) or OLDNAME_CONTEXT.search(after)
                    or re.search(r"\b%s\b" % re.escape(RENAMED[m.group(0)]), text)):
                continue
            out.append((rel, ln, "stale-name", "%s (now %s): %s" % (m.group(0), RENAMED[m.group(0)], text)))
            break


# ---------------------------------------------------------------- Markdown

HEADING = re.compile(r"^(#{1,6})\s+(.*?)\s*#*\s*$")
LIST_ITEM = re.compile(r"^(\s*)(?:[-*+]|\d+\.)\s+(.*)$")
BOLD_LEAD = re.compile(r"^\*\*[^*]+\*\*")


def check_md(path, rel, out):
    with open(path, encoding="utf-8", errors="replace") as f:
        lines = f.read().split("\n")
    in_code = False
    # docs/proposed-names.md and the Rulings of docs/contributing.md keep old names (tools/rename.py)
    rulings = lines.index("## Rulings") if rel.endswith("contributing.md") and "## Rulings" in lines else len(lines)
    keep_old = rel.endswith("proposed-names.md")
    headings = []  # (line, level, text, tagline?)
    lists = []  # current list: [(line, indent, bold?)]
    cur = []

    def flush_list():
        top = [x for x in cur if x[1] == min(i[1] for i in cur)] if cur else []
        if len(top) >= 3 and all(x[2] for x in top):
            # labels that are terms (a code span, a version, a number) make a glossary: skip
            terms = sum(1 for x in top if re.match(r"^\s*(?:[-*+]|\d+\.)\s+\*\*[`\d]", lines[x[0] - 1]))
            if terms * 2 >= len(top):
                return
            # a bold sentence that states the item's finding is a summary, not a label: the tell
            # is the short inline header ("**Split.**", "**Names:**")
            labels = [re.match(r"^\s*(?:[-*+]|\d+\.)\s+\*\*([^*]+)\*\*", lines[x[0] - 1]).group(1) for x in top]
            short = sum(1 for t in labels if len(t.split()) <= 5)
            if short * 2 < len(top):
                return
            out.append((rel, top[0][0], "bold-lead", lines[top[0][0] - 1].strip()))

    for idx, raw in enumerate(lines):
        ln = idx + 1
        stale = not keep_old and idx < rulings
        if raw.lstrip().startswith("```"):
            in_code = not in_code
            continue
        if in_code:
            continue
        if raw.lstrip().startswith("|"):
            # table rows: prose cells still count, but skip header separators
            if not re.match(r"^\s*\|[\s:\-|]+\|\s*$", raw):
                check_text(rel, ln, raw, out, stale)
            continue
        h = HEADING.match(raw)
        if h:
            if cur:
                flush_list()
                cur = []
            level, text = len(h.group(1)), h.group(2)
            plain = strip_code(text)
            if HEAD_NOT.search(plain):
                out.append((rel, ln, "not-x", raw))
            if NAME_THE.match(plain.strip()) or re.match(r"^[\d.]*\s*[A-Z][\w\-]*, the [a-z]", plain):
                out.append((rel, ln, "name-the", raw))
            bare = re.sub(r"^[\d.]+\s*", "", plain).strip()
            first = not any(x[1] >= 2 for x in headings)
            if level >= 2 and CANNED.match(bare) and not (first and re.match(r"(?i)(overview|summary|introduction)$", bare)):
                out.append((rel, ln, "canned-heading", raw))
            # a generic heading repeated in one file ("### Notes" under every section); a specific
            # subsection name repeated per section ("### Blind spots" per gate) is structure
            seen = [x for x in headings if x[1] == level and x[5] == text.strip().lower()]
            if seen and GENERIC.match(bare):
                if len(seen) == 1:
                    out.append((rel, seen[0][0], "canned-heading", seen[0][2]))
                out.append((rel, ln, "canned-heading", raw))
            check_text(rel, ln, raw, out, stale)
            # tagline: first paragraph after the heading is a single short line, then more text
            j = idx + 1
            while j < len(lines) and not lines[j].strip():
                j += 1
            tag = False
            if j < len(lines) and j + 1 < len(lines):
                para = lines[j].strip()
                follow = lines[j + 1].strip() == "" and any(l.strip() and not HEADING.match(l)
                                                             for l in lines[j + 2:j + 4])
                words = para.split()
                if (follow and 0 < len(words) < 12 and para.endswith(".") and "`" not in para
                        and not re.search(r"\d", para) and not HEADING.match(para)
                        and not LIST_ITEM.match(para) and not para.startswith("|")):
                    tag = True
            headings.append((ln, level, raw, tag, j + 1, text.strip().lower()))
            continue
        li = LIST_ITEM.match(raw)
        if li:
            item = li.group(2)
            cur.append((ln, len(li.group(1)), bool(BOLD_LEAD.match(item))))
            if BOLD_LEAD.match(item):
                lead = re.match(r"^\*\*([^*]+)\*\*", item).group(1)
                if NAME_THE.match(strip_code(lead).strip()):
                    out.append((rel, ln, "name-the", raw))
            check_text(rel, ln, raw, out, stale)
            continue
        if cur and raw.strip() and not raw.startswith((" ", "\t")):
            flush_list()
            cur = []
        elif cur and not raw.strip():
            # a blank line ends the list unless an item follows
            nxt = next((l for l in lines[idx + 1:] if l.strip()), "")
            if not LIST_ITEM.match(nxt):
                flush_list()
                cur = []
        check_text(rel, ln, raw, out, stale)
    if cur:
        flush_list()
    sub = [h for h in headings if h[1] >= 2]
    tagged = [h for h in sub if h[3]]
    if len(tagged) >= 3 and len(tagged) * 2 >= len(sub):
        for h in tagged:
            out.append((rel, h[4], "tagline", lines[h[4] - 1].strip()))


# ---------------------------------------------------------------- driver

def walk(paths):
    for p in paths:
        if os.path.isfile(p):
            yield p
            continue
        for d, dirs, files in os.walk(p):
            dirs[:] = sorted(x for x in dirs if x not in SKIP_DIRS)
            for fn in sorted(files):
                if fn in SKIP_FILES or fn in SKIP_DOCS:
                    continue
                if fn.endswith((".c", ".cpp", ".h", ".hpp", ".md")):
                    yield os.path.join(d, fn)


def main():
    global RENAMED, OLDRE
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("paths", nargs="*")
    ap.add_argument("--check", help="comma-separated check ids to run (default: all but bold-lead)")
    ap.add_argument("--all", action="store_true", help="run every check, bold-lead too")
    ap.add_argument("--list", action="store_true", help="list the checks and their precision notes")
    ap.add_argument("--count", action="store_true", help="print hits per check")
    ap.add_argument("--sample", type=int, help="print N random hits")
    ap.add_argument("--seed", type=int, default=1)
    a = ap.parse_args()
    if a.list:
        for cid, (what, prec) in CHECKS.items():
            print("%s: %s\n    precision: %s" % (cid, what, prec))
        return 0
    RENAMED = load_renames()
    if RENAMED:
        OLDRE = re.compile(r"\b(%s)\b" % "|".join(sorted(RENAMED, key=len, reverse=True)))
    paths = a.paths or [os.path.join(ROOT, x) for x in ("src", "include", "docs")]
    out = []
    for path in walk(paths):
        rel = os.path.relpath(path, ROOT).replace("\\", "/")
        if path.endswith(".md"):
            check_md(path, rel, out)
        else:
            check_c(path, rel, out)
    if a.check:
        want = set(a.check.split(","))
        bad = want - set(CHECKS)
        if bad:
            sys.exit("unknown check: " + ", ".join(sorted(bad)))
        out = [o for o in out if o[2] in want]
    elif not a.all:
        out = [o for o in out if o[2] not in OFF_BY_DEFAULT]
    out.sort(key=lambda o: (o[0], o[1], o[2]))
    if a.count:
        for cid in CHECKS:
            if cid in OFF_BY_DEFAULT and not (a.all or a.check):
                continue
            print("%-15s %d" % (cid, sum(1 for o in out if o[2] == cid)))
        return 1 if out else 0
    if a.sample:
        random.Random(a.seed).shuffle(out)
        out = sorted(out[:a.sample], key=lambda o: (o[0], o[1]))
    for rel, ln, cid, text in out:
        text = " ".join(text.split())
        if len(text) > 200:
            text = text[:197] + "..."
        print("%s:%d: %s: %s" % (rel, ln, cid, text))
    return 1 if out else 0


if __name__ == "__main__":
    sys.exit(main())
