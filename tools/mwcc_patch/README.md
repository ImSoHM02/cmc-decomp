# mwcc_patch

`patch.py` applies small, named byte patches to a public Metrowerks CodeWarrior PS2 compiler (`mwccps2.exe`) and writes the result to a new file. It was written for the patched-build experiment in `docs/compiler-id.md`. That experiment found no small patch set that reproduces the game's code generation. The owner later ruled (2026-11-06) that the game and the runtime build with 2.3-991202 plus `ra_sd`, and approved (2026-11-08) further patches and ported passes. `patch.py` writes the byte patches and `port_passes.py` adds the passes; `tools/download_tools.py` runs both from the public bases and checks each output's SHA-256. The build in use, with the list of its patches and passes, is stated in `docs/contributing.md` "Goal" and `docs/toolchain.md` section 1 (one row per suffix in 5.2); this README describes each patch's bytes.

Never commit a compiler executable, patched or not. The script holds only the few bytes it checks and replaces.

## Usage

```
python -I tools/mwcc_patch/patch.py --list
python -I tools/mwcc_patch/patch.py --base 2.3-991202 --in <dir>/mwccps2.exe --out <other dir>/mwccps2.exe ra_sd
```

The script checks the SHA-256 of the input against the named base, checks the old bytes of every edit before writing, and refuses to overwrite its input. Copy `LMGR326B.DLL` (the licence stub, see `docs/compiler-id.md`) next to the output. Run a new output once on its own, with a timeout, before using it in bulk.

## Bases

| Base | Source | SHA-256 of `mwccps2.exe` |
|---|---|---|
| `2.3-991202` | decomp.me `ps2_compilers` bundle, `mwcps2-2.3-991202/mwccmips.exe` | `cb17a8aaa62dd423c6d8aeced465446b3802d523e36b3e9259aaab0727e3a9e7` |
| `2.3.3-000906` | decomp.me `mwcps2-2.3.3-000906` | `6375fd27814a1cb7eddbc229ecbd15b57d83562f95be23804f0a06ad4814e2df` |
| `2.4-001213` | decomp.me `mwcps2-2.4-001213` ("Version 2.4 (Engineering Build 0017)") | `98d3fb6fc362c6b28208e1cc05ff25e32b7c78ffca0c3114cde5392a67c06294` |
| `3.0-011126` | decomp.me `mwcps2-3.0-011126` | `0e16a5d6205101f840f85c02664f21cd63b39a0dec2dff417b3a61b4477f0e00` |
| `3.0.3-020716` | decomp.me `mwcps2-3.0.3-020716` | `c894c769efbce7938f7c334ee408e6e3c1fae2da033e02cbdecfe9f88210f236` |

In all five, `.text` starts at virtual address `0x401000` and file offset `0x400`, so a file offset is the address minus `0x400c00`.

## Patches

### `ra_sd` (2.3-991202, 2.3.3-000906 and 2.4-001213)

Saves and restores `$ra` with `sd`/`ld` instead of `sq`/`lq`; the `$s` registers keep `sq`/`lq` and the 16-byte slots, as in the game's frames.

The 2.x compilers emit every callee-saved GPR save and restore from one routine that walks registers 31 down to 0. It passes a single opcode to the instruction builder: `sq` (index 0x1a5 in 2.3, 0x1a9 in 2.3.3 and 2.4) on save and `lq` (0x1a4 or 0x1a8) on restore. 3.0 changed that routine to use separate `$ra` opcode variables, set to `sd` and `ld`. The patch does the same with a jump to a small routine in the unused zero bytes after the last function in `.text`:

