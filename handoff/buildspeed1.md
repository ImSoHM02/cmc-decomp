# buildspeed1: a faster OK build

- A lane's OK build after an edit inside one game unit took 308 s (`configure.py --split` 84 s, then ninja 224 s, all 90 C units compiled); `bash tools/lane/ok.sh` now takes about 21 s (configure 4 s, ninja 17 s, one unit compiled). All objects (90 linked, 90 objdiff base) are byte-identical to before.
- Every split rewrote `asm/` and `build/split.stamp`, on which every C unit depended. Unchanged split files now keep their mtimes, and each unit depends on `build/split/UNIT.stamp` (hash of its own asm and the config `cc.py` reads).
- `configure.py` splits only when `tools/split_key.py`'s hash changes (split inputs and splat's view of `src/`: function, `INCLUDE_ASM`, `INCLUDE_RODATA` names). `--split` still forces it.
- MWCC compiles a long `asm` function in cubic time; `cc.py` puts a label every 64 nops in mwccgap's stubs (game compile 217 s -> 37 s at -j2).
- mwccgap's `Elf.pack` and `data_place.pool_literals` were quadratic: replaced (`pack_elf`) and fixed; the link went from about 16 s to 4 s.
- A plain `ninja` from the PATH (1.12 here) deletes the venv ninja's v7 log and rebuilds everything: briefs should name `tools/lane/ok.sh` or the venv's ninja.
- Open: a preprocessed-text cache is not worth building now (game units compile in about 1 s; `-E` takes 0.1-0.4 s). alchemy_1169E0 (about 25 s) is the longest edge left. `config/symbol_addrs.txt` edits still rebuild every unit.
