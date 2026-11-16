# types9 hand-off
Branch worktree-agent-types9. Details in docs/matching-log.md "## types9".
Done: `UnkTexture` (include/game/texture.h, 0x28 bytes) replaces six views in game_337FF0 and
game_33D360 (igRef members for image, current CLUT, CLUT list); one `func_0033D0B0` prototype there.
`UnkLight.unk94`/`unk98` f32 -> `func_0033F3A0` exact (game_33D360, 332 B, bare).
game_39B9F0's `UnkEntryTrack::unk20` is `(s32, f32, f32)`.

Open, in order:
1. `func_0033CB00` (game_337FF0): an out-of-line constructor (`this` spill like `__ct__9UnkFogSetFv`).
   Needs renames `func_0033CB00` -> `__ct__10UnkTextureFv`, `func_0033CB50` -> `__dt__10UnkTextureFv`
   (deleting destructor: CFC0 then the igRefs in reverse member order), then a constructor
   `{ flags = 0; func_0033CC70(this); }` and `new UnkTexture` in `func_0033D8E0`. Row in hard-functions.
2. `func_002C26B0` vector class: game-structs row has the copy-constructor reading (types9); it also
   points at symbol renames (`func_002EFEC0`, `func_002F0080` as implicit copy constructors).
3. `UnkTrack::unk24`: track.h says `(f32)`, game_2C3500 and game_39B9F0 call it with
   `(s32, s32, f32, f32, f32, f32)`. One is wrong; check the asm of a caller.
4. `func_0033D0B0` (92.4%) and `func_0033D360` (99.4%) guarded, unchanged.

Avoid: a header prototype for an igRef user's neighbour moves emission order (game55): after
an igRef-using function put a braced `extern "C" { }` prototype, or the full build fails while
objdiff says 100%. `func_0033D360` can't go in texture.h (game_337FF0 calls it with no argument).

Tools: build/types9/chk.sh UNIT... (objdiff + full objects, score), fz.py REPORT FUNC... (fuzzy
per function), cmpbin.py A B (differing ranges of two binaries with vram).
