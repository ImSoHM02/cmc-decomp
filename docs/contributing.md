# Contributing: goals and rules

## Goal

A matching decompilation of **Yu-Gi-Oh! Capsule Monster Coliseum** (PlayStation 2, USA, `SLUS-20940`, v1.00), split with splat and checked with objdiff. Build target: `SLUS_209.40`, SHA-1 `7e40ec73e5d6c3f7712c144f50c2f37a44166cce`.

**Scope in C:** the game's own code, the CodeWarrior C++ runtime, zlib 1.1.3, libpng 1.0.8 and the Intrinsic Alchemy v3.0 middleware with its PS2 layer. zlib and libpng are linked from their official sources, and Alchemy is decompiled and linked unit by unit with the build its code was made with; the README's "Progress" section gives the share of each part linked from C. The Sony SDK and libc, and the small Alchemy object after zlib, stay in assembly by the owner's decision; they still rebuild byte-identical. Regions, addresses and each region's compiler: `docs/toolchain.md` section 1.

**The game's compiler is reconstructed.** The game code and the CodeWarrior runtime were built with a CodeWarrior PS2 build that isn't public (probably 2.5, 2001). They are compiled with `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1-cp`, the build `config/cflags.txt` names: the public 2.3-991202 build with seven byte patches (`tools/mwcc_patch/patch.py`) and ten passes added by `tools/mwcc_patch/port_passes.py` (`dividefix`, `padloop` and `usefloatacc` from 2.3.3-000906's code; `fast_fptosi`, the four `alignlabel` passes, `pipeline1` and `cprop_imm16` written for 2.3). `tools/download_tools.py` makes it from the public bases. This paragraph and `docs/toolchain.md` section 1 are the current statement of the build; `docs/toolchain.md` 5.2 has one row per suffix (what each patch or pass changes, and why), and other docs point here rather than repeat the list. It is the closest reconstruction found (`docs/compiler-id.md`, "Patched build experiment" and the sections after it). Game functions it reproduces count as "matched with the reconstructed compiler" and are reported apart from the other regions. One build is used for the whole game region: no switching builds per function or file, and no further patches without the owner's decision. Functions that miss on one of the known compiler differences stay `NonMatching`, with a row naming the difference.

There is no PC port goal. The project is AI-assisted, and says so in its README.

## Before you start

- `docs/README.md` maps the documentation.
- Read `docs/matching-notes.md` (the digest) before matching work. Full per-unit lessons are in `docs/matching-log.md`.
- The handbook, `docs/game-engine.md`, is the one place that explains how the game works. Anything new about the game goes there in the same change, with its evidence and `[confirmed]`, `[likely]` or `[guess]`. A fact found wrong is fixed, and the old belief goes to the handbook's Corrections.
- Whoever learns how a compiler, SDK, library or tool behaves adds it to `docs/toolchain.md` (by tool, with lane and evidence) in the same commit.
- Make about three serious attempts per function, then mark it `NonMatching` and give it a row in `docs/hard-functions.md`: what was tried, what the diff showed, the next step.
- Names go in as rows of `config/renames.tsv` with a source tag; a name not yet sure is a row of `docs/proposed-names.md` "Proposed". The style is in "Naming" below.

## How changes are accepted

The words the docs use for the process:
- The owner is the person who holds the repository. The owner decides scope, compilers and policy, reviews changes to the tools, and is the only one who pushes. The repository is private: a question or a missing piece goes to the owner, not to an issue tracker.
- A lane is one unit of delegated work (a unit to match, a tool, a doc fix) done on its own branch in its own worktree. Its name (`cdraft30`, `docs4`) appears in the logs, in `config/renames.tsv` and in the ruling log as an anchor.
- A brief is the written task a lane starts from: its targets in order, the files it may change, and the commit its branch starts at.
- The orchestrator is the coordinator that writes the briefs, decides rulings on new constructs (the ruling log, `docs/rulings.md`), and merges finished lanes. A contributor working without one asks the owner.
- A hand-off is the note a lane leaves in `handoff/LANE.md` when it stops: what it finished, what is open in order, and anything the next lane needs. `docs/open-work.md` is generated from them.
- A merge brings a lane's branch into `main`, after the checks below pass again on the merged tree.

A change is accepted when it passes these, in order (commands from the repository root; `docs/building.md` has the details):
1. The build is byte-identical (S1): `python configure.py`, then the venv's ninja on `build/SLUS_209.40.ok` prints `OK: build/SLUS_209.40 is byte-identical` from a fresh marker. `bash tools/lane/ok.sh` runs both (`docs/building.md` "Lanes").
2. The gates add nothing new. `bash tools/lane/gates.sh LANE` (after `tools/lane/setup.sh LANE BASE` saved the starting report) rebuilds, writes objdiff's report and runs the four checkers (`equiv_check`, `behav_check`, `defuse_check`, `data_check`). No `WARN` or `HIT` that `config/gate_known.txt` does not list, and `tools/score.py` shows no function got worse (`tools/README-gates.md`).
3. Linked drafts check clean. `bash tools/linkcheck.sh` ends with `EXIT 0` for the functions in `config/linkcheck.txt` (S3).
4. The standards hold on the new lines. `python tools/standards_lint.py --diff BASE --no-detail` prints no `REFUSE`, and `python tools/proselint.py FILES` has no new hit on the prose and comments the change wrote (`docs/building.md` "Standards lint", "Prose check").
5. The rows and docs come with the change: a `docs/hard-functions.md` row for each new `NonMatching` function (kind and equivalence level); game facts in `docs/game-engine.md` with a confidence tag; compiler and tool behaviour in `docs/toolchain.md`; a matching lever as one line in `docs/matching-notes.md` with the detail in `docs/matching-log.md`; names as `config/renames.tsv` rows and a comment above each function whose purpose was worked out; the lane's hand-off.
6. C that no ruling covers waits for one, and the orchestrator records it in the ruling log before the merge.

The orchestrator merges, runs steps 1 to 4 on the merged tree, applies the rename rows (`docs/building.md` "Renaming symbols") and regenerates the progress files; the owner pushes.

## Standards

The bytes decide whether code is right. These rules decide whether it is acceptable, and a change has to pass both. Each rule has a number that rulings, `hard-functions.md` rows, reviews and the lint cite, and one of three verdicts:

| Verdict | Meaning |
|---|---|
| refused | Not merged, even when the bytes match. |
| counted | Merged, and counted as debt in the progress report until someone clears it. |
| listed | Accepted only with evidence and a row in `docs/hard-functions.md`. Also counted. |

`tools/standards_lint.py` checks the rules marked "lint" in every gate run. Each hit names the rule, the file and line, the offending text and the fix. Exceptions it must allow are lines in `docs/standards-exceptions.tsv`, each with its ruling's date and reason.

### Matching

**S1 Exact and linked.**
- *Exact:* objdiff shows 100% with correct relocations (every call and reference names the right symbol; the project scores relocations strictly, `functionRelocDiffs: name_address` with `name_data_refs`), compiled inside its real unit together with every other function of that unit. A function that is exact only in a scratch file, or that pushes a neighbour below its starting score, is not exact. Fix the shared declarations and leave the neighbour alone.
- *Linked:* the body is compiled C in the build (not behind `NON_MATCHING`), and the full build prints the OK line (`build/SLUS_209.40.ok`) from a fresh build marker, confirming the executable byte-identical. A body that is exact in the objdiff base object but differs once linked (a scheduler tie that flips with its neighbours, a callee inlined differently) is guarded and doesn't count. The rulings say how functions that the build keeps in assembly for unit reasons are counted (the big-unit rule for Alchemy units with their own data, and template members emitted out of order).
- A percentage alone is never trusted. Checked by: the build, objdiff.

**S2 Real units and flags** (refused).
- Units follow the original's source files as far as the evidence shows. `docs/units.md` records each cut and its evidence, marked proven or guess. A guessed cut may move while its unit is still `INCLUDE_ASM` (a `config/main.yaml` edit and `configure.py --split`); a proven cut changes only with new evidence.
- One compiler build per region: the reconstructed 2.3 build for the game and the CodeWarrior runtime, 3.0b52-030722 for Alchemy, 3.0b38 for zlib and libpng. No switching builds per function or file. Flags are per file in `config/cflags.txt`, with their evidence in `docs/compiler-id.md`. A file whose flags differ from its region's (for example `-sdatathreshold N`) needs evidence in that file's own code, such as its `$gp` small-data use.

Checked by: review, the build.

**S3 `NonMatching` code is functionally equivalent** (refused otherwise).
- A guarded body sits behind `NON_MATCHING` while the original's assembly is linked. Check it with `tools/equiv_check.py`, `tools/behav_check.py` and `tools/defuse_check.py` (no new `WARN` or `HIT`; a `SOFT` someone has read goes in `docs/soft-triage.md`), and against the emulator where behaviour is in doubt. A finding reviewed as the same value may take a `config/gate_known.txt` entry under S18.
- A draft whose objdiff base object compiles differently from the linked object is judged on the linked object: `tools/lane/trycheck.sh UNIT FUNC` gives OK from equiv_check and behav_check there, its `UNIT FUNC` line goes in `config/linkcheck.txt`, and the merge runs `tools/linkcheck.sh` after the gates.
- Its `hard-functions.md` row says how far it was checked: `static` (the three checkers) or `runtime` (a saved scenario in `tests/behaviour/` gave the original's results). Progress counts the two apart.
- `NonMatching` code behaves like the binary even where that looks wrong. A bug in the original stays in the C, with a comment, and is described in the handbook.

Checked by: the gates, review.

### Compiled code

**S4 No assembly** (refused). No inline asm in compiled code. Assembly that is not yet decompiled stays as `INCLUDE_ASM`; that is unfinished work, not an exception. The owner's exceptions, each a line in `docs/standards-exceptions.tsv` with its evidence:
- Functions that were hand-written assembly in the original (crt0, syscall stubs, VU code, frameless VU0 routines MWCC does not emit from C) may be `asm` functions.
- A one-line inline `asm` statement for a system instruction C can't express (`mfc0`/`mtc0`, `sync`, `ei`/`di`, cache ops), where the target has that instruction in the middle of compiled code; everything else in the function stays C (owner, 2026-11-10).
- That `asm` may also hold the few instructions tied to the system instruction by a hand-picked register, when every function with that sequence shows the same register (owner, 2026-11-10; first case `mfc0`/`srl $a2`/`and`; log: alch253). Not for code the compiler would emit with its own registers, and not to steer scheduling elsewhere in the function.
- Inline `asm` blocks holding only VU0 macro, COP2 and 128-bit MMI instructions C can't express (`lqc2`/`sqc2`, `qmfc2`/`qmtc2`, `vmula`/`vmadd` and the like, `qfsrv`, `prot3w`), inside a function whose other code is compiled C (owner, 2026-11-11). Loops, index maths, calls and control flow around them stay C. Not for instructions the compiler emits itself, and not to steer the registers or scheduling of the C around them.
- igTraversal `apply`'s switch of `$sp` to the scratchpad and back (`sd $sp` to save, `addu $sp` to the scratchpad stack top, the restore after the traversal), as a small inline `asm` holding only those stack instructions; the traversal between them stays C (decided under the owner's delegation, 2026-11-20).

Checked by: lint.

**S5 No steering the compiler** (refused). Nothing whose only job is to push the compiler toward the bytes:
- pragmas the original didn't use, and any new pragma kind (per-function pragmas such as `opt_loop_invariants`, `explicit_zero_data` or `opt_propagation` used only to reach a match);
- `volatile`, except for hardware-register access (GS, DMA and VIF registers);
- optimisation barriers (`asm volatile("" ::: "memory")` and the like);
- `noinline`, `always_inline` and similar attributes on functions the original didn't mark;
- register pinning (`register int x asm("$s0")`), apart from S4's hand-picked register block.

Pragmas and build settings the original source really used are allowed when the code evidence supports them (Alchemy's inline settings are one; the rulings record each). The plain `register` keyword is ordinary C of the period. Checked by: lint, review.

**S6 No junk statements** (refused): empty `if`s or blocks; self-assignment and other no-op statements; dead stores, including inside an argument (`f(i = x)` with `i` never read); comma tricks; permuter junk (`x + (a - a)` and the like). `goto` is refused here too, shared failure tails included; an exception would be the owner's call. Two forms the rulings accept: explicit empty case groups (`case 1: case 2: break;`) where the jump table shows them, and commas in a `for` header where the step order sets the adds. Checked by: lint (empty blocks, self-assignment), review.

**S7 No steering casts** (refused): no-op or same-type casts and masks (`x = (u8)x;` on a `u8`); widenings or masks whose only effect is the register numbering; signedness casts that only steer a compare; narrowing an operand the target uses unnarrowed. Checked by: review.

**S8 No invented structure** (refused): invented wrapper functions, reference tricks, weak-symbol tricks. A module-local inline helper is allowed only under S18. The rulings name the provisional forms accepted while a class has no name yet (explicit `new`/`delete` sequences written as calls, explicit member destructor calls, base-class calls as `extern "C"` calls on `this`); each is rewritten when its class is named. Checked by: review.

### Source quality

**S9 No decompiler leftovers** (refused; placeholders counted). Every parameter and local has a real name and a real type. Refused:
- from m2c: `temp_v0`, `temp_r3`, `var_s0`, `var_r31`, `sp10`, `arg0`, `saved_reg_*`, `unksp*`, `M2C_ERROR`, `M2C_FIELD`, `?` types;
- from Ghidra: `undefined`, `undefined1` to `undefined8`, `param_1`, `local_10`, `uVar1`, `iVar1`, `CONCAT44`, `SUB41`, `ZEXT14`, `SEXT48`;
- from IDA: `_DWORD`, `_BYTE`, `_WORD`, `LODWORD`, `HIDWORD`, `__int8` to `__int64` as placeholder types, and its `v12` and `a1` names.

Names that only look alike are fine (`local_face`, `vtx0`). Placeholders for what nobody has named yet are counted: symbols named by address (`func_` or `D_` and the address, `FUN_`, `sub_`, `lbl_`, `DAT_`) and struct fields named by offset (`unk10`, `unk_10`, `field_0x10`, or a byte array covering unknown members). Padding named `padXX` ("Naming") is not a placeholder. Checked by: lint.

**S10 Fields by name** (refused; counted until the type exists). Members are reached by name (`this->refCount`). Offset access through a cast pointer, such as `*(s32*)((u8*)this + 0x48)`, is refused on a type that `include/` defines: add the field to the header instead (S11). On a type nobody has recovered yet it is counted. Checked by: lint.

**S11 Shared types, prototypes and inlines** (refused; counted while the headers are built).
- A struct, typedef or prototype that `include/` defines (`include/game/`, `include/alchemy/`, `include/sdk/sdk.h` for the Sony SDK functions the game calls, the library headers) is used from there. A private copy in a source file, or a local `extern` prototype for a function a header declares, is refused. A new type or field goes into the shared header in the same change; a field of a shared header goes through a `field` row in `config/renames.tsv` when it is renamed ("Naming").
- A type not yet in `include/` may be defined privately in the one unit that uses it, such as a game view type. That is counted, and the definition moves to `include/` when a second unit needs it.
- When a shared header has an inline or macro that produces the code, call it. Writing its body out at the call site needs S18 evidence.
- A prototype change in a shared header changes callers' code: check every dependent unit's score.
- Header views that differ from the definition are listed under S18.

Checked by: lint (duplicate definitions, local prototypes), review.

**S12 One name, one address, one definition** (refused). The executable is one link: every function and global name binds to one address and is defined in one unit, and every address has one name. Checked by: lint, over `config/symbol_addrs.txt` and the build's map.

**S13 Names with a source** (counted when a name has none). Names are proposed in `docs/proposed-names.md` and applied as rows of `config/renames.tsv`. The row's evidence column is the name's source: it opens with the source tag, then a space and the evidence, as in `REASONED returns the slot of an entry pointer, or -1`. The tags, strongest first: `SYM:<file>` (an official symbol or map file of a released build), `RTTI` (type, vtable or mangled names in the binary, including Alchemy's type data), `STR:"<text>"` (a string in the executable), `SDK:<library>` (released documentation or headers), `DECOMP:<project>` (another decomp of the same engine or library, credited), `SIBLING:<game>`, `DOC:<where>` (public community research, credited) and `REASONED` (named from what the code does). Real names from symbols, type data or strings are kept exactly as they appear, even where they break the house style; Sony SDK names follow the sdknames1 ruling. Placeholder names (S9) and names without a source are counted. Only legitimately released material is a source; never leaked builds, symbols or source. The style is in "Naming" below. Checked by: lint (counts).

**S14 Comments describe the code** (refused). A comment says what the code does, why an odd construct is there and what evidence supports it, or where the original has a bug. It never names the model, agent or tool that wrote the code, and it carries no lane or task IDs, rulings cited by lane name, local paths (a drive letter's or a home folder's), e-mail addresses, user names or attempt diaries. What was tried belongs in the function's `docs/hard-functions.md` row, and a ruling is cited there, not in the C. Repository docs follow the same rule, except that lane IDs may appear as log anchors (`log: cdraft23`). The hand mark in a generated `include/alchemy/` header carries no lane either (Repository rules); git history keeps who made the edit. Checked by: lint, review.

**S15 No new warnings, and the repository's format** (refused). A change adds no compiler warnings in the files it touches. The format is the repository's `.clang-format`, run with the clang-format version pinned in `docs/compiler-id.md` (19.1.7); other versions format differently. It applies to the files in `src/` and `include/` that a change touches, from 2026-12-01 on: nobody reformats a file a change doesn't otherwise touch, and the imported zlib and libpng files keep their upstream style. The formatter never sorts includes, since include order can change code and data order, and never reflows comments. An asm function goes between `// clang-format off` and `// clang-format on`, since its layout follows the original's instructions. Checked by: review (`clang-format --dry-run` on the touched files).

### Imports and other builds

**S16 Imported libraries stay as imported** (refused otherwise).
- zlib 1.1.3 lives in `src/zlib/` with `include/zlib.h` and `include/zconf.h`; libpng 1.0.8 lives in `src/libpng/` with its `png.h`, `pngconf.h` and `LICENSE`. Both come from their official releases at the versions `docs/compiler-id.md` identifies, and build with 3.0b38-030307. Their code is never pasted into a game unit.
- Each of the two folders gets an `UPSTREAM` file: the source URL and release, the licence, the checksums of the files as imported, and a "Local changes" list with one line per change and its reason (libpng's two `pngconf.h` edits are the known ones). Both folders have theirs (with SHA-256 sums the lint checks), and each keeps a `.clang-format` that disables formatting. Every later change is its own commit and has its line.
- The first line of every imported file names its source project, file and release URL. `CREDITS.md` lists every source and its licence. Respect each licence, and never copy unlicensed code.
- Don't prune unused functions from imported source: the linker dead-strips them.

Checked by: lint (checksums, once the `UPSTREAM` files exist), review.

**S17 Second builds**: dropped. This project matches one version, USA v1.00; Phase 0 found no symbols or second build to check against (`docs/recon.md`).

### Listed exceptions

**S18 Constructs accepted only with evidence** (listed). Each needs its evidence and a row in `docs/hard-functions.md`: the Fakematches section for a construct in the C, the function's own row for a `gate_known` entry.
- one-pass loops, where a compiler dump shows loop motion;
- module-local inline helpers that do real work, where there is a repeated block or inline-time temps;
- a `static inline` helper where the frame shows an inlined callee's locals placed after the caller's temporaries (ruling cdraft28); refused when it only shortens the code;
- a helper's check written out at a call site (a second copy of the helper is refused);
- stand-ins for the pool literals of stripped functions, matching a sibling's literal run;
- compiled-out debug checks, where the binary shows debug remains;
- header views that differ from the definition, where callee or numbering evidence shows the original's prototype differed;
- unit-local view types for a class nobody has recovered (an `Unk...` struct over the fields one unit uses), named for the class once it is known; also counted under S11;
- `config/gate_known.txt` entries: a checker finding on a guarded body that has been reviewed as the same value, for an open compiler difference. The lane proposes the entry with its reason and a written equivalence argument, and the orchestrator reviews it at the merge. A draft whose names and loops are still unsettled gets no entry. A fingerprint may be refreshed only when the finding is unchanged but for renumbered `@NNN` literal labels.

- another spelling of the same address or member (`&s.a + 2` for `&s.c`, a cast view of an object at a member's address), where the target's base register or relocation shows it (version 2; uses committed before 2026-12-01 are counted until each has its row or a member spelling).

**S19 Original-code stand-ins**: not adopted. The owner has not approved a stand-in policy, so no function links the original's code in place of its C.

### Accepted as ordinary C

These need no row and are not counted. Most of the levers in `docs/matching-notes.md` belong here.
- typed literals; clamp and boolean ternaries; if/else clamps;
- declaration order, declaration point and scope; loop form; a named local or an expression; the operand order of commutative operations; the order of stores in a run;
- variable reuse for a second job, field re-reads, repeated real statements;
- assignment inside an expression; `x = x | 1`; chained assignments; `/ 4.0f` for `* 0.25f` where the code shows it;
- `(v >> 16) & 0xFF` before a byte store; a narrowing the target shows with an instruction;
- a narrowing cast inside a call argument on a wider value;
- declared types chosen from codegen evidence (`int` against `long`, or 64-bit and 128-bit types, when the compiler treats them differently);
- library code written for N items with N = 1;
- C99 compound literals.

### Rulings and the standards version

Standards version: **3** (2026-12-01: version 2 moved another spelling of the same address from ordinary C to S18; version 3 makes S15's formatting apply to the files a change touches).

- The orchestrator rules on every new construct and every retirement. Each ruling gets a dated line at the end of the ruling log, `docs/rulings.md` (its header gives the line format; an earlier line is never edited), with its rule and reason, and the affected `hard-functions.md` rows cite it. A ruling that changes what a rule refuses, counts or accepts bumps the version here.
- A lane works under the version its brief names. A ruling made while it runs is applied at its merge.
- An exception the lint must allow also gets a line in `docs/standards-exceptions.tsv`.

## Repository rules

- Never commit game data: game assets, disc images, extracted content, original assembly or binaries. Users supply their own disc image, verified by hash; it lives in ignored folders. Game content the code reads as data sits in data-only units with no source, taken from the user's files at build time.
- This is a clean room: never use leaked or copyrighted source code, including any leaked Sony SDK or Alchemy SDK material.
- Imported code: S16. An imported file keeps its attribution, with its source path on the first line, and respects its licence; unlicensed code is not copied. Credit the people whose research we use (modders, cheat authors, tool authors) in `CREDITS.md`, and name the source in the evidence (`DOC:<where>` in `docs/proposed-names.md`).
- Respect other projects' AI policies. Never read or use a project whose policy bars AI agents; `docs/recon.md` "Community" notes the ones known. Never clone or download a repository or archive that ships game files (a retail executable, a disc image or extracted assets).
- Never download game files. The owner supplies the dump, and `tools/extract.py` checks it by hash.
- Use objdiff locally to compare functions. A shared scratch on decomp.me is only for an occasional puzzle, and only with the owner's agreement; don't load community services with automated requests.
- The progress section of the README and `progress/*.svg` are regenerated by the build and never edited by hand.
- `tools/alchemy_meta.py` keeps a generated header in `include/alchemy/` as it is when it has a hand mark (`HAND_MARK`): `/* hand */` after the line, a comment opening with "hand", `hand: note` or `(hand)` inside the generated comment (`/* 0x20 igObjectRefMetaField (hand: counted reference) */`); mark every hand edit one of these ways, without a lane. The tool still reads an older lowercase lane tag in parentheses inside a one-line comment, but a new edit doesn't write one.

## Naming

A matching decompilation is only useful if people can read it, so names and notes count as much as matched bytes. Whoever works out what a function, global, type or field does names it and says so in the source.

- A name says what the code does: the fields it reads and writes, what it calls and what calls it, the strings and tables it uses, what the game shows when it runs. A name taken only from a neighbour or a hunch is not evidence. If part of the purpose is unclear, name the part that is known (`board_cell_read` rather than `board_cell_read_height_for_ai`) and put the doubt in the comment. A missing name is better than a wrong one.
- Game functions are `system_verb_object` in snake_case, where `system` is the handbook's subsystem (`script`, `flag`, `anim`, `board`, `actor`, `cam`, `snd`, `card` (memory card), `msg`, `menu`, `battle`, `deck`, `shop`, `stage`, `scene`, `gfx`, `mem`, `file`, `pad` and so on): `flag_set`, `script_op_jump`, `board_cell_height`. Script opcode handlers are `script_op_<what>`. Constructors and destructors of game classes keep the compiler's names (`__ct__`/`__dt__`), which follow the type name.
- Globals are `g_` plus snake_case (`g_script_pos`); constant tables keep `g_` too.
- Types are PascalCase without `Unk` once the role is known (the board, once `Unk` plus a name, is now `Board`); fields are lowerCamelCase (`cellCount`); padding stays `padXX`. Keep the offset comments.
- In Alchemy, real class names come from the image's type data; method names are roles in Alchemy's own style (`instantiateFromPool`, `getMeta`), and a `vfuncXX` gets a name only when its role is clear from its body and its callers.
- Each function has one or two plain sentences above it: what it does and what it returns, with the evidence when it is not obvious. Each unit opens with a short comment saying which part of the game it holds. Longer findings go in `docs/game-engine.md`. Run `tools/proselint.py` on the files you wrote (`docs/building.md` "Prose check"): it reports comments that only restate the name, names the rename table has replaced, and the writing tells the project avoids.
- Name rows go in `config/renames.tsv` (old, new, kind, lane, evidence; tab-separated, appended in a block per lane), with the evidence opening with a source tag and `; ` (`docs/proposed-names.md` "Source tags"). This is the one route for a name: the change adds the rows, and the merge applies them with `tools/rename.py` to the symbol files, sources, headers and active docs, and the build checks that the bytes did not change. A name not yet sure enough for a row, or a change the table cannot express (a new signature), goes in `docs/proposed-names.md` "Proposed" until a later change confirms it and writes the row. Logs keep the old names; `docs/renamed-symbols.md` maps old to new. A local type name that two units use for different objects takes a unit-scoped `type` row, `UnkSlot4@game_317E20` in the old column, which renames it in that unit's source only (not when the name is part of a C++ mangled symbol; `docs/building.md` has the rules). A struct field takes a `field` row, `BoardView.sizes` to `grids` (`BoardView.unk45@game_2BB7A0` for one unit's view): the tool renames the field in the type's definitions and in the accesses whose object it resolves to that type, and refuses the row when an access it cannot resolve could belong to another struct with the same field name. A field of a shared header goes through a row, not a hand edit.
