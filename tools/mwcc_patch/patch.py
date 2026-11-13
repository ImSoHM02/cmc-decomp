"""Apply named, documented byte patches to a public Metrowerks CodeWarrior PS2 compiler.

The script contains no compiler bytes beyond the few it checks and replaces. It reads a
public build you already have, checks its SHA-256, applies the patches you name and writes
the result to a new path. See README.md for what each patch does and why. The game's compiler
uses ra_sd, ra_reserved, ge_vreg, hilo_nops and promote_cmp_rel on 2.3-991202 (2.3-991202-ra_sd-k25-ge-hl-pcrel, cpatch7),
then port_passes.py's dividefix, padloop, usefloatacc and fast_fptosi (cpatch6).

    python -I tools/mwcc_patch/patch.py --base 2.4-001213 --in mwccps2.exe --out OUT/mwccps2.exe ra_sd
    python -I tools/mwcc_patch/patch.py --list
"""
import argparse
import hashlib
import struct
import sys


def rel32(frm, to):
    """Bytes of a 32-bit relative displacement for an instruction that ends at `frm`."""
    return struct.pack("<i", to - frm)


def jmp(at, to):
    """`jmp to` (e9 rel32) placed at `at`."""
    return b"\xe9" + rel32(at + 5, to)


def h(s):
    return bytes.fromhex(s)


# Each patch: name -> (reason, [(va, old bytes, new bytes), ...]).
# `va` is the virtual address in the compiler image (base 0x400000); the file offset is
# derived from the section table and printed by --list.

# ---------------------------------------------------------------------------------------
# 2.3-991202 (decomp.me ps2_compilers bundle, mwccmips.exe)
# The callee-saved GPR save/restore routine at 0x49f5xx walks registers 31..0 and emits
# each save with the opcode held in [esp+4]: 0x1a5 (sq) on save, 0x1a4 (lq) on restore.
# ra_sd diverts the push of that opcode to a cave in the .text slack that substitutes
# 0xc1 (sd) / 0x91 (ld) when the register is 31, as 3.0's routine does with its two
# separate $ra opcode variables. Slot size and frame layout are unchanged (16 bytes).
_C23 = 0x4E9930  # cave: zero padding after the last function in .text
_CAVE23 = (h("6a1d 53 6a00 55")            # push 0x1d; push ebx; push 0; push ebp
           + h("83fd1f 7511")             # cmp ebp,31; jne push
           + h("3da5010000")              # cmp eax,0x1a5 (sq: this is a save)
           + h("b891000000 7505")         # mov eax,0x91 (ld); jne push
           + h("b8c1000000")              # mov eax,0xc1 (sd)
           + h("50")                      # push: push eax
           + jmp(_C23 + 0x1D, 0x49F6C3))  # back to the call of the instruction builder

# ra_reserved: the register setup at 0x4a90d0 marks the machine-reserved GPRs with 2 in the
# reserved table at 0x508798 (zero, at, k0, k1, gp, sp). 3.0 also marks $ra there, which takes it
# out of the allocatable set (k = 25) and out of the volatile list built at 0x4a9560 from that
# table. The patch diverts `xor ecx,ecx; test ebx,ebx; jle` at 0x4a91ef (just after those stores,
# on every path) to a cave that adds the same store for $ra (byte 31). The site holds no absolute
# address and the cave finds the table relative to itself, because Windows may load the compiler
# at another base (it has base relocations) and new code gets no relocation entries.
# Needs ra_sd's .text VirtualSize edit; the cave sits after ra_sd's.
_C23R = 0x4E9960
_CAVE23R = (h("50 e800000000 58")           # push eax; call next; next: pop eax (eax = _C23R + 6)
            + h("c680") + struct.pack("<i", 0x5087B7 - (_C23R + 6)) + h("02")  # mov byte [table+31],2
            + h("58 31c9 85db")             # pop eax; xor ecx,ecx; test ebx,ebx (the replaced code)
            + h("0f8e") + rel32(_C23R + 0x19, 0x4A9262)  # jle 0x4a9262 (the replaced jle)
            + jmp(_C23R + 0x19, 0x4A91F5))  # back after the replaced code


def call(at, to):
    """`call to` (e8 rel32) placed at `at`."""
    return b"\xe8" + rel32(at + 5, to)


