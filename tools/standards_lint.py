#!/usr/bin/env python3
"""Checks the mechanical part of the standards (docs/contributing.md, S4-S16).

    python tools/standards_lint.py [--files PATH ...] [--diff BASE] [--count] [--no-detail] [--selftest]

With no option it reads every C/C++ source and header in src/ and include/ (not the
imported zlib and libpng, which S16 covers), the repository's Markdown docs for S14
(docs/, README.md, CREDITS.md), config/symbol_addrs.txt and build/main.map for S12 and
config/renames.tsv for S13. Each hit prints as

    REFUSE S9 src/game/game_2A7270.c:120: arg0 -- name the parameter from what it holds
    COUNT S10 src/game/game_2FC0B0.c:306: *(s32 *)((char *)... -- add the field to the struct

REFUSE is a construct the standards refuse; COUNT is debt the progress report counts.
--diff BASE keeps only the lines the branch adds since its merge base with BASE (the
working tree against that commit, so uncommitted lines count too): a refused construct
there is the branch's own. In --diff mode S12 reports only violations that BASE did not
have, and S11/S13/S16 (whole-tree counts) are skipped. --files limits the scan to the
named files. --count prints the debt counts as JSON (what tools/progress.py shows beside
the matched numbers). --no-detail prints only the summary line. The exit code is 1 when
anything is refused (in the scanned lines), else 0.

Exceptions are lines of docs/standards-exceptions.tsv (rule, file, symbol, match, ruling,
reason): a hit of that rule in that file whose line contains `match` (or matches /regex/)
is not reported. Each line cites its ruling in docs/rulings.md. A whole-tree run prints a
NOTE for an exception that no longer matches anything.

S15 (format and warnings) is a note only: the repository has no .clang-format yet, and the
compile logs are not kept in a form this tool can diff.
"""

import argparse
import hashlib
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC_EXT = (".c", ".cpp", ".cc", ".h", ".hpp", ".inc")
IMPORTED_DIRS = ("src/zlib/", "src/libpng/")
IMPORTED_FILES = ("include/zlib.h", "include/zconf.h")
LIBRARIES = {"zlib": ("src/zlib/", "include/zlib.h", "include/zconf.h"),
             "libpng": ("src/libpng/",)}
DOC_FILES = ("README.md", "CREDITS.md")
# Append-only logs: each entry is opened by its lane, so lane IDs there are log anchors.
LOG_DOCS = ("docs/matching-log.md", "docs/hard-functions-done.md", "docs/rulings.md")
# Docs the tools write from data (rename.py, openwork.py, fnindex.py, hardkind.py, the unit
# pages): out of S14's scope, since a lane ID there comes from the rows they are written from.
GENERATED_DOCS = ("docs/renamed-symbols.md", "docs/open-work.md", "docs/function-index.md",
                  "docs/hard-kinds.tsv")
GENERATED_DOC_DIRS = ("docs/units/",)
EXCEPTIONS = "docs/standards-exceptions.tsv"

# ---------------------------------------------------------------- patterns

# S4: inline asm statements, asm functions and asm blocks.
RE_ASM = re.compile(r"\b(?:__asm__|__asm|asm)\b(?!\s*\.)")
# S5
RE_PRAGMA = re.compile(r"^\s*#\s*pragma\b\s*(\w*)")
RE_VOLATILE = re.compile(r"\bvolatile\b")
# A memory-mapped hardware register: a cast of a constant address (ruling alch26).
RE_MMIO = re.compile(r"\(\s*volatile\s+[\w ]+\*\s*\)\s*\(?\s*0x[0-9A-Fa-f]+")
RE_BARRIER = re.compile(r"\b(?:_ReadWriteBarrier|__memory_barrier|__sync_synchronize)\b")
RE_INLINE_ATTR = re.compile(r"\b(?:__forceinline|__noinline|noinline|always_inline)\b"
                            r"|__attribute__\s*\(\(\s*(?:noinline|always_inline|optimize)")
RE_REGPIN = re.compile(r"\bregister\b[^;=]*\b(?:asm|__asm__)\s*\(")
RE_EXPECT = re.compile(r"\b__builtin_expect\b")
# S6
RE_EMPTY_IF = re.compile(r"\b(?:if|else)\b(?:\s*\((?:[^()]|\([^()]*\))*\))?\s*(?:\{\s*\}|;)")
RE_ELSE_EMPTY = re.compile(r"\belse\s*(?:\{\s*\}|;)")
# Loops are left out: an empty loop body is a wait or a search the original had
# (`while (sceSifCheckStatRpc(client) != 0) {}`).
RE_CONTROL_OPEN = re.compile(r"(?:^|[};]\s*)(?:if|else|switch)\b[^{}]*\{$")
RE_BARE_EMPTY = re.compile(r"^\s*\{\s*\}\s*;?\s*$")
RE_SELF_ASSIGN = re.compile(r"(?<![\w.>\]=!<>+\-*/%&|^])\s*((?:\*\s*)?[A-Za-z_]\w*(?:(?:\.|->)\w+|\[\w+\])*)"
                            r"\s*=(?!=)\s*\1\s*;")
# S9 refused: m2c, Ghidra and IDA leftovers.
S9_REFUSED = [
    (r"\btemp_[rfvastk][0-9]+(?:_[0-9]+)?\b", "m2c temp"),
    (r"\bvar_[rfvastk][0-9]+(?:_[0-9]+)?\b", "m2c var"),
    (r"\bsp[0-9A-F]*[0-9][0-9A-F]*\b", "m2c stack slot"),
    (r"\barg[0-9]+\b", "m2c argument"),
    (r"\bsaved_reg_\w+", "m2c saved register"),
    (r"\bunksp\w*", "m2c stack slot"),
    (r"\bM2C_[A-Z_]+\b", "m2c macro"),
    (r"(?:^|[(,;{]\s*)\?\s*\**\s*[A-Za-z_]", "m2c unknown type"),
    (r"\bundefined[1-8]?\b", "Ghidra type"),
    (r"\bparam_[0-9]+\b", "Ghidra parameter"),
    (r"\blocal_[0-9a-f]*[0-9][0-9a-f]*\b", "Ghidra local"),
    (r"\bin_(?:r|v|a|t|s|f)[0-9]+\b", "Ghidra input register"),
    (r"\b(?:u|i|p|b|c|s|f|d|l|pu|pi|pc|ps|pp)Var[0-9]+\b", "Ghidra variable"),
    (r"\b(?:CONCAT|SUB|ZEXT|SEXT)[0-9]{2}\b", "Ghidra helper"),
    (r"\b(?:_DWORD|_BYTE|_WORD|_QWORD|LODWORD|HIDWORD|LOBYTE|HIBYTE)\b", "IDA type"),
    (r"\b__int(?:8|16|32|64)\b", "IDA type"),
]
S9_REFUSED = [(re.compile(p), what) for p, what in S9_REFUSED]
# S9 counted: placeholder symbol names and offset-named fields.
RE_PLACEHOLDER = re.compile(r"\b(?:func_[0-9A-Fa-f]{8}|D_[0-9A-Fa-f]{8}|fn_[0-9A-Fa-f]{6,8}|FUN_[0-9A-Fa-f]+"
                            r"|sub_[0-9A-Fa-f]{6,8}|lbl_[0-9A-Fa-f]+|DAT_[0-9A-Fa-f]+"
                            r"|script_op_[0-9A-Fa-f]{6}_[0-9]+|vfunc[0-9A-Fa-f]{2,3}|jtbl_[0-9A-Fa-f]{8})\b")
