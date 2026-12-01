"""port_passes.py IN233 IN OUT [dividefix] [padloop] [usefloatacc] [fast_fptosi] [alignlabel [alignlabel_empty] [alignlabel_fill] [alignlabel_slot] [alignlabel_bslot]] [pipeline1] [cprop_imm16 | cprop_int | cprop_zero]: ports 2.3.3-000906's
dividefix, padloop and usefloatacc passes and 2.4's fast_fptosi rule into 2.3-991202-ra_sd-k25-ge-hl
(2.3-991202 + ra_sd, ra_reserved, ge_vreg, hilo_nops), or the same with promote_cmp
(2.3-991202-ra_sd-k25-ge-hl-pc), in a new code section
`.cpat` after .reloc, called from 2.3's pass sequence just before 0x4a6e20 (2.3.3 runs both just before that
function's twin 0x4a96d0). With both passes this makes the game's compiler, 2.3-991202-ra_sd-k25-ge-hl-df-pl
(adopted in cpatch4; tools/download_tools.py runs it and checks the SHA-256 of both inputs and the result).
All four on 2.3-991202-ra_sd-k25-ge-hl make 2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa (cpatch5); on
2.3-991202-ra_sd-k25-ge-hl-pc they make 2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pc, the game's compiler
since cpatch6.
The 2.3.3 code is read from the user's own binary at setup time; none of it is in this file.

- dividefix: 2.3.3's per-block routine 0x4a8d50..0x4a8e5b copied, calls retargeted to 2.3's twins (new
  instruction 0x4936e0 -> 0x4914c0, insert before 0x493aa0 -> 0x491880, insert after 0x493ae0 -> 0x4918c0),
  opcode immediates mapped (div.s 0xf2->0xf0, div.s macro 0x33d->0x333, sqrt.s 0x100->0xfe, sqrt.s macro
  0x351->0x347, rsqrt.s 0x124->0x122, nop 0xba->0xb8, sync.p 0xde->0xdc), its read of the previous block
  (absolute 0x541228) replaced by a second stack argument. The driver is new and position independent: it
  walks 2.3's block list (head 0x50c1b8, from the twin of 2.3.3's 0x4936a0) as 2.3.3's 0x4a8e60 does.
- padloop: 2.3.3's per-loop routines 0x4a8ea0..0x4a8fb5 copied (branch-target helper 0x495ed0 -> 0x493b50),
  run for every loop through 2.3's loop iterator 0x4e85a0 (twin of 2.3.3's 0x4ec3a0). 2.3.3's guards
  (optimisation level >= 3 and a per-function flag) are not reproduced.
- usefloatacc: the 0xD0-byte head of 2.3.3's second fusion core 0x4e92e0 copied (calls 0x4e73b0 -> 0x4e3cd0,
  0x4e8920 -> 0x4e5230, 0x4e8a40 -> 0x4e5340; mul.s 0xb5 -> 0xb3), ending in a jmp to 2.3's core at 0x4e5660;
  2.3's four wrappers 0x4e5870, 0x4e5890, 0x4e58d0, 0x4e58f0 call it (docs/compiler-id.md "Differences 2 and 7").
- fast_fptosi: 2.4's float-to-int check (0x49ebc0) written out for 2.3 (no 2.4 bytes): the seven jumps to 2.3's
  runtime-call path 0x4997e2 go to it first; a float to a 32-bit int becomes cvt.w.s + mfc1.
- alignlabel: 2.3.3's label alignment in loops, written out for 2.3 (no 2.3.3 bytes; cpatch12): a nop before a label
  that a block of loop weight >= 8 falls into when the label would be at 4 mod 8. Hooks: label handler 0x43318e,
  layout 0x4a6f18 (its .reloc entry is cleared), block size 0x30 -> 0x34 (0x491611, 0x49161b). On
  2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh with all five passes it makes the game's compiler since cpatch12,
  2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al.
- alignlabel_empty (with alignlabel; cpatch13): when the block falling into a marked label is empty (the block
  2.3 starts after a call, kept to the layout when a branch-likely copied the label's head), the `nop` is
  appended to that empty block (0x4917e0), where 2.3.3's directive is, instead of being skipped. With all six
  passes it makes 2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al2.
- alignlabel_fill (cpatch13): no pad after a falling block that ends with the nop fill's `nop`.
- alignlabel_slot (cpatch13): no slot fill from the head of a marked fall-through block (call at 0x4a7e87). With
  alignlabel_empty and alignlabel_fill it makes the game's compiler since cpatch13, 2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3.
- pipeline1 (cpatch14): 2.3.3's second-pipeline pass, written out for 2.3 (no 2.3.3 bytes): in each block the
  second and later three-operand mult/multu or divide macro may move to mult1/multu1/div1 (rule in the code). The
  peephole call at 0x433d3c goes through a stub at .cpat+0x600 that runs it first. With alignlabel_slot's set it
  makes the game's compiler since cpatch14, 2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1.
- cprop_imm16 (cpatch15): 2.3's copy and constant propagation (0x4c4cc0, 0x4c53b0) no longer skips a use with
  node flag 0x4000; such a use takes a reaching integer constant in [-32768, 32767] and nothing else. Hooks at
  0x4c50ee, 0x4c5180, 0x4c556d, 0x4c55dd; cave at .cpat+0x800. With pipeline1's set it makes the game's compiler
  since cpatch15, 2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1-cp. cprop_int (any integer constant)
  and cprop_zero (0 only) were scored and are in no build.
- alignlabel_bslot (cpatch13, in no build): a loop label after the empty block that follows b/j/jr gets the mark 1,
  and the slot filler takes nothing from the head of a conditional branch's target with that mark (call at 0x4a7cef).
"""
import struct
import sys

