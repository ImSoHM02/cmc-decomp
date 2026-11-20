# aread2 hand-off (alchemy_18D5C0 readability)

- Done: a file comment and a comment above every function of `src/alchemy/alchemy_18D5C0.c`
  (meta boilerplate through `build/aread2/addcomments.py`, the rest by hand through
  `build/aread2/comments2.py`, a key-to-comment table). Handbook 2.3 has an "Event flow" bullet.
- No renames: the igPsx2Window slots 0x6C-0xA0 (`vfunc6C`..`vfuncA0`) and igObject slots
  0x24/0x28/0x2C keep their placeholders. The bodies are constants or empty on the PS2, so they
  do not prove a role.
- Next on this unit: game_2A7270's `UnkEventWindow` calls slot 0x78 `getSize(&w, &h)`; if a
  lane proves that object is an igWindow, slot 0x78 can take a name (igPsx2Window's returns
  640x448). `UnkStickDevice` slot 0x78 would then be igPsx2Controller::getId.
- Open question: `_type` 7 (pad id neither 4 nor 7) reads nothing in readPad; handbook 2.3's
  older "7 digital" wording may be wrong.
- The parameters named `a`/`b` in the mouse, key and window handlers are still unknown.
