#ifndef GAME_ACTORLISTS_H
#define GAME_ACTORLISTS_H

#include "common.h"

extern "C" {
/* Builds two int lists in `mem` (0x20 bytes, game_337FF0's actor_make_lists) and returns it.
 * The caller passes the actor's scene (or its unkC0) in a1; the body never reads it. */
void *int_list_pair_init(void *mem, void *scene);
}

#endif