import capstone

SEC_RVA = 0x155000
S = 0x400000 + SEC_RVA


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def secs(d):
    pe = u32(d, 0x3C)
    n = struct.unpack_from("<H", d, pe + 6)[0]
    opt = struct.unpack_from("<H", d, pe + 20)[0]
    out = []
    for i in range(n):
        o = pe + 24 + opt + 40 * i
        out.append((o,) + struct.unpack_from("<IIII", d, o + 8))  # hdr, vsize, rva, rawsize, rawptr
    return pe, opt, out


def off(d, va):
    for o, vs, rva, rs, rp in secs(d)[2]:
        if rva <= va - 0x400000 < rva + rs:
            return rp + va - 0x400000 - rva
    raise ValueError(hex(va))


d233 = open(sys.argv[1], "rb").read()
d = bytearray(open(sys.argv[2], "rb").read())
WANT = set(sys.argv[4:]) or {"dividefix"}
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
CALLS = {0x4936E0: 0x4914C0, 0x493AA0: 0x491880, 0x493AE0: 0x4918C0, 0x495ED0: 0x493B50,
         0x4E73B0: 0x4E3CD0, 0x4E8920: 0x4E5230, 0x4E8A40: 0x4E5340}
IMMS = {0xF2: 0xF0, 0x33D: 0x333, 0x100: 0xFE, 0x351: 0x347, 0x124: 0x122, 0xBA: 0xB8, 0xDE: 0xDC}


def port(a0, a1, at, imms=IMMS):
    """2.3.3's code a0..a1 relocated to `at`: calls outside the range retargeted, immediates mapped."""
    IMMS = imms
    body = bytearray(d233[off(d233, a0):off(d233, a0) + (a1 - a0)])
    for ad, sz, m, ops in cs.disasm_lite(bytes(body), a0):
        o = ad - a0
        if m == "call":
            t = int(ops, 16)
            if not a0 <= t < a1:
                body[o + 1:o + 5] = struct.pack("<i", CALLS[t] - (at + o + 5))
        elif ops == "eax, dword ptr [0x541228]":
            body[o:o + 5] = bytes.fromhex("8b44242090")  # mov eax,[esp+0x20]; nop
        elif m in ("cmp", "push"):
            for k, v in IMMS.items():
                if ops == "0x%x" % k or (m == "cmp" and ops.endswith(", 0x%x" % k)):
                    w = 2 if body[o] == 0x66 else 4
                    body[o + sz - w:o + sz] = v.to_bytes(w, "little")
        elif "ptr [0x" in ops:
            sys.exit("absolute reference left at %#x: %s %s" % (ad, m, ops))
        elif m.startswith("j") and body[o] in (0xE9, 0x0F) and not a0 <= int(ops, 16) < a1:
            sys.exit("jump out of the range at %#x" % ad)
    return body


DRV, PB, PLD, PLW, UFA, FF = S, S + 0x50, S + 0x160, S + 0x180, S + 0x2A0, S + 0x380
sec = bytearray(0x400)
drv = bytearray(bytes.fromhex("53 56"))                          # push ebx; push esi
if "dividefix" in WANT:
    sec[PB - S:PB - S + 0x10B] = port(0x4A8D50, 0x4A8E5B, PB)
    drv += bytes.fromhex("31f6 e800000000 58")                   # xor esi,esi; call/pop: eax = S+9
    drv += bytes.fromhex("8b98") + struct.pack("<i", 0x50C1B8 - (S + 9))  # mov ebx,[eax+head]
    drv += bytes.fromhex("85db 74 24")                           # test ebx,ebx; je done
    loop = len(drv)
    drv += bytes.fromhex("66837b2c00 74 15")                     # cmp word [ebx+0x2c],0; je skip
    drv += bytes.fromhex("0fb7432e 2500400000 75 0a")            # movzx eax,[ebx+0x2e]; and 0x4000; jne skip
    drv += bytes.fromhex("56 53 e8") + struct.pack("<i", PB - (S + len(drv) + 7))  # push esi; push ebx; call
    drv += bytes.fromhex("83c408")                               # add esp,8
    skip = len(drv)
    drv += bytes.fromhex("89de 8b1b 85db 75")                    # mov esi,ebx; mov ebx,[ebx]; test; jne loop
    drv += bytes([(loop - (len(drv) + 1)) & 0xFF])
    assert drv[0x13] == 0x24 and 0x14 + 0x24 == len(drv)
    assert drv[loop + 6] == skip - (loop + 7) and drv[loop + 17] == skip - (loop + 18)
if "padloop" in WANT:
    sec[PLW - S:PLW - S + 0x115] = port(0x4A8EA0, 0x4A8FB5, PLW)
    pl = bytearray(bytes.fromhex("e800000000 58 05") + struct.pack("<i", PLW - (PLD + 5)))  # eax = PLW
    pl += bytes.fromhex("50 e8") + struct.pack("<i", 0x4E85A0 - (PLD + len(pl) + 6))      # push eax; call iterator
    pl += bytes.fromhex("59 c3")                                  # pop ecx; ret
    sec[PLD - S:PLD - S + len(pl)] = pl
    # 2.3.3 skips padloop when the pass sequence's byte argument [esp+0x30] is set (2.3's frame is the
    # same there: 0x43417b reads it as 2.3.3's 0x435dba does); here it is [esp+0x3c] after the call and
    # the two pushes. Without this guard the asm-function compiles of the full build crash.
    drv += bytes.fromhex("807c243c00 7505")                      # cmp byte [esp+0x3c],0; jne over the call
    drv += bytes.fromhex("e8") + struct.pack("<i", PLD - (S + len(drv) + 5))
