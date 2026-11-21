"""Apply a pure rename to the split's output in place, instead of splitting again (lane tools6).

    python tools/split_rename.py OLD.json NEW.json [--dry-run]    (the venv's Python)

OLD.json and NEW.json are tools/split_key.py --dump states: OLD the inputs of the split that
wrote asm/ (build/split.inputs.json), NEW the current ones. configure.py calls this when the
split key changed. Exit 0: the change was only symbol names, and asm/ and the split's
undefined_*_auto.txt now read as a new split would write them. Exit 3: anything else (the
reason is printed); asm/ is left alone and configure.py splits.

A pure rename:
- every input but config/symbol_addrs.txt has the same bytes, and splat is the same version;
- config/symbol_addrs.txt has the same symbol lines in the same order, each with the same
  address and the same text after the `;` (attributes), in the same order; only names differ.
  Lines added among them (anywhere since tools9, at the end before) are allowed when each gives
  a name to an address that had no line and a splat name: `NAME = 0xA;
  // type:func` where config/functions_seed.txt has `0xA` as `// type:func` (splat's name was
  func_A), or `NAME = 0xA;` with no attributes for D_A at an address no symbol file names.
  Full-line comments are ignored (splat ignores them). A removed line is allowed as the
  reverse of an added function line (tools7: a rename of a seeded func_A undone): `NAME =
  0xA; // type:func` with 0xA in the seed, NAME going back to func_A; or as a data line
  undone (tools8): `NAME = 0xA;` or `NAME = 0xA; // size:N` at an address no symbol file
  names and no sized line covers, NAME going back to D_A when the asm shows splat labels A
  without it (removed_data_check: a code reference to NAME itself, none with an addend, not a
  jump table, and for a sized line a label at A+N that stays). A typed line falls back (its
  type sets how splat prints the data);
- per src/ file, the defined functions, INCLUDE_ASM and INCLUDE_RODATA calls are the old ones
  with the old names replaced by the new;
- no new name is a name the old asm already uses, an old name has one line, and a name keeps
  its kind: quoted in asm (spimdisasm quotes `@<\\-+` and spaces) or not, a file name of its
  own or an address file name (tools/split.py: `<>:"/\\|?*` or longer than 253 bytes).

In place: each asm/ file is tokenized (`"quoted"` or `[A-Za-z_$][\\w$]*`, as names cannot hold
`.`) and old names are replaced as whole tokens; asm/nonmatchings and asm/matchings files
named after an old name are renamed; in config/undefined_*_auto.txt the name before ` = ` is
replaced (a removed function line's `func_A = 0xA;` leaves undefined_funcs_auto.txt), and in
linker/main.ld the name of a `NAME = .;` line (tools/split.py's `defined:True` symbols). Unchanged
files are not written (their mtimes stay, as after configure.py's split).
"""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:] = [p for p in sys.path if Path(p or ".").resolve() != ROOT / "tools"]
from splat.util.symbols import ILLEGAL_FILENAME_CHARS  # noqa: E402

SYMBOLS = "config/symbol_addrs.txt"
SEED = ROOT / "config" / "functions_seed.txt"
UNDEFINED = [ROOT / "config" / "undefined_funcs_auto.txt", ROOT / "config" / "undefined_syms_auto.txt"]
LINE = re.compile(r"^(\S+)\s*=\s*0x([0-9A-Fa-f]+);(.*)$")
TOKEN = re.compile(rb'"[^"\n]*"|(?<![\w$.])[A-Za-z_$][\w$]*')
FUNC_ATTR = "// type:func"
ADDED_DATA = set()  # D_ names given a new line: splat must have made a symbol there (a dlabel)
ADDED_FUNC = set()  # addresses of func_ names given a new line (undefined_funcs_auto.txt keeps func_A)
NEW_NAMES = set()  # the names of the new symbol lines
REMOVED_DATA = {}  # name of a removed data line -> (address, declared size or None); apply() checks splat's label
TEXT = (0x100000, 0x3D8748)  # the code addresses a jump table's words hold
LD_ASSIGN = re.compile(r"(?m)^(\s+)([A-Za-z_$][\w$]*)( = \.;)$")
DATA_LINE = re.compile(rb"^\s*/\* [0-9A-F]+ ([0-9A-F]{8})(?: [0-9A-F]+)? \*/")