RE_UNK_FIELD = re.compile(r"^\s*(?:(?:const|unsigned|signed|struct|volatile)\s+)*[A-Za-z_][\w<>:]*[\s*&]+"
                          r"(?:(?:\w+\s*,\s*)*)(unk_?[0-9A-Fa-f]+|field_0x[0-9A-Fa-f]+)\s*(?:\[|;|:|,)")
# S10: a field reached as an offset from a cast byte pointer.
RE_OFFSET = re.compile(r"\*\s*\(\s*[\w ]+\*+\s*\)\s*\(\s*\(\s*(?:const\s+)?(?:u8|s8|char|unsigned char|signed char|"
                       r"int|u32|s32|unsigned int|uintptr_t)\s*\*?\s*\)\s*[^;]*?\+\s*(?:[\w ]+\*\s*)?"
                       r"(?:0x[0-9A-Fa-f]+|[0-9]+)\s*\)")
# S11
RE_STRUCT_DEF = re.compile(r"^\s*(?:typedef\s+)?(?:struct|union|class|enum)\s+([A-Za-z_]\w*)\s*(?::[^{;]*)?\{")
RE_TYPEDEF = re.compile(r"^\s*typedef\b[^;{]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*;")
RE_TYPEDEF_CLOSE = re.compile(r"^\s*\}\s*([A-Za-z_]\w*)\s*;")
RE_PROTO = re.compile(r"^(?:extern\s+(?:\"C\"\s+)?)?(?:(?:static|inline|const|unsigned|signed|struct)\s+)*"
                      r"[A-Za-z_][\w:<>]*[\s*&]+([A-Za-z_]\w*)\s*\([^;{}]*\)\s*;")
RE_LINKAGE = re.compile(r'^\s*(?:extern\s+"\s*"|namespace\b[^{]*)\s*\{')
# S14
MODEL_NAMES = r"Claude|Anthropic|ChatGPT|GPT-?[0-9][\w.]*|OpenAI|Copilot|Gemini|Opus|Sonnet|Haiku|LLM|Codex"
CODE_TOOLS = r"m2c|permuter|decomp-permuter|Ghidra|IDA"
RE_MODEL = re.compile(r"(?<![\w-])(?:%s)(?![\w-])" % MODEL_NAMES)
RE_TOOL = re.compile(r"(?<![\w-])(?:%s)(?![\w-])" % CODE_TOOLS)
RE_PATH = re.compile(r"(?<![\w/])[A-Za-z]:[\\/](?=[\w.])|(?<![\w])/(?:home|Users|mnt/[a-z])/\w")
RE_EMAIL = re.compile(r"\b[\w.+-]+@[A-Za-z0-9-]+\.[A-Za-z0-9.-]*[A-Za-z]\b")
RE_DATE = re.compile(r"^\d{4}-\d{2}-\d{2}$")
# The handbook's facts are its bullets; each new one ends with its confidence tag, alone
# (`[likely]`) or with its evidence (`[likely: the opcode's body]`).
HANDBOOK = "docs/game-engine.md"
RE_BULLET = re.compile(r"^\s*[-*]\s+\S")
RE_CONFIDENCE = re.compile(r"\[(?:confirmed|likely|guess)(?:\]|:)")

FIXES = {
    "S4": "write it as C; an owner-approved exception is a line of docs/standards-exceptions.tsv",
    "S5": "drop it, or cite the original's use in docs/standards-exceptions.tsv",
    "S6": "remove the junk statement",
    "S9": "give it a real name and type",
    "S9c": "name it from evidence (config/renames.tsv)",
    "S10": "add the field to the struct and use its name",
    "S11": "use the definition in include/ (move a type used twice there)",
    "S12": "give the symbol one name and one address",
    "S13": "add a row with its evidence to config/renames.tsv",
    "S14": "say what the code does; lane IDs, tool names, paths and e-mails stay out",
    "S16": "add an UPSTREAM file with the imported files' checksums",
}

# ---------------------------------------------------------------- helpers


def rel(path):
    return os.path.relpath(path, ROOT).replace("\\", "/")


def read(path):
    with open(path, encoding="utf-8", errors="replace") as f:
        return f.read()


def imported(r):
    return r.startswith(IMPORTED_DIRS) or r in IMPORTED_FILES


def source_files():
    out = []
    for top in ("src", "include"):
        for d, dirs, files in os.walk(os.path.join(ROOT, top)):
            dirs.sort()
            for f in sorted(files):
                p = os.path.join(d, f)
                if f.endswith(SRC_EXT) and not imported(rel(p)):
                    out.append(rel(p))
    return out


def doc_files():
    out = [f for f in DOC_FILES if os.path.exists(os.path.join(ROOT, f))]
    for d, dirs, files in os.walk(os.path.join(ROOT, "docs")):
        dirs.sort()
        out += [rel(os.path.join(d, f)) for f in sorted(files) if f.endswith(".md")]
    return [f for f in out if not generated_doc(f)]


def generated_doc(f):
    """A doc the tools write from data (S14 is checked where the data is written)."""
    return f in GENERATED_DOCS or f.startswith(GENERATED_DOC_DIRS)


