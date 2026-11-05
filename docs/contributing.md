# Contributing: goals and rules

## Goal

A matching decompilation of **Yu-Gi-Oh! Capsule Monster Coliseum** (PlayStation 2, USA, `SLUS-20940`, v1.00), split with splat and checked with objdiff. Build target: `SLUS_209.40`, SHA-1 `7e40ec73e5d6c3f7712c144f50c2f37a44166cce`.

**Scope in C:** the game's own code, the CodeWarrior C++ runtime, zlib 1.1.3 and libpng 1.0.8. The Intrinsic Alchemy middleware and the Sony SDK and libc stay in assembly for now; they still rebuild byte-identical. Alchemy is reconsidered once the game code is done. Regions and addresses: `docs/recon.md`.

**The game's compiler is reconstructed.** The game code and the CodeWarrior runtime were built with a CodeWarrior PS2 build that isn't public (probably 2.5, 2001). They are compiled with the public 2.3-991202 build plus one documented patch (`tools/mwcc_patch`, `ra_sd`), the closest reconstruction found (`docs/compiler-id.md`, "Patched build experiment"). Game functions it reproduces count as "matched with the reconstructed compiler" and are reported apart from the other regions. One build is used for the whole game region: no switching builds per function or file, and no further patches without the owner's decision. Functions that miss on one of the known compiler differences stay `NonMatching`, with a row naming the difference.

There is no PC port goal. The project is AI-assisted, and says so in its README.

## Matching rules

- **Read first:** `docs/matching-notes.md` (the digest) before matching work. Full per-unit lessons are in `docs/matching-log.md`.
- **Matched** means objdiff 100% plus correct relocations, and the full build confirming the executable byte-identical. The percentage alone is not trusted.
- **No inline asm and no `#pragma` hacks** to force a match of compiled code.
  - Functions that were hand-written assembly in the original (crt0, syscall stubs, VU code) may be written as `asm` functions.
  - Pragmas the original source really used are allowed when the code evidence supports them.
- **About three serious attempts per function.** Then mark it `NonMatching` and give it a row in `docs/hard-functions.md`: what was tried, what the diff showed, the next step.
- **`NonMatching` code must be functionally equivalent.** Check it with `tools/equiv_check.py`, `tools/behav_check.py` and `tools/defuse_check.py`, and against the emulator where behaviour is in doubt.
- **The handbook:** `docs/game-engine.md` is the one place that explains how the game works. Anything new about the game goes there in the same change.
- **Names:** proposals go into `docs/proposed-names.md` for a batch rename.

### The natural-C rule

Source must be code a programmer of the time would plausibly have written. Rulings belong to the project's orchestrator; each one is recorded with its reason, and every accepted-with-evidence use has a row in the Fakematches section of `docs/hard-functions.md`.

**Refused:**
- empty `if`s or blocks;
- no-op or same-type casts and masks, self-assignment (`x = (u8)x;` on a `u8`);
- widenings or masks whose only effect is the register numbering;
- signedness casts that only steer a compare;
- narrowing an operand the target uses unnarrowed;
- `volatile`, `goto` and comma tricks, invented wrapper functions, reference tricks;
- dead stores, including inside an argument (`f(i = x)` with `i` never read);
- weak-symbol tricks;
- new pragma kinds;
- permuter junk (`x + (a - a)` and the like).

**Accepted as ordinary C:**
- typed literals; clamp and boolean ternaries; if/else clamps;
- variable reuse for a second job, field re-reads, repeated real statements;
- assignment inside an expression; `x = x | 1`; chained assignments; `/ 4.0f` for `* 0.25f` where the code shows it;
- `(v >> 16) & 0xFF` before a byte store; a narrowing the target shows with an instruction;
- a narrowing cast inside a call argument on a wider value;
- declared types chosen from codegen evidence (`int` against `long`, or 64-bit and 128-bit types, when the compiler treats them differently);
- another spelling of the same address (`&s.a + 2` for `&s.c`);
- library code written for N items with N = 1;
- C99 compound literals.

**Accepted only with evidence (a listed fakematch each):**
- one-pass loops, where a compiler dump shows loop motion;
- module-local inline helpers that do real work, where there is a repeated block or inline-time temps;
- a helper's check written out at a call site (a second copy of the helper is refused);
- stand-ins for the pool literals of stripped functions, matching a sibling's literal run;
- compiled-out debug checks, where the binary shows debug remains;
- header views that differ from the definition, where callee or numbering evidence shows the original's prototype differed.

**Original-code stand-ins** are not allowed unless the owner approves that policy later.

## Repository rules

- **No game data:** never commit game assets, disc images, extracted content, original assembly or binaries. Users supply their own disc image, verified by hash; it lives in ignored folders. Game content the code reads as data sits in data-only units with no source, taken from the user's files at build time.
- **Clean room:** never use leaked or copyrighted source code, including any leaked Sony SDK or Alchemy SDK material.
- **Imported code** keeps its attribution: its first line names the source project and path, and `CREDITS.md` lists every source and its licence. Don't prune unused functions from imported source; the linker dead-strips them.
- **Credit** the people whose research we use (modders, cheat authors, tool authors) in `CREDITS.md`.
- **Generated files:** the progress section of the README and `docs/progress/*.svg` are regenerated by the build and never edited by hand.
