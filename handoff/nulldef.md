# Hand-off: null-default delay slot (chain nulldef, after nulldef2)

Read first: `docs/matching-notes.md` 3.0b52, "Null-default delay slot" (paragraph, nulldef2 part, and
the survey table). Done rows: func_00166EC0, func_00166FA0 in `docs/hard-functions-done.md`.

Lever (nulldef2): write the default as `const char* text = obj->_buffer;` then
`text == NULL ? D_003F0408 : text` (or `if (text == NULL) s = D_003F0408; else s = text;`).
The default arm is laid out first and the copy arm is an empty block at fill time, so the
filler's step 1 has no join head and moves the fall-through `lui at` into the `bnez` slot.
Not the lever: `text ? text : D`, `if (!text) ... else ...`, getString(), the plain if-form (copy
arm first or no empty block). The two liveness sets are plain physical liveness (0x4BB3E0):
no C shape makes a join head that writes a register "live".

Open targets, in order
1. func_00166360 (`*value = text == NULL ? D_003F0408 : text;` was being scored when the lane
   ended: check `build/nulldef2/b2.txt` with `tools/lane/try.sh`); func_00167F50 (name for the
   strcmp chain), func_00165E70 (argument of func_0016B5B0), igMemoryPoolInfo vfunc5C,
   igMemoryPoolContextInfo vfunc60, then the rest of the survey table.
2. For heads that are a `jal`/load in the target (18 of 30), the same empty-copy-arm block may
   still be the lever: try it first before anything else.
3. igStringObj::getString() (include) is the alch321 if-form; a `== NULL ? :` getter would be a
   header batch for the orchestrator (it would change matched callers), not a lane edit.

Scripts (`build/nulldef2/`, gitignored): `variant.py` + `probe.sh V` (fillprobe on a variant of
func_00166EC0; j and k are the working shapes), `vercmp.py` (compile the unit with other 3.0
builds, never b119+), `xref.py` (find an absolute address in mwccps2.exe), `b1.txt`/`b2.txt`.