# ge_vreg: 2.3.3-000906's rule for a branch on `x >= y`. 2.3-991202's compare-and-branch lowering
# (0x494xxx) makes a bge/bgeu pseudo-instruction (0x3d0..0x3d6), which a later pass splits into
# slt/slti into $at plus a branch. 2.3.3 instead emits the compare into a new virtual register and
# a beqz/bnez on it (its 0x496cc4 case, helpers 0x489470, 0x489290 and 0x4892e0), so the allocator
# colours it ($v0, ...). `x > K-1`, `x < y` and `x <= y` keep the pseudo and $at in both builds.
# The patch makes 2.3 do the same with its own emitters (slt 0x4868f0, sltu 0x486920, branch
# 0x487f40, slti/sltiu for a constant via 0x487550, which already exists in 2.3):
#   1. the GE case of the lowering at 0x494914 is rewritten in place as 2.3.3's (the lhs node is in
#      [esp+0x14] in 2.3, [esp+0x20] in 2.3.3; the other slots are the same);
#   2. 0x487550's fallback (a constant that doesn't fit 16 bits) makes slt/sltu plus the branch
#      instead of the pseudo, as 2.3.3's 0x489470 does;
#   3. a cave routine for both, `slt[u] tmp, a, b; branch 0x2a tmp` (2.3.3's 0x489290/0x4892e0),
#      unsigned when al is not 0. Only relative calls and jumps, so it needs no relocation.
_GE_R = 0x4E9980                          # the cave routine (after ra_reserved's)
_GE_ROUT = (h("83ec24 89e1")              # sub esp,0x24 (operand buffer); mov ecx,esp
            + h("ff74242c ff74242c 51")   # push b; push a; push &buf
            + h("84c0 7407")              # test al,al; je slt
            + call(_GE_R + 0x12, 0x486920) + h("eb05")   # call sltu emitter; jmp branch
            + call(_GE_R + 0x19, 0x4868F0)               # slt: call slt emitter
            + h("ff74243c 8d4c2410 51 6a2a")             # push label; push &buf; push 0x2a
            + call(_GE_R + 0x29, 0x487F40)               # call the branch emitter
            + h("83c43c c3"))                            # add esp,0x3c; ret
_GE_D = 0x494914                          # the GE case in the lowering, 0x65 bytes to 0x494979
_GE_DISP = (h("807c244c03 7529")          # cmp byte [esp+0x4c],3 (rhs a constant); jne var
            + h("8b442414 8d54244c 8b400a 83c20a")   # eax = lhs node; edx = &rhs+0xa; eax = type
            + h("ffb424b0000000 50 8d442430 52 50")  # push label; push type; push &const; push &lhs
            + call(_GE_D + 0x23, 0x487550) + h("83c410")  # the 2.3 GE-constant helper
            + jmp(_GE_D + 0x2B, 0x494C41)
            + h("8a442424")                          # var: al = unsigned flag
            + h("ffb424b0000000 8d4c2450 51 8d4c2430 51")  # push label; push &rhs; push &lhs
            + call(_GE_D + 0x45, _GE_R) + h("83c40c")
            + jmp(_GE_D + 0x4D, 0x494C41))
_GE_DISP += h("cc") * (0x65 - len(_GE_DISP))
_GE_F = 0x4875D5                          # 0x487550's fallback, 0x2a bytes to 0x4875ff
_GE_FALL = (h("56") + call(_GE_F + 1, 0x42DD70) + h("59")   # push type; call is_unsigned; pop ecx
            + h("8d4c2404 53 51 55")                         # push label; push &const reg; push lhs
            + call(_GE_F + 0xE, _GE_R) + h("83c40c"))
_GE_FALL += h("90") * (0x2A - len(_GE_FALL))

# promote_cmp_rel (cpatch7): the six compare builders pass a third argument to 0x46c330 that 2.3
# never reads: 0 from the four relational ones (0x472198, 0x472388, 0x472568, 0x472758: push 0)
# and 1 from == and != (0x472b3a, 0x472d5a: push 1). The cave sends a relational compare straight
# to the usual arithmetic conversion and lets == and != run the same-type test (and, with
# promote_cmp_ns, nothing after it).
_PCR = 0x4E99C0                            # after ge_vreg's routine (ends 0x4e99b2)
_PCR_CAVE = (h("837c244c00")               # cmp dword [esp+0x4c],0 (third argument: 0 = relational)
             + h("0f84") + rel32(_PCR + 0xB, 0x46C5B0)   # je the usual arithmetic conversion
             + h("8b4e0a8b470a")           # the 6 bytes replaced at 0x46c3ea
             + jmp(_PCR + 0x11, 0x46C3F0))  # back to the same-type test

# loopinv_reset (cpatch8): 3.0-011126's MoveInvarianceInAddressExpr (0x4deba0) ends with a call of
# 0x4c3d20, which recomputes every IR node's flags and so clears the loop-invariant bit 0x100 that
# the invariance analysis (0x4dc8e0, 2.3: 0x4c9b70) set; the IR loop-invariant motion that follows
# (0x4dd7bf, 2.3: 0x4ca9c6) then finds nothing to move, and only the back end's pass (0x4aca70,
# 2.3: 0x4a3de0), which skips any loop that contains a call, hoists. 2.3's twin 0x4cab10 has no
# such call. The patch calls a cave from 0x4cab10's epilogue (moved into the zero padding after
# it) that clears bit 0x100 on every node of every block (block list 0x50c380, next block +0x32,
# first node +0xe, last +0x12, next node +0x2a). The block list is found from the return address,
# so the cave needs no relocation.
_LC = 0x4E99D8                             # after promote_cmp_rel's cave (ends 0x4e99d6)
_LC_CAVE = (h("8b1424")                    # mov edx,[esp] (return address 0x4cabe0)
            + h("8b82") + struct.pack("<i", 0x50C380 - 0x4CABE0)  # mov eax,[block list head]
            + h("85c0 7418")               # L1: test eax,eax; je done
            + h("8b480e")                  # mov ecx,[eax+0xe] (first node)
            + h("e30e")                    # L2: jecxz next
            + h("806103fe")                # and byte [ecx+3],0xfe (flags +2, bit 0x100)
            + h("3b4812 7405")             # cmp ecx,[eax+0x12] (last node); je next
            + h("8b492a ebf0")             # mov ecx,[ecx+0x2a]; jmp L2
            + h("8b4032 ebe4")             # next: mov eax,[eax+0x32]; jmp L1
            + h("c3"))                     # done: ret

