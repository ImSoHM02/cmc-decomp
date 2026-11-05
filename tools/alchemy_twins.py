#!/usr/bin/env python3
"""Write the C++ of Alchemy's per-class twin functions from the class metadata.

    python tools/alchemy_twins.py --names              (names: config/symbol_addrs.txt and the
                                                        INCLUDE_ASM lines of the units)
    python tools/alchemy_twins.py --unit alchemy_1027D0 [--unit ...]   (writes the C)
    python tools/alchemy_twins.py --list [--unit U]   (prints what it finds, writes nothing)

Every registered Alchemy class repeats a few small functions (lane alch1 matched one of each
kind in src/alchemy/alchemy_18D5C0.c; docs/matching-notes.md "Alchemy, 3.0b52"):

    registerClass        12 bytes, `j 0x15E780` with the class's arkRegister
    getClassMeta         72 bytes, registers the class when its _Meta is not registered yet
    getStaticMeta        12 bytes, returns _Meta (the parent getter a subclass passes to 0x15E830)
    getMeta              12 bytes, the virtual at vtable slot 0x50 (defining it emits the vtable)
    instantiateFromPool  52 bytes, registerClass then 0x15D620(_Meta, pool)
    instantiateVtable    builds a temporary instance and returns its vtable
    arkRegister          calls the register routine 0x15E830 (owns the class-name string)

Which function is which, and for which class, comes from tools/alchemy_meta.py's model (the
register routine's arguments) and from the code: registerClass is recognised by its three
words, instantiateFromPool by its calls. The C is the alch1 body with the class's own names.

Big-unit rule (docs/matching-notes.md "Working in a big unit"): arkRegister (its name string
and dependency table) and getMeta (the vtable) go behind NON_MATCHING with the INCLUDE_ASM line
in the #else; the rest replace their INCLUDE_ASM line. A twin that is not exact is listed in
SKIP below (found by building and reading the objdiff report) and keeps its INCLUDE_ASM line.

Naming. Every twin in the units this script owns gets its mangled name (static members mangle
without S: registerClass__8igWindowFv), and the classes' _Meta and the vtables the inlined
constructors store get _Meta__/__vt__ names. A function whose func_ name another source file
uses (alchemy_18D5C0.c, the game's files) keeps that name, and the C reaches it through an
extern "C" declaration; alchemy_18D5C0 itself belongs to another lane and is skipped.
"""
import argparse
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import alchemy_meta as am  # noqa: E402

YAML = ROOT / "config" / "main.yaml"
SYMS = ROOT / "config" / "symbol_addrs.txt"
TWINS = ROOT / "build" / "tools-shared" / "twins.tsv"
SKIP_UNITS = {"alchemy_18D5C0"}          # lane alch2
REG_ROUTINE = 0x15E780                    # runs a registration function (func_0015E780)
INSTANTIATE = 0x15D620
JR_RA = 0x03E00008

BEGIN = "/* tools/alchemy_twins.py: begin */"
END = "/* tools/alchemy_twins.py: end */"

ROLES = ("registerClass", "getClassMeta", "getStaticMeta", "getMeta", "instantiateFromPool",
         "instantiateVtable", "arkRegister", "arkRegisterFields")
# Roles whose C owns data: behind NON_MATCHING until the unit's data moves.
OWNS_DATA = {"arkRegister", "getMeta"}
# Roles the script writes C for (arkRegisterFields is only named).
WRITTEN = ("registerClass", "getClassMeta", "getStaticMeta", "getMeta", "instantiateFromPool",
           "instantiateVtable", "arkRegister")
ROLES_ON = set(WRITTEN)                   # --roles narrows it
SIGNATURE = {  # extern "C" spelling of a role reached by its func_ name
    "registerClass": "void {}()",
    "getClassMeta": "igMetaObject* {}()",
    "getStaticMeta": "igMetaObject* {}()",
    "getMeta": "igMetaObject* {}()",
    "arkRegister": "igObjectRef {}()",
    "arkRegisterFields": "void {}()",
    "instantiateVtable": "void* {}()",
}

