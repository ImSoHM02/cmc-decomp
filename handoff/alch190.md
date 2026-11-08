# alch193 hand-off (chain alch11v; follows alch190)

Read `docs/matching-log.md` "## alch193" and "## alch190". Unit `src/alchemy/alchemy_1169E0.c`, prototyped
`func_` list from `build/tools-shared/worker_tools/triage1/proto.py TSV alchemy_1169E0` (run from the
worktree root; filter it to names that still have an `INCLUDE_ASM` line).

Done (alch193): `func_0015ECA0`, `func_0013AA20`, `func_0013A480`, `func_0016C770`, `func_00163120`,
all exact and linked. alch190 did 14 more.

Open, in order:
1. `func_0015C570(field, igStringRef name)`: `field->_fieldName = name;` needs a counted
   `igStringRef::operator=(const igStringRef&)` in `include/alchemy/igObject.h` (addRef via
   `other._string`, release old like the destructor, store a re-read `other._string`). Full gates:
   any exact code using the implicit assignment would change.
2. `func_00136FE0(core, fn)`: loops `fn` over `core`+0x18's list, then `func_0014CFB0(core->+0x2C, fn)`;
   `func_0014CFB0` is prototyped `(__internalObjectList*, igObject*)`; settle its second parameter
   from its body and callers first (no function-pointer casts).
3. By size from proto.py: `func_001469A0`, `func_0014F4F0`, `func_0016A360`, `func_0015C5E0`,
   `func_0015DB70`, `func_0015C6B0`, `func_0014CFB0`, `func_0015DAA0`, `func_001891E0`.

Blocked or needing types (from alch190): `func_00160B00` (fix `igMemoryDirEntry::vfunc98`'s return first),
`func_00164010` (varargs), `func_001593A0`, `func_00164260`, `func_0016BEE0`, `func_0015E2E0`,
`func_00159600`. Skip `func_00160E30` and the igRef copies.

Levers that worked: declare loop locals at the top in the target's register order; a pointer local
for `&data[index]` before a `memmove`; `x = x > 4 ? x : 4` where the target falls through with no code
then `b` (kept-value arm first); one result variable with `if (fail || fail) r = NULL; else {...}`
where the target funnels every failure through one `b` to a single `jr`; `*(igObjectRef*)slot = v`
for a counted store through a `void*` slot. From alch190: `igTakeOver` returns,
`igObjectRef::release(p)`, globals declared `igRef<T>`, parameter types from `andi`s.

No half-done work in the tree. Harness: compound shell commands (subshells, heredocs with `&&`) are
refused; run `try.sh`, gates and scripts as single plain commands, write files with the Write tool.