def removed_data_check(files, sym_names):
    """tools8: NotRename unless, for each removed data line NAME at A, splat without the line
    would still label A, as D_A, and print the rest the same. The asm (written with the line)
    must have one `dlabel NAME`, a code reference `%hi(NAME)`, `%lo(NAME)` or `%gp_rel(NAME)`
    (so the text analysis makes a symbol at A again; spimdisasm names it D_A), no reference
    with an addend (`NAME + 0x4`: the line's size kept it on NAME, without it A+4 gets a label
    of its own), and no `.L` label in its data (a jump table would be jtbl_A). A sized line
    made spimdisasm start a pad symbol at A+size when nothing else did: the label after NAME
    must start at A+size and be a symbol line's name or be referenced in the asm, so it stays."""
    if not REMOVED_DATA:
        return
    want = {n.encode(): v for n, v in REMOVED_DATA.items()}
    alt = b"|".join(re.escape(n) for n in want)
    ref = re.compile(rb"%(?:hi|lo|gp_rel)\(\s*(" + alt + rb")\s*\)")
    add = re.compile(rb"(?<![\w$.])(" + alt + rb")\s*[-+]")
    dlabels, refs, addend, after = {n: 0 for n in want}, set(), set(), {}
    for f in files:
        data = f.read_bytes()
        if not any(n in data for n in want):
            continue
        refs |= {m.group(1) for m in ref.finditer(data)}
        addend |= {m.group(1) for m in add.finditer(data)}
        lines = data.split(b"\n")
        for i, line in enumerate(lines):
            if not (line.startswith(b"dlabel ") and line[7:].strip() in want):
                continue
            name = line[7:].strip()
            dlabels[name] += 1
            j, words = i + 1, []
            while j < len(lines) and not lines[j].startswith((b"dlabel ", b"glabel ")):
                w = re.search(rb"\.word (\.L|0x[0-9A-Fa-f]+|\S+)", lines[j])
                if w:
                    words.append(w.group(1))
                j += 1
            # a jump table (`.L` labels, or code addresses only: this split prints them raw)
            # is jtbl_A to splat, not D_A
            if words and all(x == b".L" or x.startswith(b"0x") and TEXT[0] <= int(x, 16) < TEXT[1]
                             for x in words):
                raise NotRename(f"removed data line {name.decode()}: may be a jump table")
            k = next((x for x in lines[j + 1:j + 3] if DATA_LINE.match(x)), None) if j < len(lines) else None
            after[name] = (lines[j].split()[1], int(DATA_LINE.match(k).group(1), 16)) if k else None
    keep = {}                       # labels after sized lines -> referenced outside their own lines
    for name, (addr, size) in want.items():
        what = f"removed data line {name.decode()}"
        if dlabels[name] != 1:
            raise NotRename(f"{what}: {dlabels[name]} dlabels")
        if name not in refs:
            raise NotRename(f"{what}: no code reference, splat may not label 0x{addr:X}")
        if name in addend:
            raise NotRename(f"{what}: a reference with an addend")
        if size is not None:
            if not after.get(name) or after[name][1] != addr + size:
                raise NotRename(f"{what}: no label at the end of its size")
            if after[name][0].decode() not in sym_names:
                keep[after[name][0]] = False
    for nxt in keep:
        word = re.compile(rb"(?<![\w$])" + re.escape(nxt) + rb"(?![\w$])")
        for f in files:
            data = f.read_bytes()
            if nxt in data and any(word.search(x) and not x.startswith((b"dlabel ", b"enddlabel ", b".size "))
                                   for x in data.split(b"\n")):
                keep[nxt] = True
                break
        if not keep[nxt]:
            raise NotRename(f"the label {nxt.decode()} after a removed sized line may be its pad")
REMOVED_FUNC = set()  # addresses whose named func line was removed (its func_A line leaves undefined_funcs_auto.txt)


class NotRename(Exception):
    pass


def sym_lines(text):
    out = []
    for raw in text.splitlines():
        line = raw.strip()
        if not line or line.startswith("//"):
            continue
        m = LINE.match(line)
        if not m:
            raise NotRename(f"symbol line not understood: {line[:80]}")
        out.append((m.group(1), int(m.group(2), 16), m.group(3).strip()))
    return out


def seed_funcs():
    """Addresses config/functions_seed.txt gives as functions."""
    out = set()
    for name, addr, rest in sym_lines(SEED.read_text(encoding="utf-8")):
        if rest.split()[:2] == ["//", "type:func"]:
            out.add(addr)
    return out


def quoted(name):
    return any(c in name for c in "@<\\-+") or any(c.isspace() for c in name)


def own_file(name):
    return len(name) <= 253 and not any(c in ILLEGAL_FILENAME_CHARS for c in name)