def split_c(text):
    """Per line: (code with comments and literals blanked, comment text)."""
    code, comm = [], []
    cl, ml = [], []
    i, n = 0, len(text)
    state = None  # None, "line", "block", '"', "'"
    while i < n:
        c = text[i]
        if c == "\n":
            code.append("".join(cl)); comm.append("".join(ml)); cl, ml = [], []
            if state == "line":
                state = None
            i += 1
            continue
        if state is None:
            if text.startswith("//", i):
                state = "line"; i += 2; continue
            if text.startswith("/*", i):
                state = "block"; i += 2; continue
            if c in "\"'":
                state = c; cl.append(c); i += 1; continue
            cl.append(c)
        elif state == "line":
            ml.append(c)
        elif state == "block":
            if text.startswith("*/", i):
                state = None; i += 2; continue
            ml.append(c)
        else:
            if c == "\\" and i + 1 < n and text[i + 1] != "\n":
                cl.append("  "); i += 2; continue
            if c == state:
                state = None
            cl.append(c if state is None else " ")
        i += 1
    code.append("".join(cl)); comm.append("".join(ml))
    return code, comm


def load_exceptions():
    out = []
    p = os.path.join(ROOT, EXCEPTIONS)
    if not os.path.exists(p):
        return out
    for line in read(p).splitlines():
        if not line.strip() or line.startswith("#") or line.startswith("rule\t"):
            continue
        cols = line.split("\t")
        if len(cols) < 4:
            continue
        m = cols[3]
        rx = re.compile(m[1:-1]) if len(m) > 1 and m.startswith("/") and m.endswith("/") else None
        out.append((cols[0], cols[1], m, rx))
    return out


def lane_ids():
    ids = set()
    p = os.path.join(ROOT, "config", "renames.tsv")
    if os.path.exists(p):
        for line in read(p).splitlines():
            if line.startswith("#"):
                m = re.match(r"#\s*([\w, -]+?),\s*\d{4}-", line)
                if m:
                    ids.update(re.split(r"[,\s]+", m.group(1)))
                continue
            cols = line.split("\t")
            if len(cols) >= 4:
                ids.update(re.split(r"[,\s/]+", cols[3]))
    # The matching log's entry headings ("## alch80, 2026-11-08") name every merged lane.
    p = os.path.join(ROOT, "docs", "matching-log.md")
    if os.path.exists(p):
        for m in re.finditer(r"^## ([^\n]*?),\s*\d{4}-", read(p), re.M):
            ids.update(re.split(r"[,\s/]+|-(?=[a-z])", m.group(1)))
    h = os.path.join(ROOT, "handoff")
    if os.path.isdir(h):
        for f in os.listdir(h):
            ids.add(re.split(r"[.]", f)[0].split("-")[0])
    # The ruling log's openings ("- (alch69, alch70, 2026-11-09; S5)") name the lanes that ruled.
    p = os.path.join(ROOT, "docs", "rulings.md")
    if os.path.exists(p):
        for m in re.finditer(r"^- \(([^)]*?),\s*\d{4}-", read(p), re.M):
            ids.update(re.split(r"[,\s/]+", m.group(1)))
    # Only IDs with a digit: a lane named by a plain word would match ordinary text.
    return {i for i in ids if re.fullmatch(r"[a-z][a-z_]*[0-9][a-z0-9]*", i or "")}


# The lane families, for the IDs that appear only inline (a lane whose handoff, rows and log
# entry are gone or were never written: alch281, rename16, igref2).
LANE_FAMILY = (r"(?:alch|rename|sig|avname|bigname|cdraft|typename|read|aread|game|igref|debt|lint"
               r"|standards)[0-9]+[a-z]?")
# A lane ID is not followed by a file extension: `ps2layer.h` names a header, not the lane.
RE_LANE_END = r"(?![\w]|\.[A-Za-z]\w*\b)"


# ---------------------------------------------------------------- the checker


