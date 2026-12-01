#!/usr/bin/env python3
"""tools/rename_test.py: tests of tools/rename.py's member renaming on small made-up trees.

    python tools/rename_test.py [-v]

Nothing is read from or written to the repository: each test builds {path: text} under ROOT in
memory and calls rename.py's functions on it (tools7).
"""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import rename  # noqa: E402

R = rename.ROOT

HEADER = """\
class igObject { public: virtual void vfunc44(); };
class igDataList : public igObject { public: virtual void vfunc44(); };
template <class T> class igTDataList : public igDataList { public: virtual void vfunc44(); };
class igNode : public igObject { public: virtual void vfunc44(); };
class igAttr : public igObject {
public:
    igTDataList<igObject*>* _list;
    igTDataList<igRef<igNode> >* _nodes;
    virtual void vfunc44();
};
"""

SRC = """\
void igAttr::vfunc44() {
    _list->igTDataList<igObject*>::vfunc44();
    _nodes->igTDataList<igRef<igNode> >::vfunc44();
    this->igObject::vfunc44();
    igDataList::vfunc44();
    ((igNode*)_list)->igNode::vfunc44();
}
"""

FAMILY = ["vfunc44__8igObjectFv", "vfunc44__10igDataListFv", "vfunc44__6igNodeFv",
          "vfunc44__23igTDataList<P8igObject>Fv", "vfunc44__6igAttrFv"]


def tree(header, src, syms):
    return {R / "include" / "t7.h": header, R / "src" / "t7.c": src,
            R / "config" / "symbol_addrs.txt": "".join(f"{s} = 0x{0x100000 + 16 * i:08X}; // type:func\n"
                                                      for i, s in enumerate(syms))}


def rows(pairs, applied=False):
    return [{"kind": "function", "old": o, "new": n, "line": i + 1, "applied": applied}
            for i, (o, n) in enumerate(pairs)]


def run(texts, todo):
    rename._CODE.clear()
    rename._HEADS.clear()
    edits, refused = rename.member_edits(todo, texts)
    return {p: rename.apply_edits(t, edits.get(p, [])) for p, t in texts.items()}, refused


class Qualified(unittest.TestCase):
    def test_qualified_forms(self):
        texts = tree(HEADER, SRC, FAMILY)
        out, refused = run(texts, rows([(s, s.replace("vfunc44", "clean")) for s in FAMILY]))
        self.assertEqual(refused, {})
        src = out[R / "src" / "t7.c"]
        self.assertNotIn("vfunc44", src)
        for form in ("void igAttr::clean()", "_list->igTDataList<igObject*>::clean();",
                     "_nodes->igTDataList<igRef<igNode> >::clean();", "this->igObject::clean();",
                     "igDataList::clean();", "->igNode::clean();"):
            self.assertIn(form, src)
        self.assertNotIn("vfunc44", out[R / "include" / "t7.h"])

    def test_check_reports_left_qualified(self):
        texts = tree(HEADER.replace("vfunc44", "clean"), SRC, [s.replace("vfunc44", "clean") for s in FAMILY])
        left = rename.qualified_left(rows([(s, s.replace("vfunc44", "clean")) for s in FAMILY], True), texts)
        got = sorted(w.split(":")[-1] + " " + o for w, o, n in left)
        self.assertEqual(got, ["1 igAttr::vfunc44", "2 igTDataList<igObject*>::vfunc44",
                               "3 igTDataList<igRef<igNode> >::vfunc44", "4 igObject::vfunc44",
                               "5 igDataList::vfunc44", "6 igNode::vfunc44"])
        self.assertTrue(all(n == "clean" for w, o, n in left))

    def test_check_reports_left_unqualified(self):
        # tools8: `->old(` / `.old(` / a bare `old(` on an object of a family class
        head = HEADER.replace("vfunc44", "clean") + "igAttr* getAttr();\nclass igOther { public: void vfunc44(); };\n"
        src = ("void igAttr::clean() {\n"
               "    igNode* n = 0;\n"
               "    n->vfunc44();\n"                    # 3: a local's declared type
               "    _nodes->vfunc44();\n"               # 4: a member's type (template instance)
               "    getAttr()->vfunc44();\n"            # 5: a function's return
               "    vfunc44();\n"                       # 6: bare, this
               "    igOther o;\n"
               "    o.vfunc44();\n"                     # 8: another class that declares it
               "    unknown->vfunc44();\n"              # 9: not typed
               "}\n")
        texts = tree(head, src, [s.replace("vfunc44", "clean") for s in FAMILY])
        left = rename.unqualified_left(rows([(s, s.replace("vfunc44", "clean")) for s in FAMILY], True), texts)
        got = sorted(w.split(":")[-1] + " " + c for w, c, n in left)
        self.assertEqual(got, ["3 igNode: n->vfunc44(", "4 igTDataList: _nodes->vfunc44(",
                               "5 igAttr: getAttr()->vfunc44(", "6 igAttr: vfunc44("])
        self.assertTrue(all(n == "clean" for w, c, n in left))

    def test_check_unqualified_other_hierarchy(self):
        texts = tree("class igOther { public: virtual void clean(); };\n" + HEADER.replace("vfunc44", "clean"),
                     "void f(igOther* o) { o->vfunc44(); }\n", [s.replace("vfunc44", "clean") for s in FAMILY])
        self.assertEqual(rename.unqualified_left(rows([(s, s.replace("vfunc44", "clean")) for s in FAMILY], True),
                                                 texts), [])

    def test_check_ignores_other_hierarchy(self):
        texts = tree("class igOther { public: virtual void vfunc44(); };\n" + HEADER,
                     "void f(igOther* o) { o->igOther::vfunc44(); }\n", FAMILY)
        left = rename.qualified_left(rows([(s, s.replace("vfunc44", "clean")) for s in FAMILY], True), texts)
        self.assertEqual(left, [])


