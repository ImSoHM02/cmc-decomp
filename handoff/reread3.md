# reread3 hand-off (alchemy_1C9820, FP register colouring)

Rule found (matching-notes section 4, "FP register numbers"): float values are numbered named locals
first (declaration order), then inline by-value parameters (parameter order, per call, before all
temporaries; a once-used first argument is substituted), then temporaries and CSE'd loads in
evaluation order (call arguments right to left; `a*a + b*b + c*c` gives b, a, c). The highest
number is coloured first and gets the lowest free `$f`.

Exact: `0x1D6E20` (rows through `igLengthSquared`, igMath.h), `0x1C9F40` (`igVec3f::set`),
`0x1CA770` (new `igVec4f::set`). Header changes: `igLengthSquared` in igMath.h, `igVec4f::set`.

Open targets, in order:
1. `0x1C9EF0` (2 floats): the `igVec2f::set` form is 12 bytes off; dump it with
   `bash build/reread3/run.sh asm:func_001C9EF0 func_001C9EF0 NAME` (body in `build/reread3/NAME.txt`),
   compare with `python build/reread3/cmp.py func_001C9EF0 NAME`.
2. The two-weight adds `0x1CA4D0`, `0x1CC640`, `0x1CAB20`: try `out->set(a + b * t + c * u, ...)`.
3. `0x1D41C0`: the original wants z < y < x (all temporaries); `set` makes y, z parameter
   variables. See its hard-functions row.
4. `0x1DBE00`: named component locals remove the early `zz` multiply (23 lines off); registers open.

Avoid: `igLengthSquared(c.x - o.x, ...)` on the sphere functions (worse, 12-21 lines).
Rows: hard-functions.md `alchemy_1C9820`: weighted adds, `0x1D41C0`, `0x1D6E20` (now exact).
