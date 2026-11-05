# mwcc_patch

`patch.py` applies small, named byte patches to a public Metrowerks CodeWarrior PS2 compiler (`mwccps2.exe`) and writes the result to a new file. It was written for the patched-build experiment in `docs/compiler-id.md`. That experiment found no small patch set that reproduces the game's code generation, so **no patched compiler is used by the build**, and adopting one would need the owner's approval.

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

In all four, `.text` starts at virtual address `0x401000` and file offset `0x400`, so a file offset is the address minus `0x400c00`.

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

### `move_qmove` (3.0-011126)

The processor setup routine's R5900 case stores the general register move opcode in a word variable (`0x57dc3a`). 3.0 stores `dmove` (0xab, emitted as `daddu rd,rs,$zero`), and 2.x stores `qmove` (0x1a3, `paddub`). The patch changes the immediate of that store, at file offset `0x35d36`, from `ab00` to `a301`. Output hash: `bcdc0a85f7cadb7bd5e3f0af99e089f2219e30d526c5aac82ef93c900d1949ca`.

## Testing a patched build

Put each output in its own folder under a `--cc-root`, named `mwcps2-<base>+<patch>` so that `fp.py compile`'s default `mwcps2-*` pattern picks it up, then use `fp.py compile` and `fp.py rank` as usual (`tools/compiler_fp/README.md`). The patches reproduce exactly what `rank --norm ra` (for `ra_sd`) and `--norm moves` (for `move_qmove`) predicted.

## Limits

- `ra_sd` changes only the prologue and epilogue opcode for register 31. Exception-table or debug records that describe the save are not changed.
- Neither patch touches branch-likely use, scheduling or any optimiser pass. `docs/compiler-id.md` explains why those differences are not byte patches.