drv += bytes.fromhex("5e 5b e9") + struct.pack("<i", 0x4A6E20 - (S + len(drv) + 7))
assert len(drv) <= 0x50
sec[0:len(drv)] = drv
for a0, n in ((S, len(drv)), (PLD, 0x14)):
    for ad, sz, m, ops in cs.disasm_lite(bytes(sec[a0 - S:a0 - S + n]), a0):
        print("   %08x %-6s %s" % (ad, m, ops))

h = off(d, 0x43410C)  # hook: call 0x4a6e20 in 2.3's pass sequence -> call the driver
assert d[h] == 0xE8 and struct.unpack_from("<i", d, h + 1)[0] == 0x4A6E20 - 0x434111
d[h + 1:h + 5] = struct.pack("<i", S - 0x434111)

if "usefloatacc" in WANT:
    # 2.3.3's second add.s/sub.s fusion core 0x4e92e0, whose head (to 0x4e93b0) is new; its tail is the twin
    # of 2.3's core 0x4e55b0 from 0x4e5660, so the copied head jumps there. mul.s is 0xb5 in 2.3.3, 0xb3 in 2.3.
    sec[UFA - S:UFA - S + 0xD0] = port(0x4E92E0, 0x4E93B0, UFA, {0xB5: 0xB3})
    sec[UFA - S + 0xD0:UFA - S + 0xD5] = b"\xe9" + struct.pack("<i", 0x4E5660 - (UFA + 0xD5))
    for w in (0x4E5870, 0x4E5890, 0x4E58D0, 0x4E58F0):  # 2.3's twins of 2.3.3's wrappers that call 0x4e92e0
        c = off(d, w + 0x14)
        assert d[c] == 0xE8 and struct.unpack_from("<i", d, c + 1)[0] == 0x4E55B0 - (w + 0x19)
        d[c + 1:c + 5] = struct.pack("<i", UFA - (w + 0x19))

if "fast_fptosi" in WANT:
    # 2.4's fast_fptosi (on): a float-to-int conversion to a 32-bit int becomes cvt.w.s and mfc1 instead of a
    # call to fptosi. 2.4's lowering checks its pragma at 0x49ebc0, where the seven conversion cases that 2.3
    # sends straight to its runtime-call path 0x4997e2 jump; this is that check written for 2.3 (no 2.4 code
    # is copied): source not double (0x42dd70, 2.4's 0x42f600), result kind 0xd or a 4-byte int, then
    # 0x485940 (2.4's 0x48a630) with cvt.w.s (0x73) and 0x487820 (2.4's 0x48c810, mfc1), each result copied
    # to the expression (0x22 bytes in 2.3), and 2.3's epilogue 0x4997d7.
    code = bytearray()

    def rel(op, tgt):
        code.extend(op)
        code.extend(struct.pack("<i", tgt - (FF + len(code) + 4)))

    rel(b"\x57\xe8", 0x42DD70)                                  # push edi; call is_double
    code += bytes.fromhex("59 84c0")                             # pop ecx; test al,al
    j1 = len(code); code += bytes(6)                             # jne slow
    code += bytes.fromhex("807e060d 7400")                       # cmp byte [esi+6],0xd; je fast
    jf = len(code) - 1
    code += bytes.fromhex("803e02")                              # cmp byte [esi],2
    j2 = len(code); code += bytes(6)                             # jne slow
    code += bytes.fromhex("837e0204")                            # cmp dword [esi+2],4
    j3 = len(code); code += bytes(6)                             # jne slow
    code[jf] = len(code) - (jf + 1)
    copy = bytes.fromhex("89ef 89e6 b908000000 f3a5 66a5")       # mov edi,ebp; mov esi,esp; 8 dwords + 1 word
    code += bytes.fromhex("83ec24 6a01 55 6a73 8d44240c 50")     # sub esp,0x24; push 1; push ebp; push 0x73; lea; push
    rel(b"\xe8", 0x485940)
    code += bytes.fromhex("83c410") + copy
    code += bytes.fromhex("55 8d442404 50")                      # push ebp; lea eax,[esp+4]; push eax
    rel(b"\xe8", 0x487820)
    code += bytes.fromhex("59 59") + copy + bytes.fromhex("83c424")
    rel(b"\xe9", 0x4997D7)                                       # 2.3's epilogue (add esp,0x460; pop x4; ret)
    slow = len(code)
    rel(b"\xe9", 0x4997E2)
    for j in (j1, j2, j3):
        code[j:j + 6] = b"\x0f\x85" + struct.pack("<i", slow - (j + 6))
    assert FF - S + len(code) <= len(sec)
    sec[FF - S:FF - S + len(code)] = code
    for a in (0x498E67, 0x498E7C, 0x499311, 0x499320, 0x49932A, 0x49948E, 0x49949D):
        c = off(d, a)
        assert d[c] == 0x0F and d[c + 1] in (0x84, 0x85) and struct.unpack_from("<i", d, c + 2)[0] == 0x4997E2 - (a + 6)
        d[c + 2:c + 6] = struct.pack("<i", FF - (a + 6))
    for ad, sz, m, ops in cs.disasm_lite(bytes(code), FF):
        print("   %08x %-6s %s" % (ad, m, ops))

