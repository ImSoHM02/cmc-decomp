# tools7: rename.py's qualified calls, overloads, kept doc examples

- Qualified members: `Class<Args>::member` (one nested level, `igTDataList<igRef<igNode> >`) is renamed
  with `Class::member` and `x->Base::member(`; `--check` lists any applied member row's old member left
  in a qualified call or definition on a row's class or one derived from it (`qualified_left()`).
- Overloads: a new member name a family class or base already has goes through when every use of
  it in that class body is a declaration whose parameters `param_sig()` spells (built-ins, pointers,
  references, `const`, classes with a body) and no signature, nor any `name__` symbol of the class,
  equals the family's. Test-applied igMemoryPool 0xC4 `allocDefault` -> `alloc` (4 rows,
  `build/tools7/alloc.tsv`): OK line, `ninja -k 0` clean, `--check` clean; reverted.
- `<!-- rename: keep -->` ... `<!-- rename: end -->` keeps quoted examples from `--apply` and `--check`;
  building.md's clobbered examples restored inside them. The closing message names plain configure.py.
- split_rename.py: undoing a seeded `func_` rename (line removed) goes in place; byte-equal to a full split.
- Pending for the next `--apply` (not committed, src/ was off limits): 7 comments and doc lines naming
  `igTDataList<T>::vfunc44` and `igTObjectList<igVertexData>::vfunc58` become `clean`/`getElementMeta`.
- Tests: `python tools/rename_test.py` (12 cases, in memory).
- Open: 1. removed data lines still split (splat may label the address another way);
  2. unqualified `->old(` calls left on a resolved family object are not in `--check`;
  3. `param_sig` does not spell typedefs or templates (such an overload is still refused).