class Lint:
    def __init__(self, lanes=None, exceptions=None):
        self.hits = []  # (verdict, rule, file, line, text, what)
        self.exc = load_exceptions() if exceptions is None else exceptions
        self.used = set()  # the exceptions that allowed a hit
        self.lanes = lane_ids() if lanes is None else lanes
        self.re_lane = (re.compile(r"(?<![\w-])(%s|%s)%s" % ("|".join(sorted(map(re.escape, self.lanes),
                        key=len, reverse=True)), LANE_FAMILY, RE_LANE_END)) if self.lanes else None)
        self.every = False  # record every lane ID and S9 construct of a line, not the first
        # --diff: a new bullet of the handbook must carry its confidence tag (old ones carry none)
        self.handbook_tags = False
        # --diff: (file, line) -> the old versions of a changed line (the hunk's removed lines;
        # the one at the same place when the hunk replaces as many lines as it removes)
        self.old = {}
        self._old_hits = {}
        self.placeholders = set()
        self.unk_fields = 0
        self.defs = {}    # name -> [(file, line, kind)]
        self.protos = {}  # name -> [(file, line)]

    def excepted(self, rule, f, text):
        for e in self.exc:
            r, ef, m, rx = e
            if r == rule and ef == f and (rx.search(text) if rx else m in text):
                self.used.add(e)
                return True
        return False

    def hit(self, verdict, rule, f, ln, text, what, fix_key=None):
        """Record a hit; False when an exception allows it or (--diff) the line's old version
        had the same hit (the same lane ID, construct or name), so the change did not add it."""
        if self.excepted(rule, f, text):
            return False
        what = what or FIXES[fix_key or rule]
        if (f, ln) in self.old and (verdict, rule, what) in self.old_hits(f, ln):
            return False
        self.hits.append((verdict, rule, f, ln, text.strip()[:120], what))
        return True

    def old_hits(self, f, ln):
        """The hits of a changed line's old versions, each read on its own (a C line both as
        code and as comment text, since its comment context is not known)."""
        key = (f, ln)
        if key not in self._old_hits:
            sub = Lint(lanes=self.lanes, exceptions=[])
            sub.every = True
            sub.handbook_tags = self.handbook_tags
            for raw in self.old[key]:
                if f.endswith(SRC_EXT):
                    code, comm = split_c(raw)
                    sub.c_line(f, ln, code[0], comm[0], raw)
                    sub.comment(f, ln, raw, source=True)
                else:
                    sub.comment(f, ln, raw, source=False, log=f in LOG_DOCS, credits=f in DOC_FILES)
            self._old_hits[key] = {(h[0], h[1], h[5]) for h in sub.hits}
        return self._old_hits[key]

    # One line of C: code (comments and literals blanked) and its comment text.
    def c_line(self, f, ln, code, comm, raw):
        if code.strip():
            self.c_code(f, ln, code, raw)
        if comm.strip():
            self.comment(f, ln, comm, source=True)

    def c_code(self, f, ln, code, raw):
        if RE_ASM.search(code):
            self.hit("REFUSE", "S4", f, ln, raw, "inline asm: " + FIXES["S4"])
        m = RE_PRAGMA.match(code)
        if m:
            self.hit("REFUSE", "S5", f, ln, raw, "#pragma %s: no pragma kind is in use; " % m.group(1) + FIXES["S5"])
        if RE_VOLATILE.search(code) and not RE_MMIO.search(code):
            self.hit("REFUSE", "S5", f, ln, raw, "volatile on ordinary memory: " + FIXES["S5"])
        for rx, what in ((RE_BARRIER, "optimisation barrier"), (RE_INLINE_ATTR, "inlining attribute"),
                         (RE_REGPIN, "register pin"), (RE_EXPECT, "__builtin_expect")):
            if rx.search(code):
                self.hit("REFUSE", "S5", f, ln, raw, what + ": " + FIXES["S5"])
        if RE_EMPTY_IF.search(code) or RE_ELSE_EMPTY.search(code) or RE_BARE_EMPTY.match(code):
            self.hit("REFUSE", "S6", f, ln, raw, "empty block: " + FIXES["S6"])
        m = RE_SELF_ASSIGN.search(code)
        if m:
            self.hit("REFUSE", "S6", f, ln, raw, "self-assignment of %s: " % m.group(1) + FIXES["S6"])
        # One hit per line: the first construct that is recorded (with --diff, the first that
        # the line's old version did not have).
        for what in ["%s `%s`" % (what, m.group(0).strip()) for rx, what in S9_REFUSED for m in rx.finditer(code)]:
            if self.hit("REFUSE", "S9", f, ln, raw, what + ": " + FIXES["S9"]) and not self.every:
                break
        names = set(RE_PLACEHOLDER.findall(code))
        if names:
            self.placeholders |= names
            self.hit("COUNT", "S9", f, ln, raw, "placeholder %s: %s" % (", ".join(sorted(names)), FIXES["S9c"]))
        m = RE_UNK_FIELD.match(code)
        if m:
            self.unk_fields += 1
            self.hit("COUNT", "S9", f, ln, raw, "field named by offset %s: name it from what it holds" % m.group(1))
        if RE_OFFSET.search(code):
            self.hit("COUNT", "S10", f, ln, raw, FIXES["S10"])

    def comment(self, f, ln, comm, source, log=False, credits=False):
        # README.md and CREDITS.md say openly which model writes the project, so they may name it.
        m = (not credits and RE_MODEL.search(comm)) or (source and RE_TOOL.search(comm))
        if m:
            self.hit("REFUSE", "S14", f, ln, comm, "names %s: %s" % (m.group(0), FIXES["S14"]))
        m = RE_PATH.search(comm)
        if m:
            self.hit("REFUSE", "S14", f, ln, comm, "local path: " + FIXES["S14"])
        m = RE_EMAIL.search(comm if source else re.sub(r"`[^`]*`", "", comm))
        if m:
            self.hit("REFUSE", "S14", f, ln, comm, "e-mail address: " + FIXES["S14"])
        if self.handbook_tags and f == HANDBOOK and RE_BULLET.match(comm) and not RE_CONFIDENCE.search(comm):
            self.hit("REFUSE", "S14", f, ln, comm, "handbook fact without [confirmed], [likely] or [guess]: "
                     "end it with the tag its evidence supports (the handbook's Rules)")
        if self.re_lane and not log:
            # One hit per line: the first lane ID that is not an anchor (and, with --diff, that
            # the line's old version did not have); `every` records them all (old_hits).
            for m in self.re_lane.finditer(comm):
                if source or not self.anchor(comm, m.start(), m.end()):
                    if self.hit("REFUSE", "S14", f, ln, comm, "lane ID %s: %s" % (m.group(1), FIXES["S14"])) \
                            and not self.every:
                        break

    def anchor(self, line, a, b):
        """A lane ID used as a log anchor in a doc: after `log:`, in a parenthesised group of
        lane IDs and dates, alone in a table cell, or in a heading; or a ruling's anchor after
        the word ruling (`ruling lint1`, `rulings alch69, alch70 and alch71`; ruling lint1)."""
        if line.lstrip().startswith("#"):
            return True
        if re.search(r"\blog:\s*(?:[\w-]+,\s*)*$", line[:a]):
            return True
        if re.search(r"\b[Rr]ulings?:?\s+`?(?:[\w-]+`?(?:,\s*|\s+and\s+)`?)*$", line[:a]):
            return True
        lo, hi = line.rfind("(", 0, a), line.find(")", b)
        if lo >= 0 and hi >= 0 and ")" not in line[lo:a]:
            parts = [p for p in re.split(r"[,;/\s]+|\band\b", line[lo + 1:hi]) if p]
            if all(self.lane_like(p) or RE_DATE.match(p) or p == "log:" for p in parts):
                return True
            # a ruling line's opening "(LANE, DATE; Sn; version N)" (ruling lint1)
            if re.match(r"\s*-\s*$", line[:lo]) and all(
                    self.lane_like(p) or RE_DATE.match(p) or re.fullmatch(r"S\d+|version|\d+", p) for p in parts):
                return True
        lo, hi = line.rfind("|", 0, a), line.find("|", b)
        if lo >= 0 and hi >= 0:
            parts = [p for p in re.split(r"[,;\s]+", line[lo + 1:hi]) if p]
            if all(self.lane_like(p) for p in parts):
                return True
        return False

    def lane_like(self, p):
        p = p.strip("`*")
        return p in self.lanes or re.fullmatch(r"[a-z]+[0-9]+(?:-[a-z]*[0-9]+)?", p) is not None

    # ------------------------------------------------------------ files

    def c_file(self, f, keep=None, text=None):
        text = read(os.path.join(ROOT, f)) if text is None else text
        raw = text.split("\n")
        code, comm = split_c(text)
        stack = []  # one entry per open brace: True for a linkage block, which stays file scope
        prev, prev_ln = "", 0  # the last line with code
        for i, (c, m) in enumerate(zip(code, comm)):
            ln = i + 1
            if keep is None or ln in keep:
                self.c_line(f, ln, c, m, raw[i])
            s = c.strip()
            if s:
                # A control statement's block that spans lines and holds nothing.
                if (s.startswith("}") and prev.endswith("{") and RE_CONTROL_OPEN.search(prev)
                        and (keep is None or prev_ln in keep)):
                    self.hit("REFUSE", "S6", f, prev_ln, raw[prev_ln - 1], "empty block: " + FIXES["S6"])
                prev, prev_ln = s, ln
            if all(stack):
                self.collect_defs(f, ln, c)
            linkage = RE_LINKAGE.match(c) is not None
            for ch in c:
                if ch == "{":
                    stack.append(linkage)
                    linkage = False
                elif ch == "}" and stack:
                    stack.pop()

    def collect_defs(self, f, ln, code):
        m = RE_STRUCT_DEF.match(code)
        if m:
            self.defs.setdefault(m.group(1), []).append((f, ln, "type"))
            return
        m = RE_TYPEDEF.match(code)
        if m and "(" not in code:
            self.defs.setdefault(m.group(1), []).append((f, ln, "typedef"))
            return
        m = RE_PROTO.match(code)
        if m and not code.startswith((" ", "\t")) and not re.match(r"^\s*(return|else|typedef)\b", code):
            self.protos.setdefault(m.group(1), []).append((f, ln))

    def doc_file(self, f, keep=None):
        for i, line in enumerate(read(os.path.join(ROOT, f)).split("\n")):
            if keep is None or i + 1 in keep:
                self.comment(f, i + 1, line, source=False, log=f in LOG_DOCS, credits=f in DOC_FILES)

    # ------------------------------------------------------------ whole-tree rules

    def s11(self):
        dup_types = 0
        for name, where in sorted(self.defs.items()):
            files = sorted({w[0] for w in where})
            # The same header included twice is one definition; a type in two files is two.
            if len(files) > 1 and not all(w[0].startswith("include/") for w in where[1:]):
                dup_types += len(files) - 1
                f, ln, _ = where[1]
                self.hit("COUNT", "S11", f, ln, name, "%s is also defined in %s: %s" % (
                    name, files[0] if files[0] != f else files[1], FIXES["S11"]))
        hdr = {n for n, w in self.protos.items() if any(x[0].startswith("include/") for x in w)}
        local = 0
        for name in sorted(hdr):
            for f, ln in self.protos[name]:
                if f.startswith("src/"):
                    local += 1
                    self.hit("COUNT", "S11", f, ln, name, "local prototype of %s, which include/ declares: %s"
                             % (name, FIXES["S11"]))
        unit_protos = sum(1 for w in self.protos.values() for f, _ in w if f.startswith("src/"))
        dup_protos = 0
        for name in sorted(set(self.protos) - hdr):
            files = sorted({f for f, _ in self.protos[name]})
            if len(files) > 1:
                dup_protos += 1
                f, ln = [w for w in self.protos[name] if w[0] == files[1]][0]
                self.hit("COUNT", "S11", f, ln, name, "%s is also declared in %s (%d units): put the "
                         "prototype in a header" % (name, files[0], len(files)))
        return dup_types, local, unit_protos, dup_protos