if "alignlabel" in WANT:
    # 2.3.3's label alignment in loops (kd33; docs/compiler-id.md "Label alignment port (cpatch12)"). 2.3.3's IR
    # label handler 0x434cf0 emits `p2alignl 3` (0x4957d0) at the end of the block that falls into a new label
    # when that block's loop weight (+0x28) is at least 8, and its layout 0x4a97a0 turns the directive into
    # `nop` words until the address is 0 mod 8. 2.3 has neither the opcode nor the layout case, so no 2.3.3
    # code is copied: the label handler's twin 0x433170 marks the label's new block (a word +0x30 holding the
    # block's own address; 2.3's blocks, made only by 0x491610, grow from 0x30 to 0x34 bytes, zero-filled),
    # and 2.3's layout 0x4a6ef0, before it gives a marked block its address, appends a `nop` (0xb8) to the
    # previous block when the address is 4 mod 8. Not reproduced: 2.3.3's -O4,s guard ([0x557c4d]; every
    # unit built with this compiler uses -O4,p) and the directive's own place in the falling block.
    EMPTY = "alignlabel_empty" in WANT
    FILL = "alignlabel_fill" in WANT
    SLOT = "alignlabel_slot" in WANT
    BSLOT = "alignlabel_bslot" in WANT
    while len(sec) < 0x600:  # raw size stays a multiple of the file alignment (0x200)
        sec.append(0)
    AL = S + 0x400
    code = bytearray()

    def rel(op, tgt):
        code.extend(op)
        code.extend(struct.pack("<i", tgt - (AL + len(code) + 4)))

    def glob(op, g, base):
        code.extend(op)
        code.extend(struct.pack("<i", g - base))

    # LH: called by 0x433170 in place of its call to the block binder 0x4916f0 (argument: the label).
    code += bytes.fromhex("e800000000 58")                       # call/pop: eax = AL+5
    base = AL + 5
    glob(b"\x8b\x88", 0x50C604, base)                            # mov ecx,[current block]
    # edx = 1 when the falling block's weight is at least 8, except for an empty block after an unconditional
    # jump (b 0x39, j 0x3a, jr 0x3b): 2.3.3's directive goes into that unreachable block, which is dropped.
    lh = len(code)
    code += bytes.fromhex("31d2 85c9 7400"); l1 = [len(code) - 1]
    code += bytes.fromhex("6683792c00 7500"); w = [len(code) - 1]
    code += bytes.fromhex("8b5104 85d2 7400"); w.append(len(code) - 1)
    code += bytes.fromhex("8b5218 85d2 7400"); w.append(len(code) - 1)
    if BSLOT:
        code += bytes.fromhex("0fb75220 83ea39 83fa02 ba00000000 7600"); ab = len(code) - 1
    else:
        code += bytes.fromhex("0fb75220 83ea39 83fa02 ba00000000 7600"); l1.append(len(code) - 1)
    for k in w:
        code[k] = len(code) - (k + 1)
    code += bytes.fromhex("31d2 83792808 0f9dc2")
    if BSLOT:
        # alignlabel_bslot (cpatch13, experiment): after an empty block that follows b/j/jr, edx = 2 when the
        # weight is at least 8, and the label's block gets the mark 1 (no pad; the slot filler reads it).
        code += bytes.fromhex("eb00"); l1.append(len(code) - 1)
        code[ab] = len(code) - (ab + 1)
        code += bytes.fromhex("31d2 83792808 0f9dc2 01d2")
    for k in l1:
        code[k] = len(code) - (k + 1)
    code += bytes.fromhex("52 50 ff74240c")                      # push edx; push eax; push label
    rel(b"\xe8", 0x4916F0)                                       # bind the label (new block if needed)
    if BSLOT:
        code += bytes.fromhex("59 58 5a 85d2 7416")              # pop; pop base; pop edx; je ret
        glob(b"\x8b\x88", 0x50C604, base)                        # mov ecx,[current block] (the label's)
        code += bytes.fromhex("83fa02 7508 c7413001000000 c3")   # edx 2: mov dword [ecx+0x30],1; ret
        code += bytes.fromhex("894930 c3")                       # mov [ecx+0x30],ecx; ret
    else:
        code += bytes.fromhex("59 58 5a 85d2 7409")              # pop; pop base; pop edx; je ret
        glob(b"\x8b\x88", 0x50C604, base)                        # mov ecx,[current block] (the label's)
        code += bytes.fromhex("894930 c3")                       # mov [ecx+0x30],ecx; ret
    LAY = AL + len(code)
    # LAY: called by 0x4a6ef0 at 0x4a6f18 in place of `mov eax,[0x502178]`; edi is the block to place.
    code += bytes.fromhex("e800000000 5a 52")                    # edx = LAY+5; push edx
    base = LAY + 5
    j = []
    jn = []  # near jumps to the exit (the body is longer than a short jump reaches)
    code += bytes.fromhex("397f30 0f8500000000"); jn.append(len(code) - 4)  # marked?
    code += bytes.fromhex("8b4704 85c0 0f8400000000"); jn.append(len(code) - 4)  # previous block
    code += bytes.fromhex("3938 0f8500000000"); jn.append(len(code) - 4)  # whose next is this one
    glob(b"\x8b\x8a", 0x502178, base)                            # mov ecx,[address]
    glob(b"\x2b\x8a", 0x50A93C, base)                            # sub ecx,[function start]
    # A `nop` that ends the block (not a delay slot) is the nop fill's, after a block-end load: in 2.3.3 it
    # comes after the directive, so the address is taken before it (func_0033AEB0's loop test).
    code += bytes.fromhex("8b5018 85d2 7400")                    # mov edx,[eax+0x18] (last)
    je_empty = len(code) - 1
    if not EMPTY:
        j.append(je_empty)
    if FILL:
        # alignlabel_fill (cpatch13, experiment): a falling block that ends with the nop fill's `nop` gets no pad.
        code += bytes.fromhex("66817a20b800 750b f6420f40 7505 e900000000"); jn.append(len(code) - 4)
    else:
        code += bytes.fromhex("66817a20b800 7509 f6420f40 7503 83e904")  # a nop, not flagged: ecx -= 4
    code += bytes.fromhex("f6c104 7400"); j.append(len(code) - 1)          # 4 mod 8?
    # 2.3's layout and its encoder put a block's instruction flagged 0x40000000 (the delay slot) after all the
    # others, so the `nop` would land in the slot: that instruction is moved to the end of the list instead
    # and its flag cleared (its address is already given), and the `nop` follows it.
    code += bytes.fromhex("8b4814")                              # mov ecx,[eax+0x14] (first)
    find = len(code)
    code += bytes.fromhex("85c9 7400"); nf = len(code) - 1      # none flagged: nothing to move
    code += bytes.fromhex("f6410f40 7504 8b09")                  # test byte [ecx+0xf],0x40; jne found; next
    code += bytes([0xEB, (find - (len(code) + 2)) & 0xFF])
    code += bytes.fromhex("3b4818 7400"); cl = len(code) - 1    # found: already last?
    code += bytes.fromhex("50 51 51")                            # push block; push ins; push ins
    rel(b"\xe8", 0x491830)                                       # unlink it
    code += bytes.fromhex("59 8b0c24 8b442404 51 ff7018")       # push ins; push block's last
    rel(b"\xe8", 0x4918C0)                                       # insert it after the last
    code += bytes.fromhex("83c408 59 58")
    code[cl] = len(code) - (cl + 1)
    code += bytes.fromhex("80610fbf")                            # and byte [ecx+0xf],0xbf
    code[nf] = len(code) - (nf + 1)
    code += bytes.fromhex("8b4018 85c0 7400"); j.append(len(code) - 1)     # its last instruction
    code += bytes.fromhex("50 68b8000000")                       # push last; push nop
    rel(b"\xe8", 0x4914C0)                                       # new instruction
    code += bytes.fromhex("59 50 ff742404")                      # pop; push new; push last
    rel(b"\xe8", 0x4918C0)                                       # insert after the last
    code += bytes.fromhex("59")                                  # pop (new stays as the argument)
    rel(b"\xe8", 0x4A6E80)                                       # give it its address
    code += bytes.fromhex("59 59")
    if EMPTY:
        # alignlabel_empty (cpatch13): the falling block is empty. The label handler sees the empty block that
        # follows a call (a call ends 2.3's block) as the falling block; 2.3.3 puts its directive there, so the
        # `nop` goes into that block, which has its address already (the label's, before the `nop`).
        code += bytes.fromhex("eb00"); j.append(len(code) - 1)          # jmp out
        code[je_empty] = len(code) - (je_empty + 1)
        code += bytes.fromhex("f6c104 7400"); j.append(len(code) - 1)  # 4 mod 8?
        code += bytes.fromhex("50 68b8000000")                       # push block; push nop
        rel(b"\xe8", 0x4914C0)                                       # new instruction
        code += bytes.fromhex("59 59 50 51")                         # pop; pop block; push new; push block
        rel(b"\xe8", 0x4917E0)                                       # append it to the block
        code += bytes.fromhex("59")                                  # pop (new stays as the argument)
        rel(b"\xe8", 0x4A6E80)                                       # give it its address
        code += bytes.fromhex("59")
    out = len(code)
    for k in j:
        assert out - (k + 1) < 0x80
        code[k] = out - (k + 1)
    for k in jn:
        code[k:k + 4] = struct.pack("<i", out - (k + 4))
    code += bytes.fromhex("5a")                                  # pop edx
    glob(b"\x8b\x82", 0x502178, base)                            # mov eax,[address]
    code += bytes.fromhex("c3")
    if SLOT:
        # alignlabel_slot (cpatch13, experiment): the slot filler 0x4a7b30 does not move the first instruction of
        # a conditional branch's fall-through block into the slot when that block is marked (2.3.3's directive
        # sits between them). At 0x4a7e87 `cmp dword [esp+4],0` (then `je 0x4a7f00`, the nop slot) becomes a
        # call here; ebp is the fall-through block. Returns with ZF set to refuse.
        SL = AL + len(code)
        code += bytes.fromhex("396d30 7406 837c240800 c3 39c0 c3")
        c = off(d, 0x4A7E87)
        assert d[c:c + 7] == bytes.fromhex("837c240400 7472")
        d[c:c + 5] = b"\xe8" + struct.pack("<i", SL - 0x4A7E8C)
    if BSLOT:
        # The slot filler 0x4a7b30 takes no instruction from the head of a conditional branch's target that has
        # the mark 1: at 0x4a7cef `mov eax,[esp]; mov eax,[eax+0x14]` (the target's first instruction) becomes a
        # call here that returns 0 for such a target, so the filler goes on to the fall-through or a nop.
        BS = AL + len(code)
        code += bytes.fromhex("8b442404 83783001 7503 31c0 c3 8b4014 c3")
        c = off(d, 0x4A7CEF)
        assert d[c:c + 6] == bytes.fromhex("8b0424 8b4014")
        d[c:c + 6] = b"\xe8" + struct.pack("<i", BS - 0x4A7CF4) + b"\x90"
    assert len(code) <= 0x200
    sec[AL - S:AL - S + len(code)] = code
    for ad, sz, m, ops in cs.disasm_lite(bytes(code), AL):
        print("   %08x %-6s %s" % (ad, m, ops))
    c = off(d, 0x43318E)  # label handler: call 0x4916f0 -> LH
    assert d[c] == 0xE8 and struct.unpack_from("<i", d, c + 1)[0] == 0x4916F0 - 0x433193
    d[c + 1:c + 5] = struct.pack("<i", AL - 0x433193)
    c = off(d, 0x4A6F18)  # layout: mov eax,[0x502178] -> call LAY
    assert d[c:c + 5] == bytes.fromhex("a178215000")
    d[c:c + 5] = b"\xe8" + struct.pack("<i", LAY - 0x4A6F1D)
    # The replaced instruction's address word (0x4a6f19) has a base relocation; the loader would add the image's
    # displacement to the call's offset, so that entry becomes an IMAGE_REL_BASED_ABSOLUTE (skipped) one.
    pe_, opt_, ss_ = secs(d)
    rl = struct.unpack_from("<I", d, pe_ + 24 + 96 + 5 * 8)[0]  # data directory 5: base relocations (RVA)
    rsz = struct.unpack_from("<I", d, pe_ + 24 + 96 + 5 * 8 + 4)[0]
    p, hits = off(d, 0x400000 + rl), 0
    end = p + rsz
    while p < end:
        page, bsz = struct.unpack_from("<II", d, p)
        for e in range(p + 8, p + bsz, 2):
            w = struct.unpack_from("<H", d, e)[0]
            if w >> 12 == 3 and page + (w & 0xFFF) == 0x4A6F19 - 0x400000:
                struct.pack_into("<H", d, e, 0)
                hits += 1
        p += bsz
    assert hits == 1
    for a in (0x491611, 0x49161B):  # block size 0x30 -> 0x34 (allocation and zero fill)
        c = off(d, a)
        assert d[c:c + 2] == b"\x6a\x30"
        d[c + 1] = 0x34

