# fillprobe_gdb.py: GDB script for mwccps2 3.0b52-030722 (sha256 4a9d1289...), loaded by
# tools/fillprobe.py. Logs the delay-slot filler's decisions (0x4c7690) and the post-allocation
# branch optimiser's changes (0x4c6b80) for the functions named by env FILLPROBE_FUNC (substrings,
# "|"-separated) into env FILLPROBE_OUT. Read-only: the breakpoints never change compiler state.
# Layouts: tools/mwdump_profiles/mwcps2-3.0b52-030722.json; edge records {+4 next successor,
# +8 next predecessor, +0xC from, +0x10 to}; instruction +0x34 is the relocation kind
# (4 jal target, 5 %hi, 6 %lo).
import os, struct
import gdb

FUNC = os.environ.get("FILLPROBE_FUNC", "")
OUT = open(os.environ["FILLPROBE_OUT"], "w")
inf = gdb.selected_inferior()
state = {"on": False, "n": 0, "name": ""}


def u32(a): return struct.unpack("<I", bytes(inf.read_memory(a, 4)))[0]
def u16(a): return struct.unpack("<H", bytes(inf.read_memory(a, 2)))[0]
def s16(a): return struct.unpack("<h", bytes(inf.read_memory(a, 2)))[0]
def reg(r): return int(gdb.parse_and_eval("$" + r)) & 0xFFFFFFFF


def cstr(a, n=128):
    b = bytes(inf.read_memory(a, n))
    return b.split(b"\0")[0].decode("latin-1")


def mnem(ins):
    op = u16(ins + 0x28)
    return cstr(u32(0x5A8488 + op * 44))


def desc(ins):
    if not ins:
        return "-"
    ops = []
    for i in range(s16(ins + 0x2A)):
        o = ins + 0x3C + i * 22
        tag, cls, attr = bytes(inf.read_memory(o, 2))[0], bytes(inf.read_memory(o, 2))[1], u16(o + 2)
        if tag == 0:
            ops.append("r%d/c%d/a%x" % (s16(o + 4), cls, attr))
        else:
            ops.append("t%d/a%x" % (tag, attr))
    return "%s[%s] fl=%08x k34=%d" % (mnem(ins), ",".join(ops), u32(ins + 0xC), u32(ins + 0x34))


def npred(b):
    n, e = 0, u32(b + 0xC)
    while e:
        n += 1
        e = u32(e + 8)
    return n


def bidx(b): return u32(b + 0x1C)


def log(s):
    if state["on"]:
        OUT.write(s + "\n")
        OUT.flush()


class BP(gdb.Breakpoint):
    def __init__(self, addr, fn):
        super().__init__("*0x%x" % addr, internal=True)
        self.fn = fn

    def stop(self):
        try:
            self.fn()
        except Exception as e:  # keep the compile running
            OUT.write("ERR %r\n" % (e,))
        return False


def on_codegen():
    arg = u32(reg("esp") + 4)
    rec = u32(arg + 8)
    name = cstr(rec + 10, 256) if rec else "?"
    state["n"] += 1
    state["on"] = any(f in name for f in FUNC.split("|"))
    state["name"] = name
    log("== %d %s" % (state["n"], name))


def on_fill():
    b = u32(reg("esp") + 4)
    t = u32(b + 0x18)
    if not t:
        return
    log("B%d preds=%d tail=%s" % (bidx(b), npred(b), desc(t)))
    # the whole block, for reference
    i = u32(b + 0x14)
    while i:
        log("    %s" % desc(i))
        i = u32(i)


def on_inblock():
    log("  in-block candidate eax=%08x" % reg("eax"))


def on_cond():
    # at 0x4c7848: ebp = target block, edi = fall-through block, [esp]=target head, [esp+4]=ft head
    tb, fb = reg("ebp"), reg("edi")
    log("  target B%d preds=%d head=%s" % (bidx(tb), npred(tb), desc(u32(reg("esp")))))
    log("  fallthru B%d preds=%d head=%s" % (bidx(fb), npred(fb), desc(u32(reg("esp") + 4))))


def res(tag):
    return lambda: log("  %s -> %d" % (tag, reg("eax") & 0xFF))


def on_nop():
    log("  NOP")


BP(0x436B50, on_codegen)
BP(0x4C7690, on_fill)
BP(0x4C773D, on_inblock)
BP(0x4C7848, on_cond)
BP(0x4C7868, res("live(target head)"))
BP(0x4C78E4, res("ftcheck(75e0 target head)"))
BP(0x4C799B, res("ok(72c0 ft head)"))
BP(0x4C79AA, res("live(ft head)"))
BP(0x4C79E3, on_nop)


def cfg_summary(tag):
    def f():
        b, nb, ne = u32(0x5B639C), 0, 0
        while b:
            nb += 1
            ne += npred(b)
            b = u32(b)
        log("STAGE %s blocks=%d pred-edges=%d" % (tag, nb, ne))
    return f


for _name, _addr in [("after-code-selection", 0x436C8D), ("after-macro-expansion-b", 0x436D55),
                     ("before-preallocation-scheduling", 0x436E39), ("after-preallocation-scheduling", 0x436E3E),
                     ("before-register-allocation", 0x436EAB), ("after-register-allocation", 0x436EB0),
                     ("after-prologue-epilogue", 0x4371C6), ("before-postallocation-scheduling", 0x4371EA),
                     ("after-postallocation-scheduling", 0x4371EF), ("after-nop-fill", 0x43722A)]:
    BP(_addr, cfg_summary(_name))

# 0x4c6b80 (per block, run by 0x4c6d60 before prologue/epilogue): which change it made.
# ebp = the block at all three points (at 0x4c6c40 ebp was walked along the successor list,
# so the branch's block is read from the stack argument instead).
def change(kind):
    def f():
        b = u32(reg("esp") + 0x1C)
        log("CHANGE %s in B%d tail=%s" % (kind, bidx(b), desc(u32(b + 0x18)) if u32(b + 0x18) else "-"))
    return f


BP(0x4C6C40, change("branch-to-jump retarget"))
BP(0x4C6C9A, change("jump-to-next removed"))
BP(0x4C6D47, change("successor merged"))

# call sites in CodeGen_Generator between register allocation and prologue/epilogue
for _addr in [0x436EE1, 0x436EFA, 0x436F19, 0x4370DA, 0x4370E3, 0x437102, 0x437114, 0x43713F, 0x437173,
              0x43718D, 0x437193, 0x4371B1, 0x4371C1]:
    BP(_addr, cfg_summary("at-%x" % _addr))
