/* Alchemy prefix file: passed with -prefix to the Alchemy units only (config/cflags.txt), as the
 * original CodeWarrior project's prefix header would be. Never include it from a header or a unit.
 *
 * The inliner's size limit has no command-line form. With -inline level=8,bottomup, N from 232 to 245
 * gives the most instantiateVtable bodies in their standard form (ruling inline1, lane inline2;
 * docs/compiler-id.md). 240 is inside that window. */
#pragma inline_max_size(240)