POOL = """\
class igMemoryPool {
public:
    virtual void* vfuncC4(unsigned int size);
    virtual void* alloc(unsigned int size, unsigned short align);
};
class igArenaMemoryPool : public igMemoryPool {
public:
    virtual void* vfuncC4(unsigned int size);
    virtual void* alloc(unsigned int size, unsigned short align);
};
"""
POOL_SRC = "void* igArenaMemoryPool::vfuncC4(unsigned int size) { return alloc(size, 8); }\n"
POOL_SYMS = ["vfuncC4__17igArenaMemoryPoolFUi", "alloc__17igArenaMemoryPoolFUiUs", "alloc__12igMemoryPoolFUiUs"]
POOL_ROWS = [("vfuncC4__17igArenaMemoryPoolFUi", "alloc__17igArenaMemoryPoolFUi")]


class Overloads(unittest.TestCase):
    def test_overload_other_signature(self):
        out, refused = run(tree(POOL, POOL_SRC, POOL_SYMS), rows(POOL_ROWS))
        self.assertEqual(refused, {})
        self.assertIn("void* igArenaMemoryPool::alloc(unsigned int size) { return alloc(size, 8); }",
                      out[R / "src" / "t7.c"])

    def test_overload_same_signature(self):
        syms = ["vfuncC4__17igArenaMemoryPoolFUi", "alloc__17igArenaMemoryPoolFUi", "alloc__12igMemoryPoolFUi"]
        _, refused = run(tree(POOL.replace(", unsigned short align", ""), POOL_SRC, syms), rows(POOL_ROWS))
        self.assertIn("same signature", refused.get(POOL_ROWS[0][0], ""))

    def test_overload_pure_base_without_symbols(self):
        # igMemoryPool's slots are pure: no symbols, the signatures come from the declarations
        out, refused = run(tree(POOL, POOL_SRC, POOL_SYMS[:2]), rows(POOL_ROWS))
        self.assertEqual(refused, {})
        head = POOL.replace("alloc(unsigned int size, unsigned short align);\n};\nclass igArena",
                            "alloc(unsigned int);\n};\nclass igArena")
        _, refused = run(tree(head, POOL_SRC, POOL_SYMS[:2]), rows(POOL_ROWS))
        self.assertIn("igMemoryPool already has a member alloc with the same signature (FUi)",
                      refused.get(POOL_ROWS[0][0], ""))

    def test_overload_unknown_parameter_type(self):
        # a typedef the spelling does not know: the signature is unknown, so refuse
        head = POOL.replace("    virtual void* alloc(unsigned int size, unsigned short align);\n};\nclass igArena",
                            "    virtual void* alloc(unsigned int size, unsigned short align);\n"
                            "    void* alloc(u32 n);\n};\nclass igArena")
        _, refused = run(tree(head, POOL_SRC, POOL_SYMS), rows(POOL_ROWS))
        self.assertIn("signature not known", refused.get(POOL_ROWS[0][0], ""))

    def test_applied_row_base_overload_is_another_virtual(self):
        # an applied row's new name is also a base's member with other parameters: that base's
        # slot is another virtual, so a sibling hierarchy's vfunc84 is not part of the family
        head = ("class igObject { public: virtual void post(); };\n"
                "class igDirEntry : public igObject { public: virtual void post(igObject* file); };\n"
                "class igWindow : public igObject { public: virtual void vfunc84(int* w); };\n")
        syms = ["post__8igObjectFv", "post__10igDirEntryFP8igObject", "vfunc84__8igWindowFPi"]
        pairs = [("vfunc84__10igDirEntryFP8igObject", "post__10igDirEntryFP8igObject")]
        _, refused = run(tree(head, "", syms), rows(pairs, applied=True))
        self.assertEqual(refused, {})
        # the same parameters in the base: one virtual, and the sibling's slot has no row
        same = head.replace("virtual void post();", "virtual void post(igObject* file);")
        _, refused = run(tree(same, "", syms + ["vfunc84__8igObjectFP8igObject"]), rows(pairs, applied=True))
        self.assertNotEqual(refused, {})

    def test_param_sig(self):
        cl = rename.Classes({R / "include" / "t7.h": POOL})
        for params, const, want in (("unsigned int size, unsigned short align", False, "FUiUs"),
                                    ("", True, "CFv"), ("void", False, "Fv"),
                                    ("const char* s, igMemoryPool* pool", False, "FPCcP12igMemoryPool"),
                                    ("igMemoryPool& p, unsigned n", False, "FR12igMemoryPoolUi"),
                                    ("int n = 0", False, None), ("u32 n", False, None)):
            self.assertEqual(rename.param_sig(params, cl, const), want, params)

    def test_typedef_parameters(self):
        # tools8: typedefs from the headers the class's header includes
        types = "typedef unsigned int u32;\ntypedef u32 igUnsignedInt;\ntypedef unsigned short u16;\n"
        for decl, why in (("void* alloc(igUnsignedInt n);", "same signature (FUi)"), ("void* alloc(u16 n);", None)):
            head = '#include "types.h"\n' + POOL.replace(
                "    virtual void* alloc(unsigned int size, unsigned short align);\n};\nclass igArena",
                "    virtual void* alloc(unsigned int size, unsigned short align);\n    " + decl + "\n};\nclass igArena")
            texts = tree(head, POOL_SRC, POOL_SYMS)
            texts[R / "include" / "types.h"] = types
            _, refused = run(texts, rows(POOL_ROWS))
            if why:
                self.assertIn(why, refused.get(POOL_ROWS[0][0], ""))
            else:
                self.assertEqual(refused, {})
        # not included: unknown, refused as before
        texts = tree(POOL.replace("unsigned short align", "u16 align"), POOL_SRC, POOL_SYMS)
        texts[R / "include" / "types.h"] = types
        _, refused = run(texts, rows(POOL_ROWS))
        self.assertIn("signature not known", refused.get(POOL_ROWS[0][0], ""))

    def test_template_parameters(self):
        # tools8: a template class's parameters from the row's instance name
        head = "template <class T> class igTList {\npublic:\n    virtual void vfunc50(int n);\n    void add(T item);\n};\n"
        for inst, why in (("igTList<P8igObject>", None), ("igTList<i>", "same signature (Fi)")):
            old = f"vfunc50__{len(inst)}{inst}Fi"
            _, refused = run(tree(head, "", [old]), rows([(old, old.replace("vfunc50", "add"))]))
            if why:
                self.assertIn(why, refused.get(old, ""))
            else:
                self.assertEqual(refused, {})

    def test_parameter_and_comment_in_base(self):
        # main's merge: vfunc6C__11igLongTimerFv -> reset, igObject has `resetFields(bool reset)`
        # and a comment naming `reset`; neither is a member
        head = ("class igObject {\npublic:\n    /* clears its curves when `reset` is set */\n"
                "    virtual void resetFields(bool reset);\n};\n"
                "class igLongTimer : public igObject {\npublic:\n    virtual void vfunc6C();\n};\n")
        out, refused = run(tree(head, "void igLongTimer::vfunc6C() {}\n", ["vfunc6C__11igLongTimerFv"]),
                           rows([("vfunc6C__11igLongTimerFv", "reset__11igLongTimerFv")]))
        self.assertEqual(refused, {})
        self.assertIn("void igLongTimer::reset() {}", out[R / "src" / "t7.c"])

    def test_parameter_named_like_new_member(self):
        # avname5: igSemaphore 0x7C `vfunc7C(bool wait)` -> `wait`, igVertexArray 0x64 -> `lock`
        head = ("class igSemaphore {\npublic:\n    virtual void vfunc7C(bool wait);\n"
                "    void lockAll(int lock, int n) { if (lock) n = lock; }\n};\n")
        syms = ["vfunc7C__11igSemaphoreFb"]
        out, refused = run(tree(head, "void igSemaphore::vfunc7C(bool wait) {}\n", syms),
                           rows([("vfunc7C__11igSemaphoreFb", "wait__11igSemaphoreFb")]))
        self.assertEqual(refused, {})
        self.assertIn("virtual void wait(bool wait);", out[R / "include" / "t7.h"])
        _, refused = run(tree(head.replace("vfunc7C", "vfunc64"), "", ["vfunc64__11igSemaphoreFb"]),
                         rows([("vfunc64__11igSemaphoreFb", "lock__11igSemaphoreFb")]))
        self.assertEqual(refused, {})
        # a member that really is called that still counts
        other = head.replace("    void lockAll", "    void other() { lock(); }\n    void lockAll")
        _, refused = run(tree(other, "", ["vfunc7C__11igSemaphoreFb"]),
                         rows([("vfunc7C__11igSemaphoreFb", "lock__11igSemaphoreFb")]))
        self.assertIn("already has a member lock", refused.get("vfunc7C__11igSemaphoreFb", ""))
        body = rename.blank_params(head, "lock")
        self.assertEqual(len(body), len(head))
        self.assertNotIn("lock)", body)

    def test_field_of_new_name(self):
        head = POOL.replace("virtual void* alloc(unsigned int size, unsigned short align);", "int alloc;")
        _, refused = run(tree(head, POOL_SRC, POOL_SYMS[:1]), rows(POOL_ROWS))
        self.assertIn("already has a member alloc", refused.get(POOL_ROWS[0][0], ""))


