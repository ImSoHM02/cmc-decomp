#!/usr/bin/env python3
"""Check when the game compiler inlines a callee defined after its caller (-inline auto).

    python tools/inline_hold_test.py

2.3 holds back the code of a function that uses a class template member until a later
file-scope declaration ends the hold (docs/toolchain.md 5.6). Under `-inline auto` the held
caller can then inline a callee defined in between. Each case below puts its text between
such a caller and the callee, compiles the file as the objdiff base does (tools/cc.py --base,
game_2B2C00's flags) and checks whether the caller still calls the callee. An INCLUDE_ASM line
is an empty declaration `;` to the compiler, which is why the objdiff base object (guarded
INCLUDE_ASM lines left out) and the linked object can differ (linkcheck1). Writes its files
under build/inline_hold/. Prints one line per case and "inline_hold: N/M passed"."""
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CC = ROOT / "build/tools-shared/mwcps2/2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1-cp/mwccps2.exe"
AS = ROOT / "build/tools-shared/binutils/mips-ps2-decompals-as.exe"
OBJDUMP = ROOT / "build/tools-shared/binutils/mips-ps2-decompals-objdump.exe"
FLAGS = ["-c", "-Iinclude", "-O4,p", "-sdatathreshold", "0", "-lang", "c++",
         "-Cpp_exceptions", "off", "-inline", "auto"]

HEAD = """extern "C" void ext(int *p);
extern "C" void rel(void *p);
template <class T> struct Ref {
    T *p;
    ~Ref() { if (p) rel(p); }
    Ref &operator=(T *q) { if (p) rel(p); p = q; return *this; }
};
struct Node {
    int a;
    Ref<int> r;
};
extern "C" void callee(Node *n);
extern "C" void caller(Node *n, int c) {
    if (c == 0) {
        callee(n);
        return;
    }
    %s
    ext(&n->a);
    callee(n);
}
"""
TAIL = """
extern "C" void callee(Node *n) {
    if (n->a) {
        ext(&n->a);
        n->a = 0;
    }
}
"""
# (name, text between caller and callee, template member used, callee inlined?)
CASES = [
    ("nothing", "", True, True),
    ("no template member", "", False, False),
    ("one ;", ";", True, True),
    ("two ;", ";\n;", True, False),
    ("; proto ;", ';\nextern "C" void zz(int);\n;', True, False),
    ("three ;", ";\n;\n;", True, False),
    ("one prototype", 'extern "C" void zz(int);', True, True),
    ("three prototypes", 'extern "C" void zz(int);\nextern "C" void zy(int);\nextern "C" void zx(int);', True, True),
    ("one function", 'extern "C" void zz(int *p) { *p = 1; }', True, True),
    ("braced extern C", 'extern "C" {\nvoid zz(int);\n}', True, False),
    ("one typedef", "typedef int T1;", True, False),
    ("one data extern", "extern int g1;", True, False),
]


def inlined(path):
    """Whether `caller` in the object has no call to `callee`."""
    out = subprocess.run([str(OBJDUMP), "-dr", "--disassemble=caller", str(path)],
                         capture_output=True, text=True).stdout
    return "R_MIPS_26\tcallee" not in out and "caller" in out


def main():
    if not CC.exists():
        sys.exit(f"inline_hold: no compiler at {CC}")
    work = ROOT / "build" / "inline_hold"
    work.mkdir(parents=True, exist_ok=True)
    py = sys.executable
    passed = 0
    for n, (name, between, template, want) in enumerate(CASES):
        src = work / f"case{n}.c"
        use = "n->r = 0;" if template else "n->a = 1;"
        src.write_text(HEAD % use + between + "\n" + TAIL, encoding="utf-8")
        obj = work / f"case{n}.o"
        obj.unlink(missing_ok=True)
        r = subprocess.run([py, str(ROOT / "tools/cc.py"), "--base", str(CC), str(AS), str(src),
                            str(obj), *FLAGS], cwd=ROOT, capture_output=True, text=True, timeout=300)
        if r.returncode or not obj.exists():
            print(f"FAIL {name}: compile failed\n{r.stdout[-400:]}{r.stderr[-400:]}")
            continue
        got = inlined(obj)
        ok = got == want
        passed += ok
        print(f"{'ok  ' if ok else 'FAIL'} {name}: {'inlined' if got else 'called'}"
              f"{'' if ok else ' (expected ' + ('inlined' if want else 'called') + ')'}")
    print(f"inline_hold: {passed}/{len(CASES)} passed")
    sys.exit(0 if passed == len(CASES) else 1)


if __name__ == "__main__":
    main()
