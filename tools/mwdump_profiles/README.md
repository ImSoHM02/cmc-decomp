# mwdump profiles

Each JSON file tells `tools/mwdump.py` where one exact compiler keeps its PCode, scheduler and allocator state. The format is that of [mwccps2-debugger](https://github.com/Raikaru/mwccps2-debugger)'s live profiles, with extra fields read by `tools/mwdump_gdb.py`. A profile is selected by the compiler's SHA-256 and never fits another build.

| Profile | Compiler | Used for |
|---|---|---|
| `mwcps2-2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1-cp.json` | `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1-cp` | game code, CodeWarrior runtime (current build, cpatch15: cprop_imm16) |
| `mwcps2-2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1.json` | `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1` | the cpatch14 build, before cprop_imm16 |
| `mwcps2-2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3.json` | `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3` | the cpatch13 build, before pipeline1 |
| `mwcps2-2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al2.json` | `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al2` | cpatch13's intermediate build |
| `mwcps2-2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al.json` | `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al` | the build from cpatch12 to cpatch13 |
| `mwcps2-2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh.json` | `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh` | the build from cpatch9 to cpatch12 |
| `mwcps2-2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc.json`, `-pcrel`, `-pc`, `-fa`, `-pl` | earlier patched builds | older checkouts |
| `mwcps2-2.3-991202-ra_sd.json` | `2.3-991202-ra_sd` | the first patched build |
| `mwcps2-3.0b52-030722.json` | `3.0b52-030722` | Alchemy |
| `mwcps2-3.0.3-020716-bn.json` | `3.0.3-020716-bn` | Alchemy's PS2 layer (hazard2) |
| `mwcps2-3.0.3-020716.json` | `3.0.3-020716` | Alchemy's PS2 layer before hazard2 |

A patched build's profile is a copy of the previous one with the new SHA-256, once every address it names has been checked against the new binary (cpatch9's `load_hoist` rewrites `0x4a3a08` and `0x4a3a5b`-`0x4a3a9d` in place and moved none; cpatch13's `alignlabel_empty`, `alignlabel_fill` and `alignlabel_slot` change code in `.cpat`, which no profile names, and replace 5 bytes at `0x4a7e87`, 0x100 bytes or more from every address the profile names; hazard2's `blockend_nop` rewrites `0x4b11d5`-`0x4b11f5` and two `.reloc` entries, 64 bytes or more from every address the 3.0.3 profile names; cpatch15's `cprop_imm16` replaces 6 and 12 bytes at `0x4c50ee`, `0x4c5180`, `0x4c556d` and `0x4c55dd`, 0x1e000 bytes or more from every address the profile names, and adds code in `.cpat`). `tools/mwcc_patch/README.md` asks for it in the lane that changes the compiler.

The 3.0.3 profile was mapped from the 3.0b52 one (dump303): the code generator's calls line up one for one between the trace strings, and the allocator and scheduler routines and their tables have the same code at new addresses. It was checked by dumping `func_00246520` (exact) and `func_00247040` from `src/alchemy/alchemy_246400.c`: both objects identical with and without GDB, the final stage's registers equal to the object's, immediates (inline ones too) and labels read as in the C, and `--sim` reproducing the colouring of all 108 GPR nodes.

`3.0b38-030307` (zlib, libpng) has no profile. Its layout should be close to `3.0b52`'s.

## How they were made

The addresses come from comparing each compiler's code with the upstream profile for `2.4-001213`, which was validated first, and no compiler data is stored here:

| What | Where to find it |
|---|---|
| `CodeGen_Generator` and its stages | the function with the `After code selection`, `After register` and `After schedule` trace strings; each stage is a call or return address next to one |
| `pcbasicblocks`, operand offsets | the loop after `After Peephole (after)`: operand start, count and size |
| Opcode table | the registrar that receives `add`, `=d,s,t`, `__I_add`; the table's size is the `memset` before it |
| Allocator | the driver cites `Coloring.c`; it calls simplify, then the colourer with simplify's result |
| Allocator tables | the helpers at the start of simplify and the colourer: `k`, the volatile mask, the next saved register |
| Scheduler | `After schedule` calls the all-blocks routine, which calls the per-block one, which calls the ready selector |

## What differs between the builds

| Field | 2.3 | 2.4 | 3.0.3 | 3.0b52 |
|---|---|---|---|---|
| Instruction header | 52 bytes, opcode at 0x20 | the same | 52 bytes, opcode at 0x20 | 60 bytes, opcode at 0x28 |
| Operand size | 14 | 22 | 22 | 22 |
| Immediate, memory value | +2 | +4 per upstream | +2 | +2 |
| Inline immediate value | +6 | +4 per upstream | +14 | +14 |
| Label record pointer | +2 | +4 per upstream | +2 | +2 |
| Opcode table | 1103 entries of 42 | 1120 of 42 | 1122 of 44 | 1122 of 44 |
| Register classes | 6 | 7 | 7 | 7 |
| Reserved GPRs | `zero at k0 k1 gp sp` | the same | also `ra` | also `ra` |

The allocator's node (30 bytes) and edge records, and the scheduler's node (28 bytes), are the same in all four. The names of register classes above FPR are carried over from 2.4 and are unverified.

## Frame and spill routines in 3.0b52 (kdframe1)

The profile does not name these, and `tools/mwdump.py` does not dump frame offsets. They were read statically, and the behaviour is described in `docs/compiler-id.md` "Stack-slot order (kdframe1)". In the allocator's 30-byte node, +4 is the variable object, +0x14 the flags (1 spilled, 4 coalesced away, 8 root of a coalesced group). An object's info block is at +0x28; byte +0x2e there takes 0x10 for "coalesced root", and the frame offset is at +0x30.

| Address | What |
|---|---|
| `0x435690` | locals layout: rounds of alignment 1 to 0x2000 over the list at `0x5b6568`, then the parameter-home list at `0x584478` |
| `0x4a0d30` | gives one object the next slot down (bump allocator `0x5b63a8`) |
| `0x476930` | appends an object to the locals list |
| `0x435870` | parameter homes (prepends to `0x584478`) |
| `0x4bc7b0`, `0x4bc7e0` | graph build with copy coalescing (`0x4bc200`) and root marking (`0x4bc480`) for one class or all classes |
| `0x517580` | spill rewriter; its first call `0x5173e0` assigns spill slots in node order |