# load_hoist (cpatch9): the back end's loop-invariant pass (2.3 0x4a3de0, 3.0-011126 0x4aca70) asks a
# per-instruction test (2.3 0x4a3a10, 3.0 0x4ac6f0) whether an instruction is invariant. For a load
# (flags 0x20002) 2.3 refuses outright when the access goes through a pointer (flag 0x20) and checks
# only loads of a named object against the loop's stores (0x4a39a0); 3.0 drops the pointer refusal and
# checks every load against every store in the loop with its new alias analysis (0x4ac690, 0x4a5af0).
# 2.3 has no such analysis, so the patch takes the conservative part of 3.0's rule: a load through a
# pointer is invariant when the loop has no store at all (flags 0x40004). The test's tail
# 0x4a3a58..0x4a3a9d is rewritten in place (no cave): the store scan walks the loop's blocks as 0x4a39a0
# does, its "next block" step sits in the 8 zero bytes after 0x4a39a0 (0x4a3a08), and it returns 0
# through the function's existing early exit at 0x4a3a48. The pass's other tests (0x4a3aa0: a pointer
# load moves only from the loop's header block) are the same in both compilers.
_LH = 0x4A3A58
_LH_NEXT = 0x4A3A08                        # zero padding after 0x4a39a0
_LH_RET0 = 0x4A3A48                        # pop ebp; xor eax,eax; pop esi; pop ebx; ret


def _lh_code():
    c = bytearray()
    fix = []                               # (offset of rel8, target label or absolute va)
    lab = {}

    def put(hx, j=None):
        c.extend(h(hx))
        if j is not None:
            fix.append((len(c) - 1, j))

    put("8b410c")                          # mov eax,[ecx+0xc] (flags)
    put("a902000200")                      # test eax,0x20002 (a load)
    put("7400", "ret1")                    # je ret1
    put("8b542414")                        # mov edx,[esp+0x14] (the loop)
    put("a820")                            # test al,0x20 (through a pointer)
    put("7400", "direct")                  # je direct
    put("8b5218")                          # mov edx,[edx+0x18] (first block node)
    lab["L1"] = len(c)
    put("85d2")                            # L1: test edx,edx
    put("7400", "ret1")                    # je ret1 (no store in the loop)
    put("8b4204 8b4014")                   # mov eax,[edx+4]; mov eax,[eax+0x14] (first instruction)
    lab["L2"] = len(c)
    put("85c0")                            # L2: test eax,eax
    put("7400", _LH_NEXT)                  # je next block
    put("f7400c04000400")                  # test dword [eax+0xc],0x40004 (a store)
    put("7500", _LH_RET0)                  # jne return 0
    put("8b00")                            # mov eax,[eax] (next instruction)
    put("eb00", "L2")                      # jmp L2
    lab["direct"] = len(c)
    put("52 ff7110")                       # direct: push edx; push [ecx+0x10] (as 2.3)
    c.extend(b"\xe8" + rel32(_LH + len(c) + 5, 0x4A39A0))  # call 0x4a39a0
    put("5959 85c0")                       # pop ecx; pop ecx; test eax,eax
    put("7500", _LH_RET0)                  # jne return 0
    lab["ret1"] = len(c)
    put("31c040 5d5e5bc3")                 # ret1: xor eax,eax; inc eax; pop ebp; pop esi; pop ebx; ret
    for o, t in fix:
        to = _LH + lab[t] if isinstance(t, str) else t
        d = to - (_LH + o + 1)
        assert -128 <= d < 128
        c[o] = d & 0xFF
    return bytes(c), _LH + lab["L1"]


_LH_CODE, _LH_L1 = _lh_code()
_LH_NEXT_CODE = h("8b12") + h("eb") + struct.pack("<b", _LH_L1 - (_LH_NEXT + 4))  # mov edx,[edx]; jmp L1
_LH_OLD = h("8b410c89c281e202000200742b252000000074065d31c05e5bc38b41108b5424145250e820ffffff85c0"
            "5959740a5d31c05e5bc38d442000b8010000005d5e5bc30000000000")
assert len(_LH_CODE) <= len(_LH_OLD)