def symbol_rows(text):
    rows = []
    for ln, line in enumerate(text.splitlines(), 1):
        m = re.match(r"^\s*([^\s=/]+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;(.*)", line)
        if m:
            rows.append((m.group(1), int(m.group(2), 16), ln, m.group(3)))
    return rows


def s12_violations(sym_text, map_text):
    """Keys of S12 violations: ('name', name, addrs) and ('addr', addr, names)."""
    out = {}
    by_name, by_addr = {}, {}
    for name, addr, ln, rest in symbol_rows(sym_text):
        by_name.setdefault(name, {}).setdefault(addr, ln)
        if "type:label" not in rest:
            by_addr.setdefault(addr, {}).setdefault(name, ln)
    for name, addrs in by_name.items():
        if len(addrs) > 1:
            out[("name", name)] = ("config/symbol_addrs.txt", min(addrs.values()),
                                   "%s has %d addresses (%s)" % (name, len(addrs), ", ".join("0x%X" % a for a in sorted(addrs))))
    for addr, names in by_addr.items():
        if len(names) > 1:
            out[("addr", addr)] = ("config/symbol_addrs.txt", min(names.values()),
                                   "0x%X has %d names (%s)" % (addr, len(names), ", ".join(sorted(names))))
    if map_text:
        seen = {}
        for line in map_text.splitlines():
            m = re.match(r"^ {16}0x([0-9a-f]{8,16}) {16}([A-Za-z_][\w$.<>,:]*)$", line)
            if m:
                seen.setdefault(m.group(2), set()).add(int(m.group(1), 16))
        for name, addrs in seen.items():
            if len(addrs) > 1 and ("name", name) not in out:
                out[("name", name)] = ("build/main.map", 0, "%s is linked at %d addresses (%s)" % (
                    name, len(addrs), ", ".join("0x%X" % a for a in sorted(addrs))))
    return out


def s13_unsourced():
    sym = os.path.join(ROOT, "config", "symbol_addrs.txt")
    if not os.path.exists(sym):
        return []
    sourced = set()
    for line in read(os.path.join(ROOT, "config", "renames.tsv")).splitlines():
        cols = line.split("\t")
        if not line.startswith("#") and len(cols) >= 2:
            sourced.add(cols[1].strip())
    for f in ("alchemy_names.txt", "sdk_names.txt", "vu1_symbols.txt"):
        p = os.path.join(ROOT, "config", f)
        if os.path.exists(p):
            sourced |= {r[0] for r in symbol_rows(read(p))}
    words = set()
    for lib, parts in LIBRARIES.items():
        for part in parts:
            p = os.path.join(ROOT, part)
            paths = [os.path.join(d, x) for d, _, fs in os.walk(p) for x in fs] if os.path.isdir(p) else [p]
            for q in paths:
                if os.path.exists(q):
                    words |= set(re.findall(r"[A-Za-z_]\w*", read(q)))
    # A section of symbol_addrs.txt whose heading comment names the binary's own source
    # (the SDK's and runtime's names, the class metadata) sources its rows.
    own = re.compile(r"names? from|Sony SDK|newlib|Metrowerks|crt0|zlib|libpng|alchemy_names|metadata")
    section_ok, prev_comment, ok_lines = False, False, set()
    for ln, line in enumerate(read(sym).splitlines(), 1):
        is_comment = line.lstrip().startswith("//")
        if is_comment and not prev_comment:
            section_ok = own.search(line) is not None
        elif is_comment and own.search(line):
            section_ok = True
        prev_comment = is_comment
        if not is_comment and section_ok:
            ok_lines.add(ln)
    out = []
    for name, addr, ln, rest in symbol_rows(read(sym)):
        if RE_PLACEHOLDER.fullmatch(name) or name in sourced or name in words or ln in ok_lines:
            continue
        if re.search(r"__(?:[0-9]|F|vt|ct|dt|as|eq|ne|pl|mi|ml|dv|nw|dl|rf|cl|vc)", name) or name.startswith(("_Meta__", "__")):
            continue  # a CodeWarrior mangled name or a compiler symbol: the binary's own
        out.append((name, ln))
    return out


