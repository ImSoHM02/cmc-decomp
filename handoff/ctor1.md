# ctor1 hand-off (2026-11-17)

Branch worktree-agent-ctor1. Details: docs/matching-log.md "## ctor1 (2026-11-17)".

Done: renames `__ct__10UnkTextureFv` (0x33CB00), `__dt__10UnkTextureFv` (0x33CB50),
`__ct__9UnkEffectFi` (0x323E30), `__ct__11UnkLightSetFv` (0x3259B0). UnkTexture's constructor and
deleting destructor are exact members (game_337FF0); `func_0033DB70` uses `delete`.

Open, in order:
1. `func_0033D8E0`: `new UnkTexture` is byte-exact in the function but emits a 16-byte weak copy of
   `__dl__10UnkTextureFPv` (operator delete for the exception cleanup) the game lacks; it stays
   written out with `__ct__10UnkTextureFv(mem)`. Find the class shape that avoids the copy
   (no class operator delete? a different allocation path?) before retrying.
2. `__ct__11UnkLightSetFv` (guarded, 82.5%): only the 64-slot clear loop differs (game unrolls by 8,
   difference 16). Row in docs/hard-functions.md.
3. `__ct__9UnkEffectFi` (row only, 70.5%): 2.3 calls `__construct_array` for the two `igVec4f[512]`
   arrays; the game has inline empty loops. Draft body in the row. Same question as scene1's ctor.
4. `func_00325B90` (game_3239B0) is UnkLightSet's deleting destructor written out: a rename to
   `__dt__11UnkLightSetFv` for a later batch.

Avoid: an `extern "C"` prototype that spells a mangled name in the same unit that defines the
member (removed for both game_3239B0 constructors).

Scripts: build/ctor1/chk.sh UNIT... (objdiff + full objects, score), fz.py REPORT FUNC...,
cmpbin.py, ed1-3.py (the edits), docs1-2.py.