# sr_callskip (cpatch10): the game's compiler strength-reduces `base + i * size` in loops without a
# call and leaves it alone in loops with one (kdsurvey1), the same condition the back end's invariant
# pass tests (0x4a3cc0, instruction flag 8). 2.3's IR does the reduction in the per-loop routine
# 0x4ca200 ("Found reduction in strength", 0x4ca8e8): a first scan of the loop's expressions
# (0x4ca787) marks candidates (0x4c84b0, node flag 0x800), a second (0x4ca845) rewrites them. Both
# run when 0x50d14d is clear and 0x50d153 (opt_strength_reduction) is set. The patch diverts the
# second flag test's `je` (0x4ca781) to a cave that, after the same `je`, walks the blocks in the
# loop's bit set (0x50c620; block list 0x50c380, index word +0, next +0x32) and their IR nodes
# (first +0xe, last +0x12, next +0x2a); a node of type 0xb (a call: the kill-set builder 0x4b6080
# kills every variable for it) sends it past both scans to 0x4ca9ba. The cave sits in the zero
# slack of .rdata (VirtualSize 0x22d, raw size 0x400), which gets execute permission; it finds the
# globals from its own address, so it needs no relocation.
# Not in any build: scored on the whole game (cpatch10) it lost 14 exact functions (func_002AC200 and
# func_0030C3B0 are loops with a call that the game does reduce), 103 worse, 6 closer.
_SR = 0x519230
_SR_HERE = _SR + 0xC                       # address the call/pop puts in edx
_SR_CAVE = (h("0f84") + rel32(_SR + 6, 0x4CA82B)           # je 0x4ca82b (the replaced je)
            + h("53 e800000000 5a")                       # push ebx; call +0; pop edx
            + h("8b9a") + struct.pack("<i", 0x50C620 - _SR_HERE)   # mov ebx,[loop block set]
            + h("8b82") + struct.pack("<i", 0x50C380 - _SR_HERE)   # mov eax,[block list head]
            + h("85c0 7431")                              # L1: test eax,eax; je none
            + h("0fb708 89ca c1ea05 3b13 731a")           # movzx ecx,word [eax]; index >= set size: next
            + h("0fa34b04 7314")                          # bt [ebx+4],ecx; jnc next (not in the loop)
            + h("8b480e")                                 # mov ecx,[eax+0xe] (first node)
            + h("e30f")                                   # L2: jecxz next
            + h("80390b 740f")                            # cmp byte [ecx],0xb (call); je found
            + h("3b4812 7405")                            # cmp ecx,[eax+0x12] (last node); je next
            + h("8b492a ebef")                            # mov ecx,[ecx+0x2a]; jmp L2
            + h("8b4032 ebd1")                            # next: mov eax,[eax+0x32]; jmp L1
            + h("5b e9") + rel32(_SR + 0x4E, 0x4CA9BA)    # found: pop ebx; jmp past both scans
            + h("5b e9") + rel32(_SR + 0x54, 0x4CA787))   # none: pop ebx; jmp to the first scan
assert len(_SR_CAVE) == 0x54

# sr_callshl (cpatch10): sr_callskip is too broad. The game reduces `i * 0x30` in func_002AC200's loop,
# which calls strncmp, but not `i * 4` in func_002ADD50's. The IR holds `i * 2^k` as a shift (node type
# 3, operator 0x11, which the rewrite at 0x4ca8f3 turns into a multiply) and other sizes as a multiply,
# so the rule that fits both is: in a loop that contains a call, a shift is not a candidate. The patch
# wraps the candidate test 0x4c84b0 (called at 0x4ca7e0 with the expression's node first): when it
# accepts a shift node, the wrapper walks the loop's blocks as sr_callskip does and answers 0 if one of
# their nodes is a call (type 0xb). Same .rdata cave place as sr_callskip (the two are alternatives).
# Not in any build either: 12 exact functions lost, 83 worse, 4 closer (func_0030C3B0 reduces `i * 4`
# with a call in the loop, so the shift rule is wrong too).
def _sr2_code():
    c, lab, fix = bytearray(), {}, []

    def put(hx, j=None):
        if j:
            fix.append((len(c) + len(bytes.fromhex(hx)) - 1, j))
        c.extend(bytes.fromhex(hx))
    put("ff742410" * 4)                              # re-push the four arguments
    c.extend(call(_SR + len(c), 0x4C84B0))           # call the candidate test
    put("83c410 85c0"); put("74 00", "out")          # add esp,16; test eax,eax; je out
    put("8b4c2404 803903"); put("75 00", "out")      # mov ecx,[esp+4] (node); cmp byte [ecx],3; jne out
    put("80790111"); put("75 00", "out")             # cmp byte [ecx+1],0x11 (shift); jne out
    put("50 53 e800000000 5a")                       # push eax; push ebx; call +0; pop edx
    here = _SR + len(c) - 1
    put("8b9a" + struct.pack("<i", 0x50C620 - here).hex())   # mov ebx,[loop block set]
    put("8b82" + struct.pack("<i", 0x50C380 - here).hex())   # mov eax,[block list head]
    lab["L1"] = len(c); put("85c0"); put("74 00", "none")
    put("0fb708 89ca c1ea05 3b13"); put("73 00", "next")     # index >= set size: next
    put("0fa34b04"); put("73 00", "next")                    # bt; jnc next (not in the loop)
    put("8b480e")                                            # first node
    lab["L2"] = len(c); put("e3 00", "next")
    put("80390b"); put("74 00", "found")                     # a call
    put("3b4812"); put("74 00", "next")                      # last node
    put("8b492a"); put("eb 00", "L2")
    lab["next"] = len(c); put("8b4032"); put("eb 00", "L1")
    lab["found"] = len(c); put("5b 58 31c0 c3")              # pop ebx; pop eax; xor eax,eax; ret
    lab["none"] = len(c); put("5b 58")                       # pop ebx; pop eax (the test's answer)
    lab["out"] = len(c); put("c3")
    for at, j in fix:
        c[at] = (lab[j] - (at + 1)) & 0xFF
    return bytes(c)