def s16_hits():
    out = []
    for lib, parts in LIBRARIES.items():
        up = os.path.join(ROOT, parts[0], "UPSTREAM")
        if not os.path.exists(up):
            out.append(("COUNT", "S16", parts[0], 0, lib, "no UPSTREAM file: " + FIXES["S16"]))
            continue
        for line in read(up).splitlines():
            m = re.match(r"^\s*(?:sha256|sha1)?\s*([0-9a-f]{40,64})\s+(\S+)", line)
            if not m:
                continue
            p = os.path.join(ROOT, parts[0], m.group(2))
            if not os.path.exists(p):
                continue
            h = (hashlib.sha256 if len(m.group(1)) == 64 else hashlib.sha1)(open(p, "rb").read()).hexdigest()
            if h != m.group(1) and m.group(2) not in read(up).split("Local changes", 1)[-1]:
                out.append(("REFUSE", "S16", parts[0] + m.group(2), 0, m.group(2),
                            "differs from its UPSTREAM checksum and is not a listed local change"))
    return out


# ---------------------------------------------------------------- diff mode


def rule_key(kv):
    return int(kv[0][1:])


def git(*args):
    return subprocess.run(["git", "-C", ROOT] + list(args), capture_output=True, text=True,
                          encoding="utf-8", errors="replace", check=True).stdout


def added_lines(base, old=None):
    """(merge base, {file: the line numbers the branch adds or changes}). With `old` (a dict),
    also fills old[(file, line)] with the old versions of each changed line: the removed line
    at the same place when its hunk removes as many lines as it adds, else all the hunk's
    removed lines. An added line identical to a line the diff removes from another place is a
    move (a doc split in two) and is not judged as new."""
    mb = git("merge-base", base, "HEAD").strip()
    out = {}
    removed, added = set(), []
    cur = None
    hunk = None  # [new start, removed count, added count, removed lines, added so far]
    for line in git("diff", "-U0", "--no-color", "--no-renames", mb, "--").splitlines():
        if line.startswith("diff --git "):
            cur = hunk = None
        elif line.startswith("+++ ") and hunk is None:
            cur = line[6:] if line.startswith("+++ b/") else None
        elif line.startswith("@@") and cur:
            m = re.match(r"@@ -\d+(?:,(\d+))? \+(\d+)(?:,(\d+))? @@", line)
            start, count = int(m.group(2)), int(m.group(3) or "1")
            out.setdefault(cur, set()).update(range(start, start + count))
            hunk = [start, int(m.group(1) or "1"), count, [], 0]
        elif hunk is not None and cur and line.startswith("-"):
            hunk[3].append(line[1:])
            removed.add(line[1:])
        elif hunk is not None and cur and line.startswith("+") and hunk[4] < hunk[2]:
            i = hunk[4]
            hunk[4] += 1
            added.append((cur, hunk[0] + i, line[1:]))
            if old is not None and hunk[3]:
                old[(cur, hunk[0] + i)] = [hunk[3][i]] if hunk[1] == hunk[2] else hunk[3]
    for f, ln, text in added:
        if text.strip() and text in removed:
            out[f].discard(ln)
    for f in git("ls-files", "--others", "--exclude-standard", "--", "src", "include", "docs").splitlines():
        p = os.path.join(ROOT, f)
        out[f] = set(range(1, read(p).count("\n") + 2))
    return mb, out


# ---------------------------------------------------------------- selftest

# Lines from this repository (the file named after each), and ordinary text that must pass.
SELFTEST = [
    # (expected verdict and rule or None, kind, text)
    ("REFUSE S4", "c", 'asm("sync");'),                                                  # alchemy_241750.c
    ("REFUSE S4", "c", 'extern "C" asm void func_002468E0(void)'),                       # alchemy_246400.c
    ("REFUSE S4", "c", 'asm("sd $sp, 0(%0)\\n\\taddu $sp, %1, $zero" : : "r"(&g_traversal_saved_sp), "r"(0x70003FE0));'),
    (None, "c", "/* ftell: the current place (asm; one media call for a binary file). */"),  # 1169E0
    ("REFUSE S5", "c", "extern volatile int D_0047EC40;"),                               # alchemy_241750.c
    ("REFUSE S5", "c", "    int volatile count = 0;"),
    (None, "c", "    *(volatile unsigned int*)0x10000020 = *(unsigned int*)&comp;"),     # alchemy_25BE10.c
    ("REFUSE S5", "c", "#pragma optimization_level 1"),
    ("REFUSE S5", "c", 'register int x asm("$16") = 0;'),
    ("REFUSE S5", "c", "static __attribute__((noinline)) void helper(void) {}"),
    ("REFUSE S6", "c", "    if (count == 0) {}"),
    ("REFUSE S6", "c", "    if (flags & 1) ;"),
    ("REFUSE S6", "c", "    } else {}"),
    ("REFUSE S6", "c", "    size = size;"),
    ("REFUSE S6", "c", "    self->_count = self->_count;"),
    (None, "c", "    if (n == n2) { return; }"),
    (None, "c", "    a = b = c;"),
    (None, "c", "    size == size;"),
    (None, "c", "igRef<igStringObj>::~igRef() {}"),
    ("REFUSE S9", "c", "void func_0015A6F8(void* arg0, s32 arg1) {"),
    ("REFUSE S9", "c", "    s32 temp_r3 = var_r31->unk4;"),
    ("REFUSE S9", "c", "    s32 sp10;"),
    ("REFUSE S9", "c", "    ? temp_v0;"),
    ("REFUSE S9", "c", "    M2C_ERROR(/* unknown instruction */);"),
    ("REFUSE S9", "c", "    undefined4 uVar1 = param_1;"),
    (None, "c", "    int local_face = vtx0 + spare + args;"),
    (None, "c", "    x = cond ? a : b;"),
    ("COUNT S9", "c", "    func_003B9EB0(D_0047EC48);"),
    ("COUNT S9", "c", "void script_op_4594B0_21(void) {"),
    ("COUNT S9", "c", "    /* 0x48 */ s32 unk48;"),
    ("COUNT S9", "c", "    u8 unk_10[4];"),
    (None, "c", "    s32 unknown;"),
    ("COUNT S10", "c", "            int count = *(int*)((char*)array + 0xC);"),          # alchemy_1DDC30.c
    ("COUNT S10", "c", "*(s32 *)&color = *(s32 *)((char *)g_scene->cursor + i * 4 + 0x90);"),  # game_2FC0B0.c
    (None, "c", "    int count = array->_count;"),
    ("REFUSE S14", "c", "/* (261EF0) polls it, so it is volatile (sig28). */"),          # ps2layer.h
    ("REFUSE S14", "c", "/* the order alch281 found */"),                                 # only inline
    ("REFUSE S14", "doc", "rename16 named it from the string"),
    ("REFUSE S14", "c", "/* written up in the ps2layer notes */"),
    (None, "c", "/* declared in ps2layer.h; the semaphore in igref2.c is not */"),
    ("REFUSE S14", "c", "/* Written by Claude from the m2c draft. */"),
    ("REFUSE S14", "c", "/* see F:/Projects/DC/reports/recon.md */"),
    ("REFUSE S14", "c", "/* from C:\\Users\\someone\\notes */"),
    ("REFUSE S14", "c", "/* ask someone@example.com */"),
    ("REFUSE S14", "c", "/* the permuter found this order */"),
    (None, "c", "/* a magnum opus of a loop; the opus number is in a0 */"),
    (None, "c", "/* the sig table and the alch value; game state at 0x10 */"),
    (None, "c", "/* reads D: the drive letter is not a path */"),
    (None, "c", "/* IDAT chunk: idata pointer */"),
    (None, "doc", "- (alch26, 2026-11-08): accepted: `*(volatile int*)0x10000800` for a hardware register."),
    (None, "doc", "| sig28 | 2026-11-09 | the semaphore id |"),
    (None, "doc", "log: cdraft23"),
    (None, "doc", "## alch26 (2026-11-08)"),
    (None, "doc", "Matched the flip handler (alch91, alch92)."),
    ("REFUSE S14", "doc", "accepted under the alch80 ruling for the thread state"),
    (None, "doc", "covered by ruling alch80 (the thread state)"),
    (None, "doc", "the rulings alch91 and alch92 apply; ruling `sig28`"),
    (None, "doc", "- (alch80, 2026-12-01; S7; version 2): accepted: the shift pair."),
    ("REFUSE S14", "doc", "the pair (alch80, 2026-12-01; S7) as alch91 wrote it"),
    ("REFUSE S14", "doc", "ruling alch80 holds; alch91 tried the order"),
    ("REFUSE S14", "doc", "builds go in F:/dcw/review"),
    (None, "doc", "m2c drafts live in build/tools-shared/m2c/."),
    (None, "doc", "- `Type@unit.field` (or `Type.field@unit`) is that unit's own view only."),  # building.md
    ("REFUSE S14", "doc", "Ask Opus about it."),
    (None, "readme", "This project is AI-assisted: AI agents (Anthropic's Claude) write the C and the tools"),
    (None, "log", "- (alch26) matched the flip handler; alch80 tried the order"),
]


