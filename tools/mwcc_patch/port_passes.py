"""port_passes.py IN233 IN OUT [dividefix] [padloop] [usefloatacc] [fast_fptosi]: ports 2.3.3-000906's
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
