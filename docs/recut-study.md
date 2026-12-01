# Recut study (lane recut1, 2026-11-09)

Should the large Alchemy units be cut at original source-file boundaries? Two earlier readings (log: refcopy1, alch214)
found weak copies that our single-unit C does not emit and read some of them as the
start of an original file. This study tests every proposed boundary in `alchemy_1DDC30` and
then the other four large units. No build output changed. The scripts are in `build/recut1/`
(gitignored): `callers.py START END` lists the `jal`/`j` callers of each function start in a
range, `tailcov.py UNIT_START UNIT_END TAIL_START TAIL_END [CUT ...]` runs the tail test
below, and `opencount.py REPORT START END ...` counts exact and open functions per range.
`tools/unit_ties.py` does the literal and section-order tests (`docs/units.md`).

## Tests

- **Section order** (`tools/unit_ties.py UNIT_START UNIT_END --cut ADDR`). mwldps2 links each
  section file by file, so the items that only the code after a real boundary uses all lie
  above the items that only the code before it uses. On the known boundary at `0x1DDC30`
  (run over `0x1C9820`-`0x238790`) the counts of items that break this are .data 0,
  .rodata 4, .vtables 0, .sbss 0, .bss 9. The .rodata and .bss breakers there are named
  objects used from another file, so a handful in those two sections is normal. A .vtables
  breaker is not: a vtable is emitted by the object that defines its class's key function.
- **Tail coverage** (`build/recut1/tailcov.py`, new). Each object ends with its deferred
  `getMeta` copies, one for each vtable it emits. Across objects the linker keeps the first
  copy of a weak function. If file A held class C's code, A's own tail would hold
  `getMeta` for C. So a getter in the unit's final tail whose `_Meta` is used only by code
  before a cut means that the code before the cut and the tail are in the same object, and
  the cut is not a file boundary. Calibration: run over two units with the later unit's tail,
  it finds 0 such getters at the real boundaries `0x1DDC30` (`tailcov.py 1C9820 238790 2351F0
  238550 1DDC30`) and `0x1C9820` (`tailcov.py 1911B0 1DDC30 1DD560 1DD8F0 1C9820`).
- **Callers** (`build/recut1/callers.py`). A weak copy follows the first function in the file
  whose compilation needs it (refcopy1). If its first caller sits just before it, nothing about
  its position calls for a new file.

## alchemy_1DDC30

The unit runs from `0x1DDC30` to `0x238790`, with the module init at `0x1DDC30` and the tail at `0x2351F0`-`0x238550`.

| Proposed cut | Evidence for it | Evidence against it | Verdict |
|---|---|---|---|
| `0x1F2980` (copies `0x1F2980`-`0x1F2AA0`, `__ct__11igTraversalFv` `0x1F2AB0`, then `igCommonTraversal::registerClass` `0x1F2AF0`) | weak implicit-constructor copies before a `registerClass` | Every copy in the run has one caller, `instantiateVtable__17igCommonTraversalFv` at `0x1F26D0`, and that function sits directly before the run. The copies come in the reverse of its call order: it calls `__ct__11igTraversalFv`, then `0x1F2AA0`, `0x1F2A90`, and so on down to `0x1F2980`. Copies it calls that already exist (`0x1E19C0`, `0x1F0EB0`, `0x1F1BE0`/`0x1F1BF0`, `0x1262B0` in 1169E0, `__ct__11igMatrix44fFv`) are not emitted again. Section order: .vtables 57 of 57 break, .bss 25. Tail: 53 getters whose class has no user at or after the cut. | not a boundary (certain); log: alch214 |
| `0x1E7C60` (`__dt__9igAttrSetFv`, copies `0x1E7D20`-`0x1E7EF0`, `__ct__9igAttrSetFv` `0x1E7F00`, then `igPlanarShadowShader::registerClass`) | (same reading) | First caller of every copy: `instantiateVtable__20igPlanarShadowShaderFv` `0x1E7B10`, directly before. Reverse call order again (it calls `__ct__9igAttrSetFv`, `0x1E7EF0`, `0x1E7EE0`, then the earlier copies `0x1999E0` and `0x1E6E40`). .vtables 102 of 102 break. Tail: 19 getters. | not a boundary (certain); log: alch214 |
| `0x1E6D40` (copies `0x1E6D40`, `0x1E6DC0`, `0x1E6E40`, `0x1E6E50`, `__ct__7igGroupFv` `0x1E6E60`, after `getClassMeta__23igTraversalFunctionListFv`, before `igSceneInfo::instantiateVtable`) | No function before them calls them (the "copies after a function that cannot need them"). Their callers are later: `0x1E7B10` (igPlanarShadowShader), `0x1F0BA0` (igCompiledGraph), `0x1FBBF0` (igPsx2EnvironmentMapShader).; log: refcopy1 | .vtables 108 of 108 break (cut at `0x1E6E60`). Tail: 15 getters. The copies are in reverse order of a plausible single user: the `igGroup` constructor first, then two `igRef` constructors, then the `igColorAttr` and `igTexGenMatrixAttr` reference destructors. That matches an `instantiateVtable` of an `igGroup`-derived class holding such references, emitted here and later dead-stripped by the linker, or an inline from a header. | not a boundary (certain); what emitted them is open |
| anywhere in `0x1DDCA0`-`0x2332B0` | | `unit_ties.py 1DDC30 238790 --max 3`: no position in `0x1DDCA0`-`0x215EA0` passes section order, `0x215EA0`-`0x21B260` is tied by at least 4 string copies, and nothing in `0x21B260`-`0x2332B0` passes. Tail coverage refutes every position in `0x1DDDE0`-`0x2351F0` (124 getters at `0x200000`, 150 at `0x230000`). All 129 class registrations call the one module init. | one file (proven) |