| Base | Edit | File offset | Old bytes | New bytes |
|---|---|---|---|---|
| 2.3 | `.text` VirtualSize, so the routine is mapped | `0x180` | `26890e00` | `008a0e00` |
| 2.3 | `push 0x1d; push ebx; push 0; push ebp; push eax` becomes `jmp 0x4e9930` | `0x9eabc` | `6a1d536a005550` | `e96fa204009090` |
| 2.3 | the new routine: redo the pushes, then if `ebp == 31` replace the opcode with `sd` (0xc1) on save or `ld` (0x91) on restore, push it and jump back | `0xe8d30` | 34 zero bytes | see `--list` |
| 2.3.3 | `.text` VirtualSize | `0x180` | `16c90e00` | `00ca0e00` |
| 2.3.3 | the same `jmp`, to `0x4ed920` | `0xa107c` | `6a1d536a005550` | `e99fbc04009090` |
| 2.3.3 | the new routine, with `sd` = 0xc3 and `ld` = 0x93 | `0xecd20` | 34 zero bytes | see `--list` |
| 2.4 | `.text` VirtualSize | `0x180` | `2a431000` | `00441000` |
| 2.4 | `push 0x1d; …; mov eax,esi; push eax` becomes `jmp 0x505330` | `0xa3f02` | `6a1d536a005589f050` | `e929080600` + 4 `nop` |
| 2.4 | the new routine, as for 2.3 with `sd` = 0xc3 and `ld` = 0x93 | `0x104730` | 36 zero bytes | see `--list` |

The opcode indices come from each build's opcode registration table. Output hashes: 2.3 + `ra_sd` = `f79720367e9c75b1e8ee0dbc4b564804b6829fe87599a13b50c9afd30b3bda5f`, 2.3.3 + `ra_sd` = `db293eedc0ddad1be8f290fc49819cc030de46f4a57342f01317c72d5ea6539c`, 2.4 + `ra_sd` = `7d295f51ab25295ca12c604b8917fd6e0c85ed47cc35e409111a7090e3c4e26a`.

### `ra_reserved` (2.3-991202 and 2.4-001213, with `ra_sd`)

Reserves `$ra` from allocation, as 3.0 does, so `k` is 25. The register setup at `0x4a90d0` writes 2 into the reserved table at `0x508798` for `zero`, `at`, `k0`, `k1`, `gp` and `sp`. The patch replaces `xor ecx,ecx; test ebx,ebx; jle` at file offset `0xa85ef` (just after those stores, on every path) with a `jmp` to a cave at `0x4e9960` that also writes 2 to byte 31, then runs the replaced instructions. The cave finds the table relative to itself (`call`/`pop`), because the compiler can be loaded at another base and new code gets no relocation entries. The volatile list built later from the same table then leaves `$ra` out. Output hash with `ra_sd`: `b597e0ef7812dd614d2d8bdf0e15a7ec93f3a01ceb8d60b06984b7556053cd63`.

In 2.4 the same stores are at `0x4af415` and the table is at `0x5629b8`. The patch replaces `xor eax,eax; jmp short 0x4af488; mov eax,eax` at file offset `0xae87a` (reached on every path; the 2-byte filler before the loop at `0x4af480` is not a branch target, and no relocated word is in the six bytes) with a `jmp` to a cave at `0x505360`, after `ra_sd`'s, that writes 2 to byte 31 (`0x5629d7`) and then runs the replaced instructions. Output hash with `ra_sd`: `6af51d3bbfd1b7064e5f0fe97fce9218358c1332d64fa2b13f4c541e1bf738f1`. Lane cbase24 used it for the 2.4 experiment (`docs/compiler-id.md`, "2.4 base (cbase24)"); the build does not use it.

### `ge_vreg` (2.3-991202, with `ra_sd`)

Branches on `x >= y` through a compare in a new virtual register, as 2.3.3 does, where 2.3 makes a `bge` pseudo-instruction expanded through `$at`. Three edits: the GE case of the compare-and-branch lowering at `0x494914` (file offset `0x93d14`, 0x65 bytes) rewritten as 2.3.3's; the 32-bit fallback of the GE-constant helper at `0x4875d5` (0x2a bytes); and a 50-byte routine at `0x4e9980` that emits `slt` or `sltu` and the branch. `docs/compiler-id.md` "Patches" has the scores; the build adopted it with five compares respelled.

### `hilo_nops` (2.3-991202)

Two `nop` slots between an instruction that writes HI/LO (`mult`, `multu`, `div`, `divu`, `mthi`, `mtlo`) and a following `mfhi` or `mflo`, as 2.3.3 does, where 2.3 gives them to `mfhi`/`mflo` followed by a HI/LO write. The hazard pass tests the current instruction's opcode flags for 0x20000 (`mfhi`, `mflo` in 2.3) and the following ones for 0x40000 (the HI/LO writers); the patch swaps the two masks in its four tests at `0x4a76d0`, `0x4a76e6`, `0x4a7705` and `0x4a772e` (file offsets `0xa6ad0`, `0xa6ae6`, `0xa6b05`, `0xa6b2e`). Immediates only, no cave. Output hash with `ra_sd`, `ra_reserved` and `ge_vreg`: `9f37d1f49b999f623daaf0ba5a0a83a326746f2965dacc0358f4b851a657b308`.

