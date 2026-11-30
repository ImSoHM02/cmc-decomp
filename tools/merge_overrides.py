#!/usr/bin/env python3
"""Copy the virtual declarations of tools/alchemy_meta.py's generated headers into the kept
(hand-marked) headers that the generator does not overwrite.

    python tools/merge_overrides.py [--dry] [--mark TEXT]

Run it after a plain `python tools/alchemy_meta.py`, which writes the generated versions of
the kept headers to build/alchemy_meta/include/alchemy/ (docs/building.md "Alchemy headers").
For each class in a kept header include/alchemy/X.h and its generated version
build/alchemy_meta/include/alchemy/X.h:
- a generated override whose slot the kept class does not declare is inserted (after the kept
  declaration of the nearest lower slot, else after IG_DECLARE_META or `public:`);
- a kept placeholder (`void vfuncXX()` with its "placeholder" comment) or a kept generator
  override (`override; signature from ...`) whose generated line has a known signature is
  replaced by the generated line.
Each line it writes ends with `/* hand: TEXT */` (--mark, default toolsfix6, the change that
wrote the script), so the generator keeps it as a hand edit. A kept declaration whose known
signature differs from the generated one is left alone and printed as CONFLICT; a new slot
that is not an override, or a class only one of the files has, is printed as OTHER. Nothing
else in a header changes. --dry prints the counts without writing. Rerun the generator
afterwards; a second --dry pass should insert 0."""
import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import alchemy_meta as am  # noqa: E402

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument("--dry", action="store_true", help="count, write nothing")
ap.add_argument("--mark", default="toolsfix6", help="text of the hand mark on the lines written")
args = ap.parse_args()

INC = ROOT / "include" / "alchemy"
SIDE = ROOT / "build" / "alchemy_meta" / "include" / "alchemy"
MARK = f" /* hand: {args.mark} */"
dry = args.dry


def decls(body):
    """slot -> (line index, sig dict) for the virtual declarations of a class body."""
    out = {}
    for i, line in enumerate(body):
        p = am.parse_virtual(line)
        if p:
            out[p[0]] = (i, p[1])
    return out


def key(s):
    return (s["ret"], s["name"], s["params"], s["pure"])


inserted = replaced = 0
conflicts, others = [], []
for side in sorted(SIDE.glob("*.h")):
    kept = INC / side.name
    text = kept.read_text(encoding="utf-8")
    gen = {m.group(1): m.group(2) for m in am.CLASS_BODY.finditer(side.read_text(encoding="utf-8"))}
    changed = False
    for m in reversed(list(am.CLASS_BODY.finditer(text))):   # last first: edits keep earlier offsets
        cls = m.group(1)
        if cls not in gen:
            others.append(f"{side.name}: class {cls} not generated")
            continue
        body = m.group(2).split("\n")
        glines = gen[cls].split("\n")
        g, k = decls(glines), decls(body)
        new = list(body)
        adds = {}                          # after line index -> lines
        for slot, (gi, gs) in sorted(g.items()):
            line = glines[gi].rstrip() + MARK
            if slot in k:
                ki, ks = k[slot]
                if key(ks) == key(gs):
                    continue
                if (ks["placeholder"] or am.OVERRIDE in body[ki]) and not gs["placeholder"]:
                    new[ki] = line
                    replaced += 1
                elif not gs["placeholder"] or not ks["placeholder"]:
                    if gs["placeholder"]:
                        continue           # the kept header knows more
                    conflicts.append(f"{side.name}: {cls} 0x{slot:02X} kept "
                                     f"{ks['ret']} {ks['name']}({ks['params']}), generated "
                                     f"{gs['ret']} {gs['name']}({gs['params']})")
                continue
            if gs["placeholder"] or "override" not in glines[gi]:
                others.append(f"{side.name}: {cls} 0x{slot:02X} not in the kept header: "
                              f"{glines[gi].strip()}")
                continue
            lower = [ki for s, (ki, _) in k.items() if s < slot]
            if lower:
                at = max(lower)
            else:
                at = next((i for i, l in enumerate(body) if "IG_DECLARE_META(" in l),
                          next(i for i, l in enumerate(body) if l.strip() == "public:"))
            adds.setdefault(at, []).append(line)
            inserted += 1
        if new != body or adds:
            out = []
            for i, l in enumerate(new):
                out.append(l)
                out += adds.get(i, [])
            nb = "\n".join(out)
            text = text[:m.start(2)] + nb + text[m.end(2):]
            changed = True
    if changed and not dry:
        kept.write_text(text, encoding="utf-8", newline="\n")
print(f"inserted {inserted}, replaced {replaced}, conflicts {len(conflicts)}, other {len(others)}")
for c in conflicts:
    print("CONFLICT", c)
for o in others:
    print("OTHER", o)