class Kept(unittest.TestCase):
    DOC = ("Uses vfunc44 here.\n<!-- rename: keep -->\n`vfunc44__6igAttrFv` to `clean__6igAttrFv`\n"
           "<!-- rename: end -->\nand vfunc44 again.\n")

    def test_apply_leaves_kept_text(self):
        r = [{"kind": "function", "old": "vfunc44", "new": "clean", "line": 1}]
        out = rename.outside_kept(self.DOC, lambda s: rename.replace_all(s, r))
        self.assertEqual(out, self.DOC.replace("Uses vfunc44", "Uses clean").replace("and vfunc44", "and clean"))

    def test_check_blanks_kept_text(self):
        out = rename.blank_kept(self.DOC)
        self.assertEqual(out.count("\n"), self.DOC.count("\n"))
        self.assertEqual(out.count("vfunc44"), 2)

    def test_unclosed_marker_keeps_the_rest(self):
        self.assertEqual(rename.kept_regions("a rename: keep b"), [(2, 16)])


class FunctionPointerField(unittest.TestCase):
    HEAD = ("typedef struct Obj {\n    int count;\n    void (*onDraw)(struct Obj *, int (*)(int));\n"
            "    unsigned char bits : 4;\n    short pair[2];\n} Obj;\n")
    SRC = "#include \"t7.h\"\nvoid f(Obj *o) { o->onDraw(o, 0); o->count = 1; }\n"

    def test_declarators(self):
        names = [m.group("name") for m in rename.DECLARATOR.finditer(self.HEAD)]
        self.assertEqual([n for n in names if n != "Obj"], ["count", "onDraw", "bits", "pair"])

    def test_field_row_renames_pointer_and_call(self):
        texts = tree(self.HEAD, self.SRC, [])
        todo = [{"kind": "field", "old": "Obj.onDraw", "new": "onRefresh", "line": 1, "applied": False,
                 "bad": None, "unit": None}]
        edits, _left, refused = rename.field_edits(todo, texts)
        self.assertEqual(refused, {})
        self.assertIsNone(todo[0]["bad"])
        per_file = {}
        for p, s, e, new in edits.get(1, ()):
            per_file.setdefault(p, []).append((s, e, new))
        out = {p: rename.apply_edits(t, per_file.get(p, [])) for p, t in texts.items()}
        self.assertIn("void (*onRefresh)(struct Obj *", out[R / "include" / "t7.h"])
        self.assertIn("o->onRefresh(o, 0);", out[R / "src" / "t7.c"])


if __name__ == "__main__":
    unittest.main()