def rename_map(old, new):
    """{old name: new name}, or NotRename."""
    if old["splat"] != new["splat"]:
        raise NotRename("splat version changed")
    for name, sha in new["files"].items():
        if name != SYMBOLS and old["files"].get(name) != sha:
            raise NotRename(f"{name} changed")
    if set(old["files"]) != set(new["files"]):
        raise NotRename("the split's input list changed")
    o, n = sym_lines(old["symbols"]), sym_lines(new["symbols"])
    names = {}
    # tools7: a line removed (a rename of a splat name undone) gives its address the splat
    # name back, under the same conditions an added line has to meet the other way
    naddr = {a for _, a, _ in n}
    gone = [x for x in o if x[1] not in naddr]
    if gone:
        seeded = seed_funcs()
        for on, oa, orest in gone:
            if orest == FUNC_ATTR and oa in seeded:
                names[on] = f"func_{oa:08X}"
                REMOVED_FUNC.add(oa)
                continue
            # tools8: a data line, `NAME = 0xA;` or `NAME = 0xA; // size:0xN`, goes back to
            # splat's D_A when removed_data_check() finds splat labels A that way without it
            size = re.fullmatch(r"(?://\s*size:(0x[0-9A-Fa-f]+|\d+))?", orest)
            if not size:
                raise NotRename(f"symbol line removed: {on} (its attributes set how splat prints the data)")
            vu1 = ROOT / "config" / "vu1_symbols.txt"
            if oa in seeded or vu1.exists() and oa in {a for _, a, _ in sym_lines(vu1.read_text(encoding="utf-8"))}:
                raise NotRename(f"symbol line removed: {on} (an address another symbol file names)")
            for nn, na, nrest in n:
                s = re.search(r"\bsize:(0x[0-9A-Fa-f]+|\d+)", nrest)
                if s and na < oa < na + int(s.group(1), 0):
                    raise NotRename(f"symbol line removed: {on} (inside {nn}'s size)")
            names[on] = f"D_{oa:08X}"
            REMOVED_DATA[on] = (oa, int(size.group(1), 0) if size.group(1) else None)
        o = [x for x in o if x[1] in naddr]
    if len(n) < len(o):
        raise NotRename("symbol lines removed")
    # tools9: an added line can sit anywhere, not only after the old lines: the lines at old
    # addresses must be the old ones in their order, and the rest are the added ones
    oaddr = {a for _, a, _ in o}
    kept = [x for x in n if x[1] in oaddr]
    added = [x for x in n if x[1] not in oaddr]
    if len(kept) != len(o):
        raise NotRename("symbol lines removed, or a second line for an address")
    for (on, oa, orest), (nn, na, nrest) in zip(o, kept):
        if oa != na or orest != nrest:
            raise NotRename(f"symbol line changed beyond its name: {nn}")
        if on != nn:
            if "filename:" in orest:
                raise NotRename(f"{on} has a filename: attribute")
            names[on] = nn
    known = {a for _, a, _ in o}
    seeded = None
    vu1 = ROOT / "config" / "vu1_symbols.txt"
    other = {a for _, a, _ in sym_lines(vu1.read_text(encoding="utf-8"))} if vu1.exists() else set()
    for nn, na, nrest in added:
        if na in known or na in REMOVED_FUNC:
            raise NotRename(f"added line for an address with a line: {nn}")
        if nrest == FUNC_ATTR:
            seeded = seed_funcs() if seeded is None else seeded
            if na not in seeded:
                raise NotRename(f"added function {nn} at an address the seed does not have")
            on = f"func_{na:08X}"
            ADDED_FUNC.add(na)
        elif nrest == "":
            if seeded is None:
                seeded = seed_funcs()
            if na in seeded or na in other:
                raise NotRename(f"added data name {nn} at a named address")
            on = f"D_{na:08X}"
            ADDED_DATA.add(on)
        else:
            raise NotRename(f"added line with attributes: {nn}")
        known.add(na)
        names[on] = nn
    olds = [x for x, _, _ in o]
    if len(set(olds)) != len(olds):
        raise NotRename("a name has two symbol lines")
    if len(set(names.values())) != len(names):
        raise NotRename("two old names get one new name")
    for a, b in names.items():
        if quoted(a) != quoted(b):
            raise NotRename(f"{a} -> {b} changes the asm quoting")
        if own_file(a) != own_file(b):
            raise NotRename(f"{a} -> {b} changes the kind of file name")
    NEW_NAMES.update(x for x, _, _ in n)
    return names


def check_src(old, new, names):
    if set(old["src"]) != set(new["src"]):
        raise NotRename("src/ files added or removed")
    word = re.compile(r"[A-Za-z_$][\w$]*")
    # Mangled template names (`__dt__15igRef<7igImage>Fv`) are not one word: whole-name matches.
    other = [(re.compile(r"(?<![\w$])" + re.escape(a) + r"(?![\w$])"), b)
             for a, b in names.items() if not word.fullmatch(a)]

    def move(c):
        for pat, b in other:
            c = pat.sub(lambda m: "\0" + b + "\0", c)  # kept from the word pass below
        parts = c.split("\0")
        return "".join(p if i % 2 else word.sub(lambda m: names.get(m.group(0), m.group(0)), p)
                       for i, p in enumerate(parts))

    # splat uses the defined functions only as names to mark symbols defined (symbols.py,
    # to_mark_as_defined): a C++ source name (`igFoo::bar`, `*name` from a pointer return,
    # `~igFoo`) equals no symbol name, so such entries are left out on both sides.
    def named(sets):
        return [[c for c in sets[0] if not any(ch in c for ch in ":*&~() ")], *sets[1:]]

    for path, osets in old["src"].items():
        moved = []
        for calls in named(osets):  # defined functions, INCLUDE_ASM calls, INCLUDE_RODATA calls
            moved.append(sorted({move(c) for c in calls}))
        if moved != [sorted(set(s)) for s in named(new["src"][path])]:
            raise NotRename(f"{path}: functions or INCLUDE_ASM/INCLUDE_RODATA lines changed beyond names")