if "pipeline1" in WANT:
    # 2.3.3's pipeline1 pass (kd22; docs/compiler-id.md "Second pipeline (cpatch14)"), written out for 2.3 from
    # its description (no 2.3.3 bytes). 2.3 has the opcodes (mult1 0x1d5, multu1 0x1d6, div1 0x1a6, divu1 0x1a7,
    # the div1 macro 0x3e9) but no pass that selects them. Per block, the first three-operand mult/multu
    # (0x1ae, 0x1af) or divide macro (0x3e8) stays on pipe 0; a later one moves to pipe 1 when a source operand
    # comes from a pipe-1 instruction, or when neither comes from a multiply or divide and nothing has moved in
    # the block yet. The two-operand mult (0xb4) is not touched. 2.3.3 first stores each use's last definition
    # in the operand (+6); here the definition is found by a forward scan of the block when needed, so no
    # operand field is written. Moving changes HI/LO operands (class 2) from register 0 to 1; the scan matches
    # class 2 on any register, which is what 2.3.3's links (made before any move) see. Run between coalescing
    # and the peephole: the peephole call at 0x433d3c goes to a stub that runs the pass, then the peephole.
    while len(sec) < 0x800:
        sec.append(0)
    P1 = S + 0x600
    code = bytearray()
    labels, fix = {}, []

    def a(hx):
        code.extend(bytes.fromhex(hx))

    def L(n):
        labels[n] = len(code)

    def j8(op, n):  # short jump to a label
        a(op)
        code.append(0)
        fix.append((len(code) - 1, n, 1))

    def c32(op, n):  # rel32 call/jmp to a label
        a(op)
        code.extend(bytes(4))
        fix.append((len(code) - 4, n, 4))

    def abs32(op, tgt):  # rel32 call/jmp to a compiler address
        a(op)
        code.extend(struct.pack("<i", tgt - (P1 + len(code) + 4)))

    # HOOK: in place of `call 0x49ed50` (the peephole; its argument stays where it was).
    L("hook")
    c32("e8", "drv")
    abs32("e9", 0x49ED50)
    # DRV: every block in the function's list (head [0x50c1b8], next at +0).
    L("drv")
    a("53 e800000000 58")                     # push ebx; call/pop: eax = here
    base = P1 + len(code) - 1
    a("8b98"); code.extend(struct.pack("<i", 0x50C1B8 - base))  # mov ebx,[head]
    L("dl")
    a("85db"); j8("74", "dd")                 # test ebx,ebx; je done
    a("53"); c32("e8", "walk"); a("59")       # walk(block)
    a("8b1b"); j8("eb", "dl")                 # mov ebx,[ebx]; jmp
    L("dd")
    a("5b c3")
    # WALK(block): ebx block, esi instruction, edi state (-1 none seen, 0 none moved, 1 moved).
    L("walk")
    a("53 56 57 55 8b5c2414 8b7314 83cfff")
    L("wl")
    a("85f6"); j8("74", "wd")                 # no more instructions
    a("0fb74620")                             # movzx eax,word [esi+0x20] (opcode)
    a("3de8030000"); j8("74", "wm")           # divide macro
    a("3dae010000"); j8("74", "wm")           # mult
    a("3daf010000"); j8("75", "wn")           # multu
    L("wm")
    a("85ff"); j8("7d", "ws")                 # not the first?
    a("31ff"); j8("eb", "wn")                 # the first stays on pipe 0
    L("ws")
    a("8d4642 50 56 53"); c32("e8", "cls"); a("83c40c 89c5")   # ebp = cls(block, ins, source 1)
    a("8d4650 50 56 53"); c32("e8", "cls"); a("83c40c")        # eax = cls(block, ins, source 2)
    a("83fd01"); j8("74", "wv")               # a source from pipe 1: move
    a("83f801"); j8("74", "wv")
    a("21e8 83f8ff"); j8("75", "wn")          # a source from a pipe-0 multiply or divide: stay
    a("85ff"); j8("75", "wn")                 # neither: move if nothing has moved yet
    L("wv")
    a("56"); c32("e8", "mv"); a("59 bf01000000")
    L("wn")
    a("8b36"); j8("eb", "wl")
    L("wd")
    a("5d 5f 5e 5b c3")
    # CLS(block, ins, operand): -1 when the operand has no definition before ins in the block, 0 when it comes
    # from a pipe-0 multiply or divide, 1 from a pipe-1 one; otherwise the first non-negative answer for the
    # defining instruction's own register uses. Operands: 14 bytes from +0x34, count at +0x22; byte 0 kind (0 a
    # register), byte 1 class, word 2 flags (1 use, 2 definition), word 4 register.
    L("cls")
    a("53 56 57 55 8b54241c 31ed 8b742414 8b7614")
    L("c1")
    a("3b742418"); j8("74", "c1d")            # reached ins
    a("85f6"); j8("74", "c1d")
    a("8d7e34 0fbf4e22")
    L("c2")
    a("49"); j8("78", "c2d")
    a("803f00"); j8("75", "cn")               # a register
    a("f6470202"); j8("74", "cn")             # defined
    a("8a4701 3a4201"); j8("75", "cn")        # same class
    a("3c02"); j8("74", "ch")                 # HI/LO: any register
    a("668b4704 663b4204"); j8("75", "cn")    # same register
    L("ch")
    a("89f5")                                 # last definition so far
    L("cn")
    a("83c70e"); j8("eb", "c2")
    L("c2d")
    a("8b36"); j8("eb", "c1")
    L("c1d")
    a("83c8ff 85ed"); j8("74", "cr")          # none: -1
    a("0fb74d20 31c0")
    a("81f9ae010000"); j8("74", "cr")         # mult, multu, divide macro: 0
    a("81f9af010000"); j8("74", "cr")
    a("81f9e8030000"); j8("74", "cr")
    a("40")
    a("81f9d5010000"); j8("74", "cr")         # mult1, multu1, div1, divu1, div1 macro: 1
    a("81f9d6010000"); j8("74", "cr")
    a("81f9a6010000"); j8("74", "cr")
    a("81f9a7010000"); j8("74", "cr")
    a("81f9e9030000"); j8("74", "cr")
    a("8d7d34 0fbf5d22")
    L("c3")
    a("4b"); j8("78", "cx")
    a("803f00"); j8("75", "c3n")
    a("f6470201"); j8("74", "c3n")            # a register use
    a("57 55 ff74241c"); c32("e8", "cls"); a("83c40c")
    a("85c0"); j8("7d", "cr")
    L("c3n")
    a("83c70e"); j8("eb", "c3")
    L("cx")
    a("83c8ff")
    L("cr")
    a("5d 5f 5e 5b c3")
    # MV(ins): the opcode to its pipe-1 twin, HI/LO register 0 to 1.
    L("mv")
    a("8b4c2404 668b4120")
    a("663dae01"); j8("75", "m2")
    a("66c74120d501"); j8("eb", "mo")
    L("m2")
    a("663daf01"); j8("75", "m3")
    a("66c74120d601"); j8("eb", "mo")
    L("m3")
    a("66c74120e903")
    L("mo")
    a("8d5134 0fbf4122")
    L("ml")
    a("48"); j8("78", "mr")
    a("807a0102"); j8("75", "mn")
    a("803a00"); j8("75", "mn")
    a("66837a0400"); j8("75", "mn")
    a("66c742040100")
    L("mn")
    a("83c20e"); j8("eb", "ml")
    L("mr")
    a("c3")
    for at, n, sz in fix:
        r = labels[n] - (at + sz)
        if sz == 1:
            assert -0x80 <= r < 0x80, n
            code[at] = r & 0xFF
        else:
            code[at:at + 4] = struct.pack("<i", r)
    assert len(code) <= 0x200
    sec[P1 - S:P1 - S + len(code)] = code
    for ad, sz, m, ops in cs.disasm_lite(bytes(code), P1):
        print("   %08x %-6s %s" % (ad, m, ops))
    c = off(d, 0x433D3C)  # the peephole call -> HOOK
    assert d[c] == 0xE8 and struct.unpack_from("<i", d, c + 1)[0] == 0x49ED50 - 0x433D41
    d[c + 1:c + 5] = struct.pack("<i", P1 + labels["hook"] - 0x433D41)