### `promote_cmp` (2.3-991202)

Compare operands always get the usual arithmetic conversions, as in 2.3.3, so a `u8`, `u16`, `s8` or `s16` operand of `<`, `<=`, `>`, `>=`, `==` or `!=` is promoted to `int` (known difference 1). 2.3's compare-operand conversion `0x46c330`, called by the six relational and equality builders, has a block at `0x46c3ea`-`0x46c5af` that keeps a narrow type: the same type on both sides, the same size and signedness, or an integer constant that fits the other operand's type. 2.3.3's twin `0x46e270` lacks it. The patch replaces the block's first 6 bytes, `8b4e0a8b470a` at file offset `0x6b7ea`, with `jmp 0x46c5b0; nop`, the call of the usual arithmetic conversion. Found by kd1study. Output hash with `ra_sd`, `ra_reserved`, `ge_vreg` and `hilo_nops`: `e08fc564fe94c2d4bc019de54c3bb87d12ea8a9012b11f85da6b2f9dcb6987a6`; with the four ported passes on top: `2d7b7dfbc355ffea4cbf91a2e7a509b56dd29306eb9f77944dd266c94da599e2`.

### `promote_cmp_ns` and `promote_cmp_nss` (2.3-991202)

Two narrower forms of `promote_cmp`, built by cpatch7 to score whether the game's compiler kept part of 2.3's block (`docs/compiler-id.md` "Difference 1 (cpatch7)"). Apply one of the three, not two. The block is three tests in a row: the same type (`0x46c3ea`), then the same size and signedness (`0x46c404`; a signedness mismatch already goes to `0x46c5b0`), then an integer constant on the right or the left (`0x46c443`, `0x46c4f3`). Each of `0x46c404` and `0x46c443` is reached only from the test before it.

- `promote_cmp_ns` keeps the first test: two operands of one type (`u8 == u8`, `u16 field == (u16)x`) keep it, everything else is promoted. `8b51028b6802` at file offset `0x6b804` becomes `jmp 0x46c5b0; nop` (`e9a701000090`). Output hash with `ra_sd`, `ra_reserved`, `ge_vreg` and `hilo_nops` (`2.3-991202-ra_sd-k25-ge-hl-pcns`): `23e2d918098fbce49a2d35263adbb24f2d1629c0b53a731c4daef31041b099ce`; with the four ported passes (`-df-pl-ff-fa-pcns`): `29aef579a8095ea5afe7b5312ac18d478755fb75e6de046387263f3fe3cec959`.
- `promote_cmp_nss` keeps the first two tests, so only a compare against a constant is promoted (and mixed types, as before): `char < signed char` stays narrow here and is promoted with `promote_cmp_ns`. `803f320f85a7000000` at file offset `0x6b843` becomes `jmp 0x46c5b0` and four `nop`s (`e96801000090909090`). Output hash (`-pcnss`): `75633174d17a618f3ff747f49ee6b5c9974359e3d8c573c23cf222d305130d6f`; with the four ported passes (`-df-pl-ff-fa-pcnss`): `575c7a1eebeeb1d282ad5c368f6646b8acc544332ef797fe9f005a76cc2d36d4`.

### `promote_cmp_rel` (2.3-991202, with `ra_sd`)

Relational operators (`<`, `<=`, `>`, `>=`) always promote their operands, as in 2.3.3; `==` and `!=` keep the same-type shortcut and promote the rest, as with `promote_cmp_ns`. The six compare builders already tell `0x46c330` which kind they are: their third argument, which 2.3 never reads, is 0 from the four relational builders (`push 0` at `0x472198`, `0x472388`, `0x472568`, `0x472758`) and 1 from `==` and `!=` (`0x472b3a`, `0x472d5a`). The patch replaces the 6 bytes at `0x46c3ea` with `jmp 0x4e99c0; nop`; the cave there (22 bytes in the `.text` slack after `ge_vreg`'s routine, so it shares `ra_sd`'s section-size edit) tests the third argument, jumps to `0x46c5b0` when it is 0, and otherwise runs the 6 replaced bytes and returns to `0x46c3f0`. It also carries `promote_cmp_ns`'s edit at `0x46c404`. Output hash with `ra_sd`, `ra_reserved`, `ge_vreg` and `hilo_nops` (`2.3-991202-ra_sd-k25-ge-hl-pcrel`): `4152ab9639b5e19e7485b0a6d6c7d2756b79653b6408077ce4d4bd76c387e689`; with the four ported passes (`-df-pl-ff-fa-pcrel`): `9fe4f5362f989b421aec9d702bdb579b367e54aa6617fdffa595a7eca37eba97`.