_SR2_CAVE = _sr2_code()

# ---------------------------------------------------------------------------------------
# 2.3.3-000906: the routine of 2.3-991202 at 0x4a1bxx, opcode in [esp+4]: 0x1a9 (sq) / 0x1a8 (lq).
_C233 = 0x4ED920
_CAVE233 = (h("6a1d 53 6a00 55")           # push 0x1d; push ebx; push 0; push ebp
            + h("83fd1f 7511")            # cmp ebp,31; jne push
            + h("3da9010000")             # cmp eax,0x1a9 (sq: this is a save)
            + h("b893000000 7505")        # mov eax,0x93 (ld); jne push
            + h("b8c3000000")             # mov eax,0xc3 (sd)
            + h("50")                     # push: push eax
            + jmp(_C233 + 0x1D, 0x4A1C83))  # back to the call of the instruction builder

# ---------------------------------------------------------------------------------------
# 2.4-001213 ("Version 2.4 (Engineering Build 0017)")
# Same routine at 0x4a4a50; the opcode is in esi: 0x1a9 (sq) on save, 0x1a8 (lq) on restore.
_C24 = 0x505330
_CAVE24 = (h("6a1d 53 6a00 55")            # push 0x1d; push ebx; push 0; push ebp
           + h("89f0")                    # mov eax,esi
           + h("83fd1f 7511")             # cmp ebp,31; jne push
           + h("3da9010000")              # cmp eax,0x1a9 (sq: this is a save)
           + h("b893000000 7505")         # mov eax,0x93 (ld); jne push
           + h("b8c3000000")              # mov eax,0xc3 (sd)
           + h("50")                      # push: push eax
           + jmp(_C24 + 0x1F, 0x4A4B0B))  # back to the call of the instruction builder

# ra_reserved for 2.4: the register setup at 0x4af3xx marks zero, at, k0, k1, gp and sp with 2 in the
# reserved table at 0x5629b8, as 2.3 does at 0x508798. The patch diverts `xor eax,eax; jmp short
# 0x4af488; mov eax,eax` at 0x4af47a (reached on every path, no relocated word; the 2-byte filler
# before the loop at 0x4af480 is not a branch target) to a cave that stores 2 for $ra (byte 31).
_C24R = 0x505360
_CAVE24R = (h("50 e800000000 58")            # push eax; call next; next: pop eax (eax = _C24R + 6)
            + h("c680") + struct.pack("<i", 0x5629D7 - (_C24R + 6)) + h("02")  # mov byte [table+31],2
            + h("58 31c0")                   # pop eax; xor eax,eax (the replaced code)
            + jmp(_C24R + 0x11, 0x4AF488))   # the replaced jmp short