def selftest():
    lanes = {"alch26", "alch80", "alch91", "alch92", "sig28", "cdraft23", "ps2layer"}
    bad = 0
    for want, kind, text in SELFTEST:
        lint = Lint(lanes=lanes, exceptions=[])
        if kind == "c":
            code, comm = split_c(text)
            lint.c_line("src/x.c", 1, code[0], comm[0], text)
        else:
            lint.comment("docs/x.md", 1, text, source=False, log=kind == "log", credits=kind == "readme")
        got = {"%s %s" % (h[0], h[1]) for h in lint.hits}
        ok = (want in got) if want else not got
        if not ok:
            bad += 1
            print("FAIL: %r: want %s, got %s" % (text, want or "nothing", sorted(got) or "nothing"))
    # Exceptions: a listed line is not reported.
    lint = Lint(lanes=set(), exceptions=[("S4", "src/x.c", 'asm("sync")', None)])
    lint.c_line("src/x.c", 1, 'asm("sync");', "", 'asm("sync");')
    if lint.hits:
        bad += 1
        print("FAIL: exception not applied")
    # Whole files: an empty block over two lines, an empty function (allowed), S11's duplicate
    # type and local prototype of a header's function (inside extern "C" { }).
    lint = Lint(lanes=set(), exceptions=[])
    lint.c_file("include/game/x.h", text="typedef struct AngleTable { s16 a; } AngleTable;\n"
                "void ai_reset(void);\n")
    lint.c_file("src/game/a.c", text="struct AngleTable {\n    s16 a;\n};\nextern \"C\" {\n"
                "void ai_reset(void);\n}\nvoid f(void) {\n}\nvoid g(int n) {\n    if (n) {\n"
                "        /* nothing */\n    }\n    while (n--) {\n        n++;\n    }\n}\n"
                "void h(void) {\n    while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {\n    }\n}\n")
    dup_types, local, _, _ = lint.s11()
    got = sorted((h[1], h[3]) for h in lint.hits)
    if got != [("S11", 1), ("S11", 5), ("S6", 10)] or (dup_types, local) != (1, 1):
        bad += 1
        print("FAIL: whole-file cases %s, types %d, local prototypes %d" % (got, dup_types, local))
    # S12: two names at one address, one name at two.
    v = s12_violations("a = 0x100; // type:func\nb = 0x100; // type:func\nc = 0x200;\nc = 0x204;\n", "")
    if set(v) != {("addr", 0x100), ("name", "c")}:
        bad += 1
        print("FAIL: S12 %s" % sorted(v))
    # --diff: a changed line is refused only for what its old version did not have.
    diff_cases = [
        # (file, old versions, new line, expected hits as (rule, lane or None))
        ("docs/x.md", ["| `f` | colour (sig28) | alch80 tried |"],
         "| `f` | kind: colour; equivalence: static (sig28) | alch80 tried |", []),
        ("docs/x.md", ["alch80 tried the order"], "alch80 and alch91 tried the order", [("S14", "alch91")]),
        ("src/x.c", ["void f(void* arg0) { /* alch80 */"], "void f(void* arg0) { /* hand */", []),
        ("src/x.c", ["    /* hand: alch80 */"], "    /* hand: alch91 */", [("S14", "alch91")]),
        ("src/x.c", ["int x; /* sig28 */"], "void f(void* arg0) { /* sig28 */", [("S9", None)]),
        # a parameter's type changes on a line that already had arg4 and arg2 (game_2AB7A0.c)
        ("src/x.c", ["void f(s32 arg4, s32 arg2) {"], "void f(Actor* arg4, s32 arg2) {", []),
        ("src/x.c", ["void f(s32 arg4) {"], "void f(s32 arg4, s32 arg5) {", [("S9", None)]),
    ]
    for f, olds, new, want in diff_cases:
        lint = Lint(lanes=lanes, exceptions=[])
        lint.old = {(f, 1): olds}
        if f.endswith(".c"):
            code, comm = split_c(new)
            lint.c_line(f, 1, code[0], comm[0], new)
        else:
            lint.comment(f, 1, new, source=False)
        got = sorted((h[1], re.search(r"lane ID (\S+):", h[5]).group(1) if "lane ID" in h[5] else None)
                     for h in lint.hits if h[0] == "REFUSE")
        if got != sorted(want):
            bad += 1
            print("FAIL: --diff %r after %r: want %s, got %s" % (new, olds, want, got))
    # --diff: a new handbook bullet needs its confidence tag; a changed one whose old version had
    # none, other files, and a whole-tree run (old facts carry none) are not refused.
    hb_cases = [
        # (file, old versions, line, --diff, refused)
        ("docs/game-engine.md", [], "- `script_run` steps one thread (0x2C0F10).", True, True),
        ("docs/game-engine.md", [], "- `script_run` steps one thread (0x2C0F10). [likely]", True, False),
        ("docs/game-engine.md", [], "- `script_run` steps one thread. [likely: its body]", True, False),
        ("docs/game-engine.md", [], "- the likely owner [guessed from the name]", True, True),
        ("docs/game-engine.md", [], "  * a sub-fact read from the matched body [confirmed]", True, False),
        ("docs/game-engine.md", [], "  * a sub-fact with no tag", True, True),
        ("docs/game-engine.md", [], "| 0x10 | `flags` | a table row |", True, False),
        ("docs/game-engine.md", ["- `script_run` steps a thread."], "- `script_run` steps one thread.", True, False),
        ("docs/game-engine.md", [], "- `script_run` steps one thread.", False, False),
        ("docs/toolchain.md", [], "- 2.3 pads short loops.", True, False),
    ]
    for f, olds, line, diff, want in hb_cases:
        lint = Lint(lanes=set(), exceptions=[])
        lint.handbook_tags = diff
        if olds:
            lint.old = {(f, 1): olds}
        lint.comment(f, 1, line, source=False)
        if any(h[1] == "S14" for h in lint.hits) != want:
            bad += 1
            print("FAIL: handbook tag %r (--diff %s): want %s" % (line, diff, "REFUSE" if want else "nothing"))
    # Generated docs are out of S14's scope.
    if [f for f in ("docs/renamed-symbols.md", "docs/units/game_2A7270.md", "docs/open-work.md")
            if not generated_doc(f)] or generated_doc("docs/hard-functions.md"):
        bad += 1
        print("FAIL: generated docs")
    n = len(SELFTEST) + 4 + len(diff_cases) + len(hb_cases)
    print("SELFTEST %s: %d of %d cases" % ("OK" if not bad else "FAILED", n - bad, n))
    return 1 if bad else 0


