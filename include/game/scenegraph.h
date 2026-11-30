#ifndef GAME_SCENEGRAPH_H
#define GAME_SCENEGRAPH_H

#include "common.h"
#include "alchemy/igTypes.h"

class igNode;
class igGroup;

/* The game's scene-graph helpers defined in game_312140 and called from other units. */
extern "C" {

/* Moves every child of group node under group target, then adds target as node's child; returns node. */
igNode *group_wrap_children(igNode *node, igNode *target);
/* Moves every child of source under group; returns group. */
igGroup *group_take_children(igGroup *group, igGroup *source);
/* Returns node's world matrix: the transforms up its first parents, each at frame (60 per second) when frame >= 0. */
igMatrix44f node_get_world_matrix(igNode *node, s64 frame);
/* Walks the scene graph under node depth first, calling visit on each child of type meta (any when NULL) with its world matrix. */
igNode *node_visit_tree_with_matrix(igNode *node, void *meta, s32 (*visit)(igNode *, igMatrix44f *, s32), igMatrix44f *matrix,
                                    s32 arg);

/* Alchemy's group helpers (alchemy_1DDC30), called by the game. */
/* Appends child to group's children; returns the new child count, or -1 when the group refused it. */
int func_00214250(igGroup *group, igNode *child);
/* Removes child from group; returns its former index, or -1 when the group does not hold it. */
int func_00214590(igGroup *group, igNode *child);
}

#endif