BASES = {
    "3.0.3-020716": {
        "sha256": "c894c769efbce7938f7c334ee408e6e3c1fae2da033e02cbdecfe9f88210f236",
        "patches": {
            # blockend_nop (hazard2): the nop-fill pass's per-block routine (0x4b0f00) pads a block
            # whose last instruction is a load (flag 2 at [insn+0xc]) with one nop (0x4b0d30(1, insn)),
            # with no interlock test, while inside a block a load gets one only when the processor
            # flag 0x57db4f is clear. The block-end test (0x4b11d5-0x4b11f5) is rewritten in place to
            # skip the nop for a load when 0x57db4f is set, and to keep the opcode-flag 0x5000 case
            # (same table word, read as its second byte & 0x50; index * 44 by imul instead of lea/add).
            "blockend_nop": ("a block ending in a load gets no nop when the processor interlocks (as inside a block)", [
                (0x4B11D5,
                 h("8b460c 83e002 7519 0fb74e20 8d1489 01d2 01ca 8b049572e95600 2500500000 740a"),
                 h("f6460c02"           # test byte [esi+0xc],2      load flag?
                   "740b"               # je   opc                   no: opcode-flag case
                   "803d4fdb570000"     # cmp  byte [0x57db4f],0     interlocks?
                   "7412"               # je   0x4b11f6              no: pad, as before
                   "eb1a"               # jmp  0x4b1200              yes: no nop
                   "0fb74e20"           # opc: movzx ecx,word [esi+0x20]
                   "6bc92c"             # imul ecx,ecx,0x2c
                   "f68173e9560050"     # test byte [ecx+0x56e973],0x50   (word & 0x5000)
                   "740a")),            # je   0x4b1200; else fall into the nop at 0x4b11f6
                # The exe has base relocations and Windows may load it elsewhere, so both absolute
                # operands need an entry in the .reloc block of page 0x4b1000: the table's entry
                # moves from 0x4b11eb to the new disp32 at 0x4b11ef, and the block's type-0 padding
                # entry becomes the flag's (disp32 at 0x4b11dd). The block keeps its size.
                (0x589130, h("eb31"), h("ef31")),
                (0x58917A, h("0000"), h("dd31")),
            ]),
        },
    },
    "3.0-011126": {
        "sha256": "0e16a5d6205101f840f85c02664f21cd63b39a0dec2dff417b3a61b4477f0e00",
        "patches": {
            # The processor setup's R5900 case stores the general move opcode (word at
            # 0x57dc3a); 3.0 sets dmove (0xab, daddu), 2.4 sets qmove (0x1a3, paddub).
            "move_qmove": ("general register move is qmove (paddub) as in 2.x, not dmove (daddu)", [
                (0x436936, h("ab00"), h("a301")),
            ]),
        },
    },
    "2.3-991202": {
        "sha256": "cb17a8aaa62dd423c6d8aeced465446b3802d523e36b3e9259aaab0727e3a9e7",
        "patches": {
            "ra_sd": ("save and restore $ra with sd/ld instead of sq/lq (3.0 behaviour)", [
                ("hdr", 0x180, h("26890e00"), h("008a0e00")),  # .text VirtualSize to cover the cave
                (0x49F6BC, h("6a1d536a005550"), jmp(0x49F6BC, _C23) + h("9090")),
                (_C23, bytes(len(_CAVE23)), _CAVE23),
            ]),
            "ra_reserved": ("reserve $ra from allocation (k = 25), as 3.0 does; apply with ra_sd", [
                ("hdr", 0x180, h("26890e00"), h("008a0e00")),  # as ra_sd; applied once
                (0x4A91EF, h("31c985db7e6d"), jmp(0x4A91EF, _C23R) + h("90")),
                (_C23R, bytes(len(_CAVE23R)), _CAVE23R),
            ]),
            "ge_vreg": ("branch on x >= y through a general register, as 2.3.3 (not $at); apply with ra_sd", [
                ("hdr", 0x180, h("26890e00"), h("008a0e00")),  # as ra_sd; applied once
                (_GE_D, h("807c244c03751c807c242400740eb8d6030000eb218d842000000000b8d2030000eb13"
                          "807c2424007407b8d4030000eb05b8d003000066898424940000008d44244c8d4c2428"
                          "ffb424b00000005051") + h("0fb78424a000000050e89f36ffff83c410e9c8020000"),
                 _GE_DISP),
                (_GE_F, h("56e89567faff84c0597407b9d4030000eb05b9d00300008d4424045350550fb7c150"
                          "e8140a000083c410"), _GE_FALL),
                (_GE_R, bytes(len(_GE_ROUT)), _GE_ROUT),
            ]),
            # The hazard pass at 0x4a75a0 counts nop slots per instruction. Its HI/LO rule tests the
            # current instruction's opcode flags (table at 0x50d246, 0x2a bytes per opcode) for
            # 0x20000 (mfhi, mflo) and the next one, the one after or the next block's first for
            # 0x40000 (mult, multu, div, divu, mthi, mtlo): mfhi followed by a HI/LO write gets 2.
            # 2.3.3-000906 renumbers the bits (0x10000 and 0x20000) and turns the rule round: an
            # instruction that writes HI/LO followed by mfhi or mflo gets 2 (its 0x4aa071), the
            # `nop`s between div and mflo in the game. Swapping the two masks in the four tests
            # makes 2.3 do the same. 2.3.3's other rule there (0x80000 then 0x40000) has no opcode
            # with those bits, so it adds nothing.
            "hilo_nops": ("two slots between mult/div/mthi/mtlo and mfhi/mflo, as 2.3.3", [
                (0x4A76D0, h("81e200000200"), h("81e200000400")),  # current: and edx,0x40000
                (0x4A76E6, h("81e100000400"), h("81e100000200")),  # next: and ecx,0x20000
                (0x4A7705, h("81e100000400"), h("81e100000200")),  # the one after: and ecx,0x20000
                (0x4A772E, h("2500000400"), h("2500000200")),      # next block's first: and eax,0x20000
            ]),
            # The compare-operand conversion at 0x46c330, called by the six relational and equality
            # builders (0x47219c to 0x472d5e), resolves enum types and then (0x46c3ea-0x46c5af) keeps a
            # narrow type without promotion: the same rtype on both sides, the same size and signedness,
            # or an integer constant that fits the other operand's type. 2.3.3-000906's twin 0x46e270
            # lacks that block and always calls the usual arithmetic conversion (2.3's 0x46c5b0, call
            # 0x4b74c0), so a u8/u16/s8/s16 compare is done in int. The patch jumps over the block
            # (kd1study; no jump from outside the function lands in it).
            "promote_cmp": ("compare operands always get the usual arithmetic conversions, as 2.3.3", [
                (0x46C3EA, h("8b4e0a8b470a"), jmp(0x46C3EA, 0x46C5B0) + h("90")),
            ]),
            # Narrower variants (cpatch7). The block is three tests in a row: 0x46c3ea same rtype
            # (return), 0x46c404 same size (+2) then same signedness (0x42dd70) (retype, return; a
            # signedness mismatch goes to 0x46c5b0), 0x46c443 and 0x46c4f3 an integer constant
            # (kind 0x32) on the right or the left. 0x46c404 is reached only from 0x46c3f2 and
            # 0x46c443 only from 0x46c40c, so a jmp placed there drops the tests after it.
            "promote_cmp_ns": ("as promote_cmp, but two operands of one type keep it (2.3's first shortcut)", [
                (0x46C404, h("8b51028b6802"), jmp(0x46C404, 0x46C5B0) + h("90")),
            ]),
            "promote_cmp_nss": ("as promote_cmp, but only a constant operand is promoted (2.3's first two shortcuts)", [
                (0x46C443, h("803f320f85a7000000"), jmp(0x46C443, 0x46C5B0) + h("90909090")),
            ]),
            "promote_cmp_rel": ("relational operators always promote; == and != keep only the same-type shortcut", [
                ("hdr", 0x180, h("26890e00"), h("008a0e00")),  # as ra_sd; applied once
                (0x46C3EA, h("8b4e0a8b470a"), jmp(0x46C3EA, _PCR) + h("90")),
                (0x46C404, h("8b51028b6802"), jmp(0x46C404, 0x46C5B0) + h("90")),
                (_PCR, bytes(len(_PCR_CAVE)), _PCR_CAVE),
            ]),
            "loopinv_reset": ("as 3.0-011126, clear the IR loop-invariant marks after MoveInvarianceInAddressExpr", [
                ("hdr", 0x180, h("26890e00"), h("008a0e00")),  # as ra_sd; applied once
                (0x4CABDB, h("83c4085d5e5bc30000000000"),
                 call(0x4CABDB, _LC) + h("83c4085d5e5bc3")),   # call the cave, then the epilogue
                (_LC, bytes(len(_LC_CAVE)), _LC_CAVE),
            ]),
            "load_hoist": ("as 3.0-011126, the back end hoists a pointer load out of a loop with no store", [
                (_LH, _LH_OLD, _LH_CODE + bytes(len(_LH_OLD) - len(_LH_CODE))),
                (_LH_NEXT, bytes(4), _LH_NEXT_CODE),
            ]),
            "sr_callskip": ("no IR strength reduction in a loop that contains a call, as the game's compiler", [
                ("hdr", 0x1D0, h("2d020000"), h("00040000")),  # .rdata VirtualSize to cover the cave
                ("hdr", 0x1EC, h("40000040"), h("40000060")),  # .rdata characteristics: + execute
                (0x4CA781, h("0f84a4000000"), jmp(0x4CA781, _SR) + h("90")),
                (_SR, bytes(len(_SR_CAVE)), _SR_CAVE),
            ]),
            "sr_callshl": ("no IR strength reduction of a shift in a loop that contains a call, as the game's compiler", [
                ("hdr", 0x1D0, h("2d020000"), h("00040000")),  # as sr_callskip
                ("hdr", 0x1EC, h("40000040"), h("40000060")),
                (0x4CA7E0, call(0x4CA7E0, 0x4C84B0), call(0x4CA7E0, _SR)),
                (_SR, bytes(len(_SR2_CAVE)), _SR2_CAVE),
            ]),
            # The pass's eligibility test (2.3 0x4a3cc0, 3.0 0x4ac970) skips loops of more than 100
            # instructions in 2.3 and more than 200 in 3.0 (`cmp ecx,0xc8; jg`). eax is 0 here.
            "loop_limit200": ("as 3.0-011126, the back end's invariant pass takes loops of up to 200 instructions", [
                (0x4A3D13, h("83f9647f05b801000000"), h("81f9c80000007f014090")),  # cmp ecx,200; jg +1; inc eax
            ]),
        },
    },
    "2.3.3-000906": {
        "sha256": "6375fd27814a1cb7eddbc229ecbd15b57d83562f95be23804f0a06ad4814e2df",
        "patches": {
            "ra_sd": ("save and restore $ra with sd/ld instead of sq/lq (3.0 behaviour)", [
                ("hdr", 0x180, h("16c90e00"), h("00ca0e00")),  # .text VirtualSize to cover the cave
                (0x4A1C7C, h("6a1d536a005550"), jmp(0x4A1C7C, _C233) + h("9090")),
                (_C233, bytes(len(_CAVE233)), _CAVE233),
            ]),
        },
    },
    "2.4-001213": {
        "sha256": "98d3fb6fc362c6b28208e1cc05ff25e32b7c78ffca0c3114cde5392a67c06294",
        "patches": {
            "ra_sd": ("save and restore $ra with sd/ld instead of sq/lq (3.0 behaviour)", [
                ("hdr", 0x180, h("2a431000"), h("00441000")),  # .text VirtualSize to cover the cave
                (0x4A4B02, h("6a1d536a005589f050"), jmp(0x4A4B02, _C24) + h("90909090")),
                (_C24, bytes(len(_CAVE24)), _CAVE24),
            ]),
            "ra_reserved": ("reserve $ra from allocation (k = 25), as 3.0 does; apply with ra_sd", [
                ("hdr", 0x180, h("2a431000"), h("00441000")),  # as ra_sd; applied once
                (0x4AF47A, h("31c0eb0a89c0"), jmp(0x4AF47A, _C24R) + h("90")),
                (_C24R, bytes(len(_CAVE24R)), _CAVE24R),
            ]),
        },
    },
}