# Twins that are not exact (mangled name -> kind of difference), from the objdiff report.
OUT_OF_LINE = "member igRef destructors called out of line (the 128-byte E0002 copies)"
CTOR_OUT_OF_LINE = "the class's constructor is called out of line (a user-declared constructor)"
MEMBERS = "constructor or destructor differs: members the generated header does not have"
SKIP = {
    "instantiateVtable__17igTextureCubeAttrFv": OUT_OF_LINE,  # alchemy_1027D0
    "instantiateVtable__13igTextureAttrFv": OUT_OF_LINE,  # alchemy_1027D0
    "instantiateVtable__17igGeometryAttr1_5Fv": OUT_OF_LINE,  # alchemy_1027D0
    "instantiateVtable__23igVirtualCFuncMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 37.2%
    "instantiateVtable__24igUnsignedShortMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 30.6%
    "instantiateVtable__29igUnsignedShortArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 28.2%
    "instantiateVtable__23igUnsignedLongMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 30.6%
    "instantiateVtable__28igUnsignedLongArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 28.2%
    "instantiateVtable__22igUnsignedIntMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 30.6%
    "instantiateVtable__27igUnsignedIntArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 28.2%
    "instantiateVtable__23igUnsignedCharMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 37.2%
    "instantiateVtable__28igUnsignedCharArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 37.2%
    "instantiateVtable__13igSymbolTableFv": OUT_OF_LINE,  # alchemy_1169E0 0.0%
    "instantiateVtable__17igStructMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 37.2%
    "instantiateVtable__17igStringMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 22.4%
    "instantiateVtable__22igStringArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 21.0%
    "instantiateVtable__16igShortMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 30.6%
    "instantiateVtable__21igShortArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 28.2%
    "instantiateVtable__10igResourceFv": OUT_OF_LINE,  # alchemy_1169E0 0.0%
    "instantiateVtable__17igRawRefMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 22.4%
    "instantiateVtable__22igRawRefArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 21.0%
    "instantiateVtable__14igPluginHelperFv": OUT_OF_LINE,  # alchemy_1169E0 0.0%
    "instantiateVtable__20igObjectRefMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 17.8%
    "instantiateVtable__25igObjectRefArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 17.0%
    "instantiateVtable__16igObjectDirEntryFv": OUT_OF_LINE,  # alchemy_1169E0 11.3%
    "instantiateVtable__12igMetaObjectFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 31.1%
    "instantiateVtable__20igMemoryRefMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 28.2%
    "instantiateVtable__25igMemoryRefArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 33.1%
    "instantiateVtable__16igMemoryPoolInfoFv": OUT_OF_LINE,  # alchemy_1169E0 0.0%
    "instantiateVtable__12igMemoryFileFv": MEMBERS,  # alchemy_1169E0 0.0%
    "instantiateVtable__11igMediaFileFv": OUT_OF_LINE,  # alchemy_1169E0 0.0%
    "instantiateVtable__15igLongMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 37.2%
    "instantiateVtable__20igLongArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 37.2%
    "instantiateVtable__15igLocationTableFv": OUT_OF_LINE,  # alchemy_1169E0 0.0%
    "instantiateVtable__14igIntMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 30.6%
    "instantiateVtable__19igIntArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 28.2%
    "instantiateVtable__9igIGBFileFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 0.0%
    "instantiateVtable__16igFloatMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 37.2%
    "instantiateVtable__21igFloatArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 37.2%
    "instantiateVtable__19igExternalInfoEntryFv": OUT_OF_LINE,  # alchemy_1169E0 14.3%
    "instantiateVtable__22igExternalIndexedEntryFv": OUT_OF_LINE,  # alchemy_1169E0 2.3%
    "instantiateVtable__18igExternalDirEntryFv": OUT_OF_LINE,  # alchemy_1169E0 1.5%
    "instantiateVtable__14igEventTrackerFv": OUT_OF_LINE,  # alchemy_1169E0 0.0%
    "instantiateVtable__15igEnumMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 30.6%
    "instantiateVtable__20igEnumArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 28.2%
    "instantiateVtable__16igDriverDatabaseFv": OUT_OF_LINE,  # alchemy_1169E0 0.0%
    "instantiateVtable__17igDoubleMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 37.2%
    "instantiateVtable__22igDoubleArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 37.2%
    "instantiateVtable__21igDependencyMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 69.9%
    "instantiateVtable__15igCharMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 30.6%
    "instantiateVtable__20igCharArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 28.2%
    "instantiateVtable__15igBoolMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 30.6%
    "instantiateVtable__20igBoolArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 28.2%
    "instantiateVtable__17igAliasMemoryPoolFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 91.4%
    "instantiateVtable__17igArenaMemoryPoolFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 89.2%
    "instantiateVtable__17igStackMemoryPoolFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 85.2%
    "instantiateVtable__18igMallocMemoryPoolFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 89.2%
    "instantiateVtable__27igMemoryDescriptorMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1169E0 69.9%
    "instantiateVtable__15igStandardQueueFv": OUT_OF_LINE,  # alchemy_1169E0 0.0%
    "instantiateVtable__10igPsx2FileFv": OUT_OF_LINE,  # alchemy_1169E0 0.0%
    "instantiateVtable__14igVertexArray2Fv": OUT_OF_LINE,  # alchemy_1911B0 0.0%
    "instantiateVtable__16igPointSpriteExtFv": OUT_OF_LINE,  # alchemy_1911B0 36.2%
    "instantiateVtable__15igParticleArrayFv": OUT_OF_LINE,  # alchemy_1911B0 0.0%
    "instantiateVtable__25igTrackedElementMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1911B0 69.9%
    "instantiateVtable__20igExternalImageEntryFv": MEMBERS,  # alchemy_1911B0 0.0%
    "instantiateVtable__14igFileImagePngFv": OUT_OF_LINE,  # alchemy_1911B0 8.3%
    "instantiateVtable__19igPsx2VisualContextFv": CTOR_OUT_OF_LINE,  # alchemy_1911B0 25.8%
    "instantiateVtable__18igPsx2VertexArray2Fv": MEMBERS,  # alchemy_1911B0 0.0%
    "instantiateVtable__20igPsx2VertexArray1_1Fv": OUT_OF_LINE,  # alchemy_1911B0 0.0%
    "instantiateVtable__18igPsx2UserUCodeExtFv": OUT_OF_LINE,  # alchemy_1911B0 0.0%
    "instantiateVtable__16igPsx2ScissorExtFv": MEMBERS,  # alchemy_1911B0 53.1%
    "instantiateVtable__20igPsx2PointSpriteExtFv": MEMBERS,  # alchemy_1911B0 26.1%
    "instantiateVtable__19igPsx2ParticleArrayFv": MEMBERS,  # alchemy_1911B0 0.0%
    "instantiateVtable__21igPsx2MultiTextureExtFv": MEMBERS,  # alchemy_1911B0 53.1%
    "instantiateVtable__11igPsx2ImageFv": MEMBERS,  # alchemy_1911B0 89.4%
    "instantiateVtable__16igPsx2DisableExtFv": MEMBERS,  # alchemy_1911B0 53.1%
    "instantiateVtable__14igPsx2DecalExtFv": MEMBERS,  # alchemy_1911B0 53.1%
    "instantiateVtable__22igPsx2BlendEquationExtFv": MEMBERS,  # alchemy_1911B0 53.1%
    "instantiateVtable__17igVec4ucMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1C9820 37.2%
    "instantiateVtable__16igVec4fMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1C9820 37.2%
    "instantiateVtable__21igVec4fArrayMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1C9820 37.2%
    "instantiateVtable__16igVec3fMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1C9820 37.2%
    "instantiateVtable__16igVec2fMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1C9820 37.2%
    "instantiateVtable__20igMatrix44fMetaFieldFv": CTOR_OUT_OF_LINE,  # alchemy_1C9820 37.2%
    "instantiateVtable__21igTransientShaderDataFv": MEMBERS,  # alchemy_1DDC30 0.0%
    "instantiateVtable__22igTransformSequence1_5Fv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__19igTransformRecorderFv": MEMBERS,  # alchemy_1DDC30 0.0%
    "instantiateVtable__11igTransformFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__18igTimeTransform1_5Fv": MEMBERS,  # alchemy_1DDC30 20.8%
    "instantiateVtable__8igSorterFv": OUT_OF_LINE,  # alchemy_1DDC30 13.1%
    "instantiateVtable__14igSimpleShaderFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__12igShaderDataFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__8igShaderFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__20igPlanarShadowShaderFv": CTOR_OUT_OF_LINE,  # alchemy_1DDC30 36.8%
    "instantiateVtable__17igOverrideAttrSetFv": MEMBERS,  # alchemy_1DDC30 0.0%
    "instantiateVtable__20igMultiTextureShaderFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__15igMorphInstanceFv": CTOR_OUT_OF_LINE,  # alchemy_1DDC30 30.7%
    "instantiateVtable__11igMorphBaseFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__27igModelViewMatrixBoneSelectFv": MEMBERS,  # alchemy_1DDC30 0.0%
    "instantiateVtable__20igIntersectTraversalFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__23igInterpretedShaderDataFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__19igInterpretedShaderFv": MEMBERS,  # alchemy_1DDC30 0.0%
    "instantiateVtable__18igIniShaderFactoryFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__16igHashedUserInfoFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__10igGeometryFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__20igFrustCullTraversalFv": CTOR_OUT_OF_LINE,  # alchemy_1DDC30 44.0%
    "instantiateVtable__36igCompressedTransformSequence1_5DataFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__15igCompiledGraphFv": CTOR_OUT_OF_LINE,  # alchemy_1DDC30 27.3%
    "instantiateVtable__18igCompileTraversalFv": CTOR_OUT_OF_LINE,  # alchemy_1DDC30 50.4%
    "instantiateVtable__17igCommonTraversalFv": CTOR_OUT_OF_LINE,  # alchemy_1DDC30 19.2%
    "instantiateVtable__20igBoundingBoxesMakerFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__19igBlendMatrixSelectFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__11igBillboardFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__18igAttrStackManagerFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__9igAttrSetFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__12igAppearanceFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__19igAnimationDatabaseFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__11igAnimationFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__11igActorInfoFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__7igActorFv": OUT_OF_LINE,  # alchemy_1DDC30 0.0%
    "instantiateVtable__26igPsx2EnvironmentMapShaderFv": CTOR_OUT_OF_LINE,  # alchemy_1DDC30 40.0%
    "instantiateVtable__10igDataPumpFv": OUT_OF_LINE,  # alchemy_238790 0.0%
}