# ---------------------------------------------------------------- main


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--files", nargs="+", help="scan only these files (repository paths)")
    ap.add_argument("--diff", metavar="BASE", help="only lines added since the merge base with BASE")
    ap.add_argument("--count", action="store_true", help="print the debt counts as JSON")
    ap.add_argument("--no-detail", action="store_true", help="print only the summary line")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args()
    if a.selftest:
        return selftest()

    keep = None
    old = {}
    if a.diff:
        mb, keep = added_lines(a.diff, old)
    srcs, docs = source_files(), doc_files()
    if a.files:
        want = {f.replace("\\", "/") for f in a.files}
        srcs = [f for f in srcs if f in want]
        docs = [f for f in docs if f in want]
    lint = Lint()
    lint.old = old
    lint.handbook_tags = bool(a.diff)
    for f in srcs:
        if keep is None or f in keep:
            lint.c_file(f, None if keep is None else keep.get(f, set()))
    for f in docs:
        if keep is None or f in keep:
            lint.doc_file(f, None if keep is None else keep[f])

    sym_path = os.path.join(ROOT, "config", "symbol_addrs.txt")
    map_path = os.path.join(ROOT, "build", "main.map")
    sym_text = read(sym_path) if os.path.exists(sym_path) else ""
    s12 = s12_violations(sym_text, read(map_path) if os.path.exists(map_path) and not a.diff else "")
    if a.diff:
        try:
            old = s12_violations(git("show", "%s:config/symbol_addrs.txt" % mb), "")
        except subprocess.CalledProcessError:
            old = {}
        s12 = {k: v for k, v in s12.items() if k not in old}
    for k, (f, ln, what) in sorted(s12.items(), key=lambda kv: (kv[1][0], kv[1][1])):
        lint.hit("REFUSE", "S12", f, ln, k[1] if k[0] == "name" else "0x%X" % k[1], what + ": " + FIXES["S12"])

    counts = {}
    if not a.diff and not a.files:
        dup_types, local_protos, unit_protos, dup_protos = lint.s11()
        unsourced = s13_unsourced()
        for name, ln in unsourced:
            lint.hit("COUNT", "S13", "config/symbol_addrs.txt", ln, name, FIXES["S13"])
        lint.hits += s16_hits()
        counts = {"duplicate_types": dup_types, "local_prototypes_of_header_functions": local_protos,
                  "unit_prototypes": unit_protos, "prototypes_in_several_units": dup_protos,
                  "names_without_source": len(unsourced)}

    refuse, count = {}, {}
    for v, rule, f, ln, text, what in lint.hits:
        d = refuse if v == "REFUSE" else count
        d[rule] = d.get(rule, 0) + 1
    if a.count:
        out = {"refuse": dict(sorted(refuse.items(), key=rule_key)), "count_hits": dict(sorted(count.items(), key=rule_key)),
               "placeholder_names": len(lint.placeholders), "unk_fields": lint.unk_fields,
               "offset_accesses": count.get("S10", 0),
               "comment_hits": refuse.get("S14", 0),
               "libraries_without_upstream": sum(1 for h in lint.hits if h[1] == "S16" and h[0] == "COUNT")}
        out.update(counts)
        print(json.dumps(out, indent=1))
    elif not a.no_detail:
        for v, rule, f, ln, text, what in lint.hits:
            print("%s %s %s:%d: %s -- %s" % (v, rule, f, ln, text, what))
    if not a.count:
        if not a.diff and not a.files:
            for e in lint.exc:
                if e not in lint.used:
                    print("NOTE %s: exception for %s matches nothing: %s" % (e[0], e[1], e[2]))
            print("NOTE S15: no .clang-format in the repository yet; format and warning checks skipped")
        scope = "lines added since %s" % mb[:8] if a.diff else ("%d files" % (len(srcs) + len(docs)))
        print("STANDARDS: REFUSE %d, COUNT %d (%s; %s)" % (
            sum(refuse.values()), sum(count.values()), scope,
            ", ".join("%s %d" % kv for kv in sorted(refuse.items(), key=rule_key)) or "nothing refused"))
    return 1 if refuse else 0


if __name__ == "__main__":
    sys.exit(main())