The positions that pass section order (`0x1DDC50`, `0x1DDC90`, and `0x2332B0` onwards) are
either inside the module init's own block or just before the tail. At those positions so
little code follows that the test has nothing to compare, and tail coverage refutes them.

## What a cut would unlock, and what it would break

- **Unlock: nothing.** All three runs named (34 functions: 5, 11 and 20 copies, (log: alch214)
  2 already exact) sit where one object emits them. The two instantiateVtable runs come out once
  `instantiateVtable__17igCommonTraversalFv` and `instantiateVtable__20igPlanarShadowShaderFv`
  compile in C with the same out-of-line calls. The `0x1E6D40` group needs its unknown emitter
  in either layout.
- **What blocks the constructor copies** is the class definitions, not the file. A trial
  (`build/recut1/b1.txt`, `tools/lane/try.sh`, reverted) of
  `igPlanarShadowShader::instantiateVtable` in the matched igSceneInfo spelling gives 74 diffs,
  51 vs 83 instructions. Our build calls one constructor out of line (`__ct__8…`, cut short in the
  `.chk`) and inlines the `igNode`, `igGroup` and `igAttrSet` constructors. The original calls
  `__ct__9igAttrSetFv` and then eleven member constructors out of line (`igRef<T>` copies, and
  `func_001999E0`, which only returns `this`, twice: the two `igVec4f` fields). Our
  `igPlanarShadowShader.h` declares `_lights`, `_mvmList`, `_mats` and `_geoms` as raw
  pointers, so its implicit constructor builds no members. The original's call sequence lists
  the class's members in declaration order. Next step (twins1 and refcopy1): declare
  those members as `igRef<T>` and check whether the larger constructors are then called out of line.
- **Break: the build.** A cut gives each new object its own .vtables, .data, .rodata and .bss
  pieces and its own `getMeta` tail. The original has one tail and a vtable order that every
  proposed cut breaks (57 to 108 breakers). Once the C objects own their sections, a cut unit
  cannot link byte-identical. Copies that are emitted once per unit now (for example
  `igRef<T>` destructors used on both sides) would be emitted in both new objects, and
  `tools/cc.py` would have to drop the later ones.
- **Cost, if a cut were ever made:** new `main.yaml` subsegments for text and for each of the
  seven data pieces per unit (`docs/building.md` "C++ sections", "Data placement"), a
  `cflags.txt` line per unit, `git mv` of the source followed by moving functions into a new
  file (history follows only the file that keeps the name), the `#include` block and the
  `extern "C"` prototypes duplicated, 4 `gate_known.txt` entries keyed `alchemy/alchemy_1DDC30:NAME`,
  36 `hard-functions.md` mentions, `tools/alchemy_twins.py`, and every running lane on the unit
  rebased onto the new paths.

## The other four units (lower confidence)

| Unit | Tail | Tail coverage refutes | Candidate cut | Evidence | Confidence |
|---|---|---|---|---|---|
| `alchemy_1027D0` | `0x114DF0`-`0x1165C0` | `0x102AD0`-`0x114DF0` | none | before `0x102AD0` is only the module init's block, after the tail only the weak copies `__sinit` #1 registers | one file (proven) |
| `alchemy_1169E0` | `0x18BE60`-`0x18D350` | `0x116C40`-`0x18BE60` | none | agrees with the unit study (literal ties and section order); log: units5 | one file (proven) |
| `alchemy_1911B0` | `0x1C9240`-`0x1C9810` | `0x191BA0`-`0x1C9240` | `0x1918D0` (module init), the 19 `IG_GFX_*` enum registrations `0x1911B0`-`0x1918D0` as a file of their own | section order at `0x1918D0`: .data 0, .rodata 1, .vtables 0, .sbss 0, .bss 0. No literal ties. No tail getter is used before it. | possible (low). All 19 functions there are exact already, so a cut would gain nothing |
| `alchemy_1C9820` | `0x1DD560`-`0x1DD8F0` | `0x1CF4C0`-`0x1DD560` | `0x1CF120` (module init), the class-less morph and blend loops `0x1C9820`-`0x1CF120` as a file of their own | section order at `0x1CF120`: 0 breakers in all five sections. No literal ties. The first tail user is `0x1CF2F0`. The `5e-07f` pool copies do not split it (units5). | probable (medium). 34 open and 14 exact functions there, all plain loops, and none is known to be blocked by the unit |

## Recommendation

Do not cut `alchemy_1DDC30`, `alchemy_1169E0` or `alchemy_1027D0`: each is one object, and a
cut would make the build impossible to match. Correct the reading (log: alch214). The three runs are
copies emitted after their first caller in reverse call order, which is the first reading's placement (log: refcopy1)
rule, and they become producible in the current unit through class headers with `igRef<T>`
members and C `instantiateVtable` bodies. Leave `alchemy_1911B0` uncut, since nothing open
depends on it.

`alchemy_1C9820` at `0x1CF120` is the only cut worth a test, and only once a function before
`0x1CF120` shows a unit-level difference (a literal, `.sdata` or alignment). Test plan for it:
1. In a lane worktree, add `[0x..., c, alchemy/alchemy_1C9820]` at `0x1C9820` and a new
   `alchemy_1CF120` subsegment at the module init. Split the C file with `git mv`, then move
   the bodies before `0x1CF120` into the new file. Add a `cflags.txt` line. Leave the data
   pieces under the old unit until the new object owns any.
2. Build from a fresh marker. The check must print the OK line and SHA-1 `7e40ec73…`, and the
   gates must show 0 worse and 0 new.
3. Compare the per-unit objdiff counts before and after (`build/recut1/opencount.py`). The
   cut is worth keeping only if a function changes score.