def apply(names, dry):
    tok = {}
    for a, b in names.items():
        if quoted(a):
            tok[f'"{a}"'.encode()] = f'"{b}"'.encode()
        else:
            tok[a.encode()] = b.encode()
    news = set(tok.values()) - set(tok)
    files = [f for f in (ROOT / "asm").rglob("*") if f.is_file()]
    writes, moves = [], []
    labels = set(ADDED_DATA)
    fnames = {a + ".s": b + ".s" for a, b in names.items() if own_file(a)}
    for f in files:
        data = f.read_bytes()
        found = set(TOKEN.findall(data))
        if found & news:
            raise NotRename(f"a new name is already in {f.relative_to(ROOT).as_posix()}")
        for name in [x for x in labels if x.encode() in found]:
            if b"dlabel " + name.encode() + b"\n" in data:
                labels.discard(name)
        if found & tok.keys():
            writes.append((f, TOKEN.sub(lambda m: tok.get(m.group(0), m.group(0)), data)))
        rel = f.relative_to(ROOT / "asm").parts
        if rel[0] in ("nonmatchings", "matchings") and f.name in fnames:
            dest = f.with_name(fnames[f.name])
            if dest.exists() and dest.name.lower() != f.name.lower():
                raise NotRename(f"{dest.relative_to(ROOT).as_posix()} exists")
            moves.append((f, dest))
    removed_data_check(files, NEW_NAMES)
    if labels:
        raise NotRename(f"no dlabel for {sorted(labels)[0]} (a new data line would make a symbol)")
    und = []
    for f in UNDEFINED:
        if not f.exists():
            continue
        lines = f.read_bytes().decode("utf-8").splitlines(keepends=True)
        out = []
        gone = {f"func_{a:08X} = 0x{a:X};\n" for a in REMOVED_FUNC} if f.name == "undefined_funcs_auto.txt" else set()
        for line in lines:
            if line in gone:
                continue        # tools7: the seed's func_A was listed only while a line named A
            name, sep, rest = line.partition(" = ")
            keep = name in {f"func_{a:08X}" for a in ADDED_FUNC}  # splat keeps the seed name here
            out.append(names.get(name, name) + sep + rest if sep and not keep else line)
        if f.name == "undefined_funcs_auto.txt" and ADDED_FUNC:
            # A new line at a seeded address leaves the seed's func_A name to splat, which lists
            # it here; the file is in address order.
            have = set(out)
            for a in sorted(ADDED_FUNC):
                line = f"func_{a:08X} = 0x{a:X};\n"
                if line in have:
                    continue
                at = next((i for i, x in enumerate(out) if int(x.split(" = 0x")[1].rstrip(";\n"), 16) > a), len(out))
                out.insert(at, line)
        if out != lines:
            und.append((f, "".join(out)))
    # tools9: tools/split.py assigns a `defined:True` symbol in linker/main.ld (`NAME = .;`)
    ld = ROOT / "linker" / "main.ld"
    if ld.exists():
        text = ld.read_bytes().decode("utf-8")
        new_ld = LD_ASSIGN.sub(lambda m: m.group(1) + names.get(m.group(2), m.group(2)) + m.group(3), text)
        if new_ld != text:
            und.append((ld, new_ld))
    if dry:
        return len(writes), len(moves), len(und)
    for f, data in writes:
        f.write_bytes(data)
    for f, dest in moves:
        f.rename(dest)
    for f, text in und:
        f.write_bytes(text.encode("utf-8"))
    return len(writes), len(moves), len(und)


def main():
    args = [a for a in sys.argv[1:] if a != "--dry-run"]
    old, new = (json.loads(Path(a).read_text(encoding="utf-8")) for a in args[:2])
    try:
        names = rename_map(old, new)
        check_src(old, new, names)
        w, m, u = apply(names, "--dry-run" in sys.argv)
    except NotRename as e:
        print(f"split_rename: not a pure rename ({e})")
        sys.exit(3)
    print(f"split_rename: {len(names)} names renamed in place: {w} asm files rewritten, {m} renamed, {u} undefined_*_auto or linker files")


if __name__ == "__main__":
    main()