def sections(d):
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    nsec = struct.unpack_from("<H", d, pe + 6)[0]
    optsz = struct.unpack_from("<H", d, pe + 20)[0]
    base = struct.unpack_from("<I", d, pe + 24 + 28)[0]
    out = []
    for i in range(nsec):
        o = pe + 24 + optsz + 40 * i
        vsz, va, rsz, raw = struct.unpack_from("<IIII", d, o + 8)
        out.append((base + va, rsz, raw))
    return out


def va2off(secs, va):
    for sva, rsz, raw in secs:
        if sva <= va < sva + rsz:
            return raw + va - sva
    raise ValueError("va %#x is not in any section's raw data" % va)


def edits(base, names, d):
    secs = sections(d)
    out = []
    for n in names:
        if n not in BASES[base]["patches"]:
            sys.exit("unknown patch %r for %s (have: %s)" % (n, base, ", ".join(BASES[base]["patches"])))
        for e in BASES[base]["patches"][n][1]:
            if e[0] == "hdr":
                out.append((n, None, e[1], e[2], e[3]))
            else:
                out.append((n, e[0], va2off(secs, e[0]), e[1], e[2]))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--base", choices=sorted(BASES))
    ap.add_argument("--in", dest="inp")
    ap.add_argument("--out")
    ap.add_argument("--list", action="store_true", help="print every patch with offsets and bytes")
    ap.add_argument("patches", nargs="*")
    a = ap.parse_args()

    if a.list:
        for b, info in BASES.items():
            print("%s  sha256 %s" % (b, info["sha256"]))
            for n, (why, es) in info["patches"].items():
                print("  %-12s %s" % (n, why))
                for e in es:
                    # every base maps .text at va 0x401000 from file offset 0x400 (other sections:
                    # the va only; the patch run prints the file offset)
                    where = ("header off %#x" % e[1] if e[0] == "hdr"
                             else "off %#x va %#x" % (e[0] - 0x400C00, e[0]) if e[0] < 0x50D000
                             else "va %#x" % e[0])
                    old, new = (e[2], e[3]) if e[0] == "hdr" else (e[1], e[2])
                    print("      %-24s old %s" % (where, old.hex()))
                    print("      %-24s new %s" % ("", new.hex()))
        return

    if not (a.base and a.inp and a.out):
        ap.error("--base, --in and --out are required (or use --list)")
    d = bytearray(open(a.inp, "rb").read())
    got = hashlib.sha256(d).hexdigest()
    if got != BASES[a.base]["sha256"]:
        sys.exit("hash mismatch for %s: %s (want %s)" % (a.inp, got, BASES[a.base]["sha256"]))
    done = set()
    for n, va, off, old, new in edits(a.base, a.patches, d):
        if len(old) != len(new):
            sys.exit("internal error: %s at %#x changes length" % (n, off))
        if (off, old, new) in done:  # an edit two named patches share (the .text size)
            continue
        done.add((off, old, new))
        if d[off:off + len(old)] != old:
            sys.exit("%s: bytes at offset %#x are %s, expected %s" % (n, off, d[off:off + len(old)].hex(), old.hex()))
        d[off:off + len(new)] = new
        print("%-12s off %#08x %s %d bytes" % (n, off, ("va %#x" % va) if va else "header", len(new)))
    if a.out == a.inp:
        sys.exit("refusing to overwrite the input")
    open(a.out, "wb").write(d)
    print("wrote %s sha256 %s" % (a.out, hashlib.sha256(d).hexdigest()))


if __name__ == "__main__":
    main()