CPROP = [w for w in ("cprop_int", "cprop_zero", "cprop_imm16") if w in WANT]
if CPROP:
    # Copy and constant propagation into a use whose node has flag 0x4000 (docs/compiler-study-kd3.md,
    # docs/compiler-id.md "Constants into flagged uses (cpatch15)"). 2.3's IRO_CopyAndConstantPropagation
    # (0x4c4cc0) and the pass after it (0x4c53b0) skip such a use outright (`and eax,0x4000; jne` at 0x4c50e9 and
    # 0x4c5568); 2.3.3 dropped the test. Here the use goes on to the copy lookup, and when the reaching copy is
    # found, a flagged use takes it only if the copy's source is an operand node (type 1) holding an integer
    # constant (ENode type 0x32; value at +0x14, high word first): with cprop_int any value, with cprop_zero
    # only 0, with cprop_imm16 (the build's) a value in [-32768, 32767]. Any other copy ends the use as the
    # skip did. No 2.3.3 bytes.
    assert len(CPROP) == 1
    while len(sec) < 0xA00:
        sec.append(0)
    CP = S + 0x800
    code = bytearray()

    def jto(op, tgt):  # rel32 jump to a compiler address
        code.extend(bytes.fromhex(op))
        code.extend(struct.pack("<i", tgt - (CP + len(code) + 4)))

    def cave(node, skip, other, take):
        # node: bytes that load the use node into ecx; skip: the pass's end of this use; other: the pass's
        # path for a copy whose source is not an operand; take: its path for an operand source.
        at = CP + len(code)
        code.extend(bytes.fromhex("8b4508"))          # mov eax,[ebp+8]  (the copy's source node)
        code.extend(bytes.fromhex(node))
        code.extend(bytes.fromhex("f6410340"))        # test byte [ecx+3],0x40  (flag 0x4000)
        code.extend(bytes.fromhex("7400"))            # jz plain
        jz = len(code) - 1
        code.extend(bytes.fromhex("803801"))          # cmp byte [eax],1
        jto("0f85", skip)
        code.extend(bytes.fromhex("8b481a 803932"))       # mov ecx,[eax+0x1a]; cmp byte [ecx],0x32
        jto("0f85", skip)
        if CPROP[0] == "cprop_zero":
            code.extend(bytes.fromhex("8b5114 0b5118"))   # mov edx,[ecx+0x14]; or edx,[ecx+0x18]  (value 0)
            jto("0f85", skip)
        if CPROP[0] == "cprop_imm16":
            code.extend(bytes.fromhex("8b5118 81c200800000 81faffff0000"))  # lo + 0x8000 <= 0xffff
            jto("0f87", skip)
            code.extend(bytes.fromhex("8b5118 c1fa1f 3b5114"))  # hi == lo's sign
            jto("0f85", skip)
        jto("e9", take)
        code[jz] = len(code) - (jz + 1)
        code.extend(bytes.fromhex("803801"))          # plain: the replaced test
        jto("0f85", other)
        jto("e9", take)
        return at

    for test, hook, node, skip, other, take in (
            (0x4C50EE, 0x4C5180, "8b4c2404", 0x4C5280, 0x4C5220, 0x4C518C),   # the use node at [esp+4]
            (0x4C556D, 0x4C55DD, "89d9", 0x4C57AD, 0x4C5690, 0x4C55E9)):      # the use node in ebx
        c = off(d, test)  # jne skip -> nops
        assert d[c:c + 2] == b"\x0f\x85" and struct.unpack_from("<i", d, c + 2)[0] == skip - (test + 6)
        d[c:c + 6] = b"\x90" * 6
        c = off(d, hook)  # mov eax,[ebp+8]; cmp byte [eax],1; jne other -> jmp cave
        assert d[c:c + 8] == bytes.fromhex("8b4508 803801 0f85")
        assert struct.unpack_from("<i", d, c + 8)[0] == other - (hook + 12)
        at = cave(node, skip, other, take)
        d[c:c + 12] = b"\xe9" + struct.pack("<i", at - (hook + 5)) + b"\x90" * 7
    assert len(code) <= 0x200
    sec[CP - S:CP - S + len(code)] = code
    for ad, sz, m, ops in cs.disasm_lite(bytes(code), CP):
        print("   %08x %-6s %s" % (ad, m, ops))

pe, opt, ss = secs(d)  # new section after .reloc
n = len(ss)
last = ss[-1]
assert last[2] + ((last[1] + 0xFFF) & ~0xFFF) <= SEC_RVA
hdr = pe + 24 + opt + 40 * n
assert hdr + 40 <= min(s[4] for s in ss if s[4]) and d[hdr:hdr + 40] == bytes(40)
rawptr = len(d)
assert rawptr % 0x200 == 0
d[hdr:hdr + 40] = b".cpat\0\0\0" + struct.pack("<IIIIIIHHI", len(sec), SEC_RVA, len(sec), rawptr, 0, 0, 0, 0, 0x60000020)
struct.pack_into("<H", d, pe + 6, n + 1)
struct.pack_into("<I", d, pe + 24 + 56, SEC_RVA + 0x1000)  # SizeOfImage
d += sec
open(sys.argv[3], "wb").write(d)
print("wrote", sys.argv[3], sorted(WANT))