def mangle_cls(n):
    return f"{len(n)}{n}"


def mangled(cls, role):
    if role == "instantiateFromPool":
        return f"instantiateFromPool__{mangle_cls(cls)}FP12igMemoryPool"
    return f"{role}__{mangle_cls(cls)}Fv"


def s16(x):
    return x - 0x10000 if x & 0x8000 else x


def jtarget(w, pc):
    return ((pc + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)


# --------------------------------------------------------------------------- inputs

def units():
    """[(name, start vram, end vram)] of the Alchemy C units, from main.yaml."""
    rows = []
    for line in YAML.read_text().splitlines():
        m = re.match(r"\s*- \[0x([0-9A-Fa-f]+), (\w+), ([\w/]+)\]", line)
        if m:
            rows.append((int(m.group(1), 16) - 0x80 + am.BASE, m.group(2), m.group(3)))
        elif re.match(r"\s*- \[0x[0-9A-Fa-f]+\]", line):
            pass
    out = []
    for i, (va, kind, name) in enumerate(rows):
        if kind == "c" and name.startswith("alchemy/"):
            out.append((name.split("/")[1], va, rows[i + 1][0]))
    return out


def symbols():
    by_addr, by_name = {}, {}
    for line in SYMS.read_text().splitlines():
        m = re.match(r"\s*([\w.$]+)\s*=\s*0x([0-9A-Fa-f]+);", line)
        if m:
            a = int(m.group(2), 16)
            by_addr.setdefault(a, m.group(1))
            by_name[m.group(1)] = a
    return by_addr, by_name


def foreign_refs(own_files):
    """Addresses whose func_/D_ name a file this script does not own spells out."""
    refs = set()
    for p in list((ROOT / "src").rglob("*.[ch]")) + list((ROOT / "include").rglob("*.h")):
        if p.resolve() in own_files:
            continue
        code = re.sub(r"/\*.*?\*/|//[^\n]*", "", p.read_text(errors="replace"), flags=re.S)
        for m in re.finditer(r"\b(?:func|D)_([0-9A-F]{8})\b", code):
            refs.add(int(m.group(1), 16))
    return refs


def unit_functions(path, by_name):
    """[(line index, name, address)] of a unit's INCLUDE_ASM lines."""
    out = []
    for i, line in enumerate(path.read_text().split("\n")):
        m = re.match(r'INCLUDE_ASM\("[^"]+", (\w+)\);', line)
        if m:
            n = m.group(1)
            fm = re.fullmatch(r"func_([0-9A-F]{8})", n)
            a = int(fm.group(1), 16) if fm else by_name.get(n)
            out.append((i, n, a))
    return out


def twin_groups():
    g = {}
    if TWINS.exists():
        for line in TWINS.read_text().splitlines()[1:]:
            f = line.split("\t")
            if len(f) > 5:
                g[int(f[2], 16)] = f[5]
    return g


# --------------------------------------------------------------------------- model

class Model:
    def __init__(self):
        self.an = am.Analyzer()
        self.img = self.an.img
        m = am.build(self.an)
        self.classes = {c["name"]: c for c in m["classes"]
                        if re.fullmatch(r"[A-Za-z_]\w*", c["name"])}
        self.by_meta = {c["meta"]: n for n, c in self.classes.items()}
        self.by_vtable = {c["vtable"]: n for n, c in self.classes.items() if c.get("vtable")}
        # role -> {class: address}, and address -> (class, role)
        self.addr = defaultdict(dict)
        self.role_of = {}
        for n, c in self.classes.items():
            for role, key in (("arkRegister", "register"), ("getClassMeta", "getmeta_or_register"),
                              ("instantiateVtable", "factory"), ("arkRegisterFields", "field_setup")):
                if c.get(key):
                    self._set(n, role, c[key])
            if c.get("getmeta") and c.get("vtable"):
                self._set(n, "getMeta", c["getmeta"])
            if c.get("parent_getmeta") and c.get("parent") in self.classes:
                self._set(c["parent"], "getStaticMeta", c["parent_getmeta"])
        by_ark = {c["register"]: n for n, c in self.classes.items() if c.get("register")}
        for a in range(am.BASE, am.TEXT_END - 8, 4):       # registerClass: lui a0; j; addiu a0
            w0, w1, w2 = self.img.word(a), self.img.word(a + 4), self.img.word(a + 8)
            if w0 >> 16 == 0x3C04 and w1 >> 26 == 2 and jtarget(w1, a + 4) == REG_ROUTINE \
                    and w2 >> 16 == 0x2484:
                t = ((w0 & 0xFFFF) << 16) + s16(w2 & 0xFFFF)
                if t in by_ark:
                    self._set(by_ark[t], "registerClass", a)
        by_regc = {a: n for n, a in self.addr["registerClass"].items()}
        for a in range(am.BASE, am.TEXT_END - 52, 4):     # instantiateFromPool
            w3, w7, w11 = self.img.word(a + 12), self.img.word(a + 28), self.img.word(a + 44)
            if self.img.word(a) == 0x27BDFFE0 and w3 >> 26 == 3 and w7 >> 26 == 3 \
                    and jtarget(w7, a + 28) == INSTANTIATE and w11 == JR_RA:
                n = by_regc.get(jtarget(w3, a + 12))
                if n:
                    self._set(n, "instantiateFromPool", a)

    def _set(self, cls, role, a):
        if a in self.role_of and self.role_of[a] != (cls, role):
            return                                      # one role per address: first wins
        self.addr[role][cls] = a
        self.role_of[a] = (cls, role)

    def getter_target(self, a):
        """The global a 12-byte `return global;` function loads, else None."""
        w0, w1, w2 = self.img.word(a), self.img.word(a + 4), self.img.word(a + 8)
        if w0 >> 26 == 0x0F and w1 == JR_RA and w2 >> 26 == 0x23:
            return ((w0 & 0xFFFF) << 16) + s16(w2 & 0xFFFF)
        return None

    def first_jal(self, a):
        for k in range(0, 0x40, 4):
            w = self.img.word(a + k)
            if w >> 26 == 3:
                return jtarget(w, a + k)
        return None

    def dependencies(self, c):
        out = []
        p = c.get("dependency_list") or 0
        while p and self.img.word(p):
            out.append(self.img.word(p))
            p += 4
        return out

    def ctor_vtables(self, c):
        return c.get("ctor_chain") or []


# --------------------------------------------------------------------------- naming

class Namer:
    """Decides each address's name: an existing symbol, a new mangled name, or func_/D_."""

    def __init__(self, model, by_addr, foreign, own_ranges):
        self.m = model
        self.by_addr = by_addr
        self.foreign = foreign
        self.own_ranges = own_ranges
        self.new = {}                                   # address -> (name, type)

    def owned(self, a):
        return any(lo <= a < hi for lo, hi in self.own_ranges)

    def func_name(self, a):
        """Name the function at a has (or will have once --names runs)."""
        if a in self.by_addr:
            return self.by_addr[a]
        if a in self.new:
            return self.new[a][0]
        cr = self.m.role_of.get(a)
        if cr and self.owned(a) and a not in self.foreign:
            return mangled(*cr)
        return f"func_{a:08X}"

    def data_name(self, a, want):
        if a in self.by_addr:
            return self.by_addr[a]
        if a in self.new:
            return self.new[a][0]
        if a in self.foreign:
            return f"D_{a:08X}"
        return want

    def plan(self):
        """Every new name: role functions in the owned units, their classes' _Meta, and the
        vtables of every registered class (the inlined constructors store them)."""
        for a, (cls, role) in sorted(self.m.role_of.items()):
            if self.owned(a) and a not in self.by_addr and a not in self.foreign:
                self.new[a] = (mangled(cls, role), "func")
        for n, c in self.m.classes.items():
            if any(self.owned(a) for a in (self.m.addr[r].get(n) for r in ROLES) if a):
                if c["meta"] not in self.by_addr and c["meta"] not in self.foreign:
                    self.new[c["meta"]] = (f"_Meta__{mangle_cls(n)}", "u32")
        for n, c in self.m.classes.items():
            v = c.get("vtable")
            if v and v not in self.by_addr and v not in self.foreign and \
                    any(v in self.m.ctor_vtables(k) for k in self.m.classes.values()
                        if k.get("factory") and self.owned(k["factory"])):
                self.new[v] = (f"__vt__{mangle_cls(n)}", "u32")


# --------------------------------------------------------------------------- C

class Writer:
    def __init__(self, model, namer, unit):
        self.m = model
        self.nm = namer
        self.unit = unit
        self.headers = set()
        self.externs = {}                               # name -> declaration
        self.why_not = {}                               # address -> reason (not written)

    def ref(self, cls, role, own_cls):
        """C++ spelling of a role function of cls, or an extern "C" func_ declaration."""
        a = self.m.addr[role].get(cls)
        if a is None:
            return None
        name = self.nm.func_name(a)
        if name == mangled(cls, role):
            self.headers.add(cls)
            return role if cls == own_cls else f"{cls}::{role}"
        if role not in SIGNATURE:
            return None
        self.externs[name] = f'extern "C" {SIGNATURE[role].format(name)};'
        return name

    def plain_func(self, a, sig):
        name = self.nm.func_name(a)
        self.externs[name] = f'extern "C" {sig.format(name)};'
        return name

    def body(self, cls, role):
        c = self.m.classes[cls]
        m = self.m
        if role == "registerClass":
            ark = self.ref(cls, "arkRegister", cls)
            if not ark:
                return None
            return [f"void {cls}::registerClass() {{", f"    func_0015E780({ark});", "}"]
        if role == "getClassMeta":
            if m.getter_target(m.addr[role][cls]) == c["meta"]:
                # The core classes (the ark core registers them at start-up) return _Meta.
                return [f"igMetaObject* {cls}::getClassMeta() {{", "    return _Meta;", "}"]
            rc = self.ref(cls, "registerClass", cls)
            if not rc:
                return None
            return [f"igMetaObject* {cls}::getClassMeta() {{",
                    "    if (!_Meta || !_Meta->isRegistered()) {",
                    f"        {rc}();", "    }", "    return _Meta;", "}"]
        if role in ("getStaticMeta", "getMeta"):
            if m.getter_target(m.addr[role][cls]) != c["meta"]:
                return None
            return [f"igMetaObject* {cls}::{role}() {{", "    return _Meta;", "}"]
        if role == "instantiateFromPool":
            rc = self.ref(cls, "registerClass", cls)
            if not rc:
                return None
            return [f"{cls}* {cls}::instantiateFromPool(igMemoryPool* pool) {{",
                    f"    {rc}();", f"    return ({cls}*)func_0015D620(_Meta, pool);", "}"]
        if role == "instantiateVtable":
            chain = m.ctor_vtables(c)
            if not chain or any(v not in m.by_vtable for v in chain):
                self.why_not[m.addr[role][cls]] = "constructor stores the vtable of an unregistered base"
                return None
            if chain[-1] != c.get("vtable"):
                return None
            for v in chain:
                k = m.by_vtable[v]
                if self.nm.data_name(v, f"__vt__{mangle_cls(k)}") != f"__vt__{mangle_cls(k)}":
                    self.why_not[m.addr[role][cls]] = "a vtable another file names by address"
                    return None
            k = cls                     # counted members' classes must be complete here
            while k in m.classes:
                h = ROOT / "include" / "alchemy" / f"{k}.h"
                if h.exists():
                    for t in re.findall(r"igRef<(\w+)>", h.read_text()):
                        if (ROOT / "include" / "alchemy" / f"{t}.h").exists():
                            self.headers.add(t)
                k = m.classes[k].get("parent")
            return [f"void* {cls}::instantiateVtable() {{",
                    f"    {cls}* object = new (NULL) {cls};",
                    "    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);",
                    "    delete object;", "    return vtable;", "}"]
        if role == "arkRegister":
            if c.get("unk_sp8"):
                self.why_not[m.addr[role][cls]] = "an instance function argument (its type is not known)"
                return None
            init = m.first_jal(m.addr[role][cls])
            if init is None:
                return None
            init_name = self.plain_func(init, "void {}()")
            parent = c.get("parent")
            pr = self._parent_ref(c, "arkRegister", "parent_register")
            pg = self._parent_ref(c, "getStaticMeta", "parent_getmeta")
            gm = self.ref(cls, "getClassMeta", cls)
            if not (pr and pg and gm and parent):
                return None
            vt = self.ref(cls, "instantiateVtable", cls) if c.get("factory") else "NULL"
            fs = self.ref(cls, "arkRegisterFields", cls) if c.get("field_setup") else "NULL"
            # The setup function, run once the class is registered (no role name yet).
            setup = self.plain_func(c["dependency"], "void {}()") if c.get("dependency") else "NULL"
            if not (vt and fs):
                return None
            deps = []
            by_regc = {a: n for n, a in m.addr["registerClass"].items()}
            for d in m.dependencies(c):
                dn = by_regc.get(d)
                r = self.ref(dn, "registerClass", cls) if dn else self.plain_func(d, "void {}()")
                if not r:
                    return None
                deps.append(r)
            out = [f"igObjectRef {cls}::arkRegister() {{"]
            if deps:
                out.append("    static igRegisterClassFunction dependencies[] = {"
                           + ", ".join(deps + ["NULL"]) + "};")
            out.append(f"    {init_name}();")
            args = ["true" if c.get("abstract") else "false", "&_Meta", pr, pg, gm,
                    f'"{cls}"', f"0x{c['size']:X}", vt, "NULL", fs, setup,
                    "dependencies" if deps else "NULL"]
            out += wrap("    igObjectRef list = func_0015E830(", args, ");")
            out += ["    return list;", "}"]
            return out
        return None

    def _parent_ref(self, c, role, key):
        a = c.get(key)
        if not a:
            return None
        parent = c.get("parent")
        if parent in self.m.classes and self.m.addr[role].get(parent) == a:
            return self.ref(parent, role, c["name"])
        sig = SIGNATURE[role]
        return self.plain_func(a, sig)


def wrap(head, args, tail, width=100):
    lines, cur = [], head
    indent = " " * len(head)
    for i, a in enumerate(args):
        piece = a + ("," if i < len(args) - 1 else tail)
        if len(cur) + len(piece) + 1 > width and cur.strip() and cur != head:
            lines.append(cur.rstrip())
            cur = indent
        cur += piece + ("" if i == len(args) - 1 else " ")
    lines.append(cur.rstrip())
    return lines


# --------------------------------------------------------------------------- main

def write_symbols(namer):
    if not namer.new:
        return 0
    text = SYMS.read_text()
    head = ("// Alchemy per-class twins (tools/alchemy_twins.py, lane twins1): role names from the\n"
            "// class metadata (docs/alchemy-classes.md); static members mangle without S.\n")
    rows = [f"{n} = 0x{a:08X}; // type:{t}" for a, (n, t) in sorted(namer.new.items())]
    if head not in text:
        text = text.rstrip("\n") + "\n" + head
    text = text.rstrip("\n") + "\n" + "\n".join(rows) + "\n"
    SYMS.write_text(text, newline="\n")
    return len(rows)


def rename_lines(path, namer, by_name):
    """INCLUDE_ASM lines of functions that get a name now take that name."""
    lines = path.read_text().split("\n")
    n = 0
    for i, name, a in unit_functions(path, by_name):
        if a in namer.new and namer.new[a][0] != name:
            lines[i] = lines[i].replace(f", {name});", f", {namer.new[a][0]});")
            n += 1
    path.write_text("\n".join(lines), newline="\n")
    return n


def write_unit(model, namer, unit, by_name, stats, dry):
    path = ROOT / "src" / "alchemy" / f"{unit}.c"
    w = Writer(model, namer, unit)
    lines = path.read_text().split("\n")
    for i, name, a in reversed(unit_functions(path, by_name)):
        cr = model.role_of.get(a)
        if i and lines[i - 1] == "#else":           # already written, behind NON_MATCHING
            continue
        if not cr or cr[1] not in WRITTEN or cr[1] not in ROLES_ON:
            continue
        cls, role = cr
        stats[role]["found"] += 1
        if mangled(cls, role) in SKIP:
            stats[role]["skip"] += 1
            continue
        meta = model.classes[cls]["meta"]
        if namer.func_name(a) != mangled(cls, role) or \
                namer.data_name(meta, f"_Meta__{mangle_cls(cls)}") != f"_Meta__{mangle_cls(cls)}":
            stats[role]["foreign"] += 1
            continue
        if not (ROOT / "include" / "alchemy" / f"{cls}.h").exists():
            continue
        body = w.body(cls, role)
        if body is None:
            stats[role]["unwritable"] += 1
            continue
        w.headers.add(cls)
        if role in OWNS_DATA:
            body = ["#ifdef NON_MATCHING"] + body + ["#else", lines[i], "#endif"]
            stats[role]["nonmatching"] += 1
        else:
            stats[role]["linked"] += 1
        lines[i:i + 1] = body
    if dry:
        return
    text = "\n".join(lines)
    old_hdr, old_ext = set(), {}
    m = re.search(re.escape(BEGIN) + r"\n(.*?)" + re.escape(END) + r"\n", text, re.S)
    if m:
        for line in m.group(1).split("\n"):
            hm = re.match(r'#include "alchemy/(\w+)\.h"', line)
            if hm:
                old_hdr.add(hm.group(1))
            em = re.match(r'extern "C" .*?\b(\w+)\(\);', line)
            if em:
                old_ext[em.group(1)] = line
        text = text[:m.start()] + text[m.end():]
    hdrs = sorted(old_hdr | w.headers)
    ext = dict(old_ext)
    ext.update(w.externs)
    block = [BEGIN, '#include "alchemy/igArkCore.h"']
    block += [f'#include "alchemy/{h}.h"' for h in hdrs if h != "igArkCore"]
    if ext:
        block += ["", "/* Functions another file names by address, and the module-init function. */"]
        block += [ext[k] for k in sorted(ext)]
    block += [END]
    text = text.replace('#include "common.h"\n', '#include "common.h"\n' + "\n".join(block) + "\n", 1)
    path.write_text(text, newline="\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--names", action="store_true", help="add the names and rename INCLUDE_ASM lines")
    ap.add_argument("--unit", action="append", default=[], help="write the C of this unit")
    ap.add_argument("--list", action="store_true", help="print what would be written")
    ap.add_argument("--roles", help="comma-separated roles to write (default: all)")
    args = ap.parse_args()
    if args.roles:
        ROLES_ON.clear()
        ROLES_ON.update(args.roles.split(","))

    all_units = [u for u in units() if u[0] not in SKIP_UNITS]
    own_files = {(ROOT / "src" / "alchemy" / f"{u}.c").resolve() for u, _, _ in all_units}
    by_addr, by_name = symbols()
    model = Model()
    namer = Namer(model, by_addr, foreign_refs(own_files), [(lo, hi) for _, lo, hi in all_units])
    namer.plan()
    if args.names:
        n = write_symbols(namer)
        r = sum(rename_lines(ROOT / "src" / "alchemy" / f"{u}.c", namer, by_name) for u, _, _ in all_units)
        print(f"names added {n}, INCLUDE_ASM lines renamed {r}")
        return
    groups = twin_groups()
    for u, lo, hi in all_units:
        if args.unit and u not in args.unit:
            continue
        if not args.unit and not args.list:
            continue
        stats = defaultdict(lambda: defaultdict(int))
        write_unit(model, namer, u, by_name, stats, args.list)
        print(u, " ".join(f"{r}:" + ",".join(f"{k}={v}" for k, v in sorted(stats[r].items()))
                         for r in WRITTEN if r in stats))
    _ = groups


if __name__ == "__main__":
    main()