### `loopinv_reset` (2.3-991202, with `ra_sd`)

Makes the IR optimiser's loop-invariant code motion move nothing, as it does in 3.0-011126, so invariants leave a loop only through the back end's pass, which skips every loop that contains a call (in both compilers). In 3.0-011126, `MoveInvarianceInAddressExpr` (`0x4deba0`) ends with a call of `0x4c3d20`, which recomputes the flags of every IR node and clears the loop-invariant bit 0x100 that the invariance analysis (`0x4dc8e0`) set just before; the motion (`0x4dd7bf`, "Found loop invariant") then finds no marked expression. 2.3's twin `0x4cab10` has no such call. The patch replaces `0x4cab10`'s epilogue at file offset `0xc9fdb` (`83c4085d5e5bc3` and five zero bytes of padding) with `call 0x4e99d8` and the same epilogue, and puts a 38-byte routine at `0x4e99d8` (after `promote_cmp_rel`'s) that clears bit 0x100 on every node of every block (block list `0x50c380`, found from the return address so that it needs no relocation). Output hash with `ra_sd`, `ra_reserved`, `ge_vreg`, `hilo_nops` and `promote_cmp_rel`: `f6b5012db1f71ea7499c2712ed8ef8cda32584dfbf52e8c0a2d7e31cc71c502b`; with `port_passes.py`'s four passes on top (`2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc`): `fc42f5feba38e7de675a6f080706040c042c36f0d8efe24b397356f114aebc85`. `docs/compiler-id.md` "Loop invariants (cpatch8)" has the evidence.

### `load_hoist` (2.3-991202)

Lets the back end's loop-invariant pass move a load through a pointer out of a loop that has no store, as 3.0-011126 does (known difference 32). Both compilers' passes (2.3 `0x4a3de0`, 3.0 `0x4aca70`) ask a per-instruction test (2.3 `0x4a3a10`, 3.0 `0x4ac6f0`) whether an instruction is invariant. For a load (instruction flags `0x20002`) 2.3 returns "no" whenever the access goes through a pointer (flag `0x20`) and compares only a load of a named object with the loop's stores (`0x4a39a0`). 3.0 has no pointer refusal: it checks every load against every store of the loop (flags `0x40004`) with a new back-end alias analysis (`0x4ac690`, pairwise test `0x4a5af0`, set up by `0x4a59e0` in the pass's driver). 2.3 has no such analysis, so the patch takes the part of 3.0's rule that needs none: a pointer load is invariant when the loop contains no store. The test's tail, `0x4a3a58`-`0x4a3a9d` (file offset `0xa2e58`, 70 bytes), is rewritten in place with the same named-object path and a store scan that walks the loop's blocks as `0x4a39a0` does; the scan's next-block step is 4 bytes in the zero padding at `0x4a3a08` (file offset `0xa2e08`), and it returns "no" through the function's own early exit at `0x4a3a48`. No cave and no section-size edit. The pass's later test (`0x4a3aa0`: a pointer load moves only from the loop's header block) and the eligibility test that skips any loop with a call (`0x4a3cc0`) are unchanged and the same as 3.0's. Output hash with `ra_sd`, `ra_reserved`, `ge_vreg`, `hilo_nops`, `promote_cmp_rel` and `loopinv_reset` (`2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh`): `118f4c5c2064feba2e4fffa7c4a0985137ee8bd7cd0cdf13c3bce2ad45337e49`; with `port_passes.py`'s four passes (`2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh`): `24aea228b766e64a13b3cd24327cd928378449633b68302054498f2c02297302`. `docs/compiler-id.md` "Load hoist (cpatch9)" has the probes.

`loop_limit200` (2.3-991202, not in any build) raises the same pass's size limit from 2.3's 100 instructions to 3.0's 200: the 10 bytes at `0x4a3d13` (file offset `0xa3113`), `cmp ecx,0x64; jg; mov eax,1`, become `cmp ecx,0xc8; jg +1; inc eax; nop` (`eax` is 0 there). cpatch9 scored it and dropped it: one function got worse and none closer.

### `sr_callskip` and `sr_callshl` (2.3-991202; not in any build)

Two tries at known difference 3 (cpatch10). 2.3's IR strength reduction is in the per-loop routine `0x4ca200`: a first scan of the loop's expressions (`0x4ca787`) asks `0x4c84b0` whether each is a candidate and marks it (node flag `0x800`), a second (`0x4ca845`, "Found reduction in strength" at `0x4ca8e8`) rewrites the marked ones. Both run when `0x50d14d` is clear and `0x50d153` is set. `sr_callskip` sends a loop that contains a call (an IR node of type `0xb`) past both scans: the `je` at `0x4ca781` goes to a cave that walks the loop's blocks (bit set `0x50c620`) and their nodes. `sr_callshl` instead wraps the call of `0x4c84b0` at `0x4ca7e0` and refuses only a shift candidate (node type 3, operator `0x11`, i.e. `i * 2^k`) in such a loop. Both caves sit at `0x519230`, in the zero slack of `.rdata` (VirtualSize `0x22d` raised to `0x400`, execute permission added; the compiler has no ASLR flag, and the cave finds its globals from its own address anyway). Each gives `func_002ADD50`'s shape on kdsurvey1's `c1` and leaves every other probe as before, but both lose exact game functions (14 and 12): the game does reduce in loops with a call (`func_002AC200`, `func_0030C3B0`), so the rule they encode is wrong. `docs/compiler-id.md` "Call-loop strength reduction (cpatch10)".

### `move_qmove` (3.0-011126)

The processor setup routine's R5900 case stores the general register move opcode in a word variable (`0x57dc3a`). 3.0 stores `dmove` (0xab, emitted as `daddu rd,rs,$zero`), and 2.x stores `qmove` (0x1a3, `paddub`). The patch changes the immediate of that store, at file offset `0x35d36`, from `ab00` to `a301`. Output hash: `bcdc0a85f7cadb7bd5e3f0af99e089f2219e30d526c5aac82ef93c900d1949ca`.

### `blockend_nop` (3.0.3-020716)

The nop-fill pass's per-block routine (`0x4b0f00`) pads a block whose last instruction is a load with one `nop`, with no interlock test; inside a block a load gets one only when the processor flag `0x57db4f` is clear (hazard1). The patch rewrites the block-end test (`0x4b11d5`-`0x4b11f5`, in place) so a load gets no `nop` when `0x57db4f` is set, and keeps the opcode-flag `0x5000` case. The exe carries base relocations and may be loaded at another address, so the table operand's `.reloc` entry moves to its new place and the page block's padding entry becomes the flag operand's (two 2-byte edits, block size unchanged). Output hash: `4e3d1f1dc07912c3144409d6964a884b7f425cb1896fae322cfcc73a4e5eb66c` (`3.0.3-020716-bn`, the PS2 layer's compiler since hazard2).

## Testing a patched build

Put each output in its own folder under a `--cc-root`, named `mwcps2-<base>+<patch>` so that `fp.py compile`'s default `mwcps2-*` pattern picks it up, then use `fp.py compile` and `fp.py rank` as usual (`tools/compiler_fp/README.md`). The patches reproduce exactly what `rank --norm ra` (for `ra_sd`) and `--norm moves` (for `move_qmove`) predicted.

Every change to the build's compiler adds its `tools/mwdump.py` profile in the same lane: `tools/mwdump_profiles/mwcps2-<build>.json` with the new SHA-256, after checking every address the previous profile names against the new binary (`tools/mwdump_profiles/README.md`). Without it `mwdump.py` refuses the compiler.

## Limits

- `ra_sd` changes only the prologue and epilogue opcode for register 31. Exception-table or debug records that describe the save are not changed.
- No byte patch touches branch-likely use, scheduling or any optimiser pass (the passes `port_passes.py` adds are below; `docs/toolchain.md` section 1 states the current build, and 5.2 what each patch and pass changes): `ge_vreg` changes how one compare is lowered, `hilo_nops` the slot count of one hazard rule and `promote_cmp` which type the front end gives a compare's operands. `docs/compiler-id.md` explains why the other differences are not byte patches.
- The short-loop padding and the `div.s` spacing that the game has (differences 4, 5 and 21) come from two passes 2.3.3 added, `padloop` and `dividefix`. 2.3 has no code for either, so they have to be ported (about 0x270 bytes), not patched. `port_passes.py` does that, and the build uses it (cpatch4): it copies both routines from your own 2.3.3 binary into a new section `.cpat` of `2.3-991202-ra_sd-k25-ge-hl` and calls them from 2.3's pass sequence (`python -I port_passes.py <2.3.3 mwccps2.exe> <2.3-991202-ra_sd-k25-ge-hl mwccps2.exe> <out> dividefix padloop`, with the venv's Python, which has `capstone`). No byte of 2.3.3 is in the repository. Output hash with both passes: `47f4e061cd009bd0d09efa2852ef5b70022feffdf9e4ca88d1da0f5656190337`. `docs/compiler-id.md` "Differences 1, 4, 5 and 21" has the addresses and the scores (11 gained, none lost). cpatch5 added `usefloatacc` (2.3.3's second `add.s`/`sub.s` fusion head, copied) and `fast_fptosi` (2.4's float-to-int check, written out for 2.3) to the same section; `docs/compiler-id.md` "Differences 2 and 7". Output hash with all four: `8c1401ba290e94643eb64356e6cc5ac124561142366d7dfed5dcdc836214bcc5` (on `2.3-991202-ra_sd-k25-ge-hl`), `2d7b7dfb...` (on `2.3-991202-ra_sd-k25-ge-hl-pc`).
- cpatch12 added `alignlabel`, 2.3.3's 8-byte label alignment in loops (difference 33), written out for 2.3 with no 2.3.3 bytes: the label handler marks a label's block when the block falling into it has loop weight 8 or more, and the layout appends a `nop` to the falling block when the label would be at 4 mod 8. The section grows to 0x600 bytes, 2.3's blocks to 0x34 bytes, and one base relocation entry is cleared (the layout hook replaces an instruction that had one). On `2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh` with all five passes it gives the game's compiler, `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al` (`ca2da00b64c43ae1184e32d04a0b695dccd0d5c3d06571e09781f3988d6dc389`); `docs/compiler-id.md` "Label alignment port (cpatch12)".
- cpatch13 added `alignlabel_empty` (with `alignlabel`): when the block falling into a marked label is empty (the block 2.3 starts after a call, which survives to the layout when a branch-likely copied the label's head), the `nop` goes into that block instead of being skipped, as 2.3.3's directive does. With all six passes on `2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh` it gives `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al2` (`fb59e83ec8e6f74df4c5316846e2e2fd1223aa82f4f97dd9f519c4230dbf84f4`). With `alignlabel_fill` (no pad after the nop fill's block-end `nop`) and `alignlabel_slot` (no slot fill from the head of a marked fall-through block; a 5-byte call at `0x4a7e87`) it gives the game's compiler in cpatch13, `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3` (`65a80586488fbfff6e17afd1e8b183ebf7db664295b3ddbdc9c1785823c5261a`). `alignlabel_bslot` was tried and is in no build. `docs/compiler-id.md` "Label alignment after branch-likely (cpatch13)".
- cpatch14 added `pipeline1`, 2.3.3's second-pipeline pass (difference 22), written out for 2.3 with no 2.3.3 bytes: in each block the second three-operand `mult`/`multu` or divide macro moves to `mult1`/`multu1`/`div1` when neither source comes from a multiply or divide (once per block), and any later one whose source comes from a pipe-1 instruction. The peephole call at `0x433d3c` (a relative call, no relocation) goes to a stub at `.cpat+0x600` that runs the pass first; the section grows to 0x800 bytes. With `-al3`'s eight passes it gives the game's compiler since cpatch14, `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1` (`2f79cc02e6cadb3cc72faaef3f8e8791baad5eefabeb140ea662e89300a417b0`). `docs/compiler-id.md` "Second pipeline (cpatch14)".
