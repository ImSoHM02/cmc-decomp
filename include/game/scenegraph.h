#ifndef GAME_SCENEGRAPH_H
#define GAME_SCENEGRAPH_H

#include "common.h"
#include "alchemy/igTypes.h"
#include "alchemy/igGroup.h"
#include "alchemy/igNodeList.h"

class igNode;
class igAttrSet;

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
s32 attrlist_remove_type(igAttrSet *owner, void *meta);
long node_tree_anim_duration(igNode *node, long depth);

}

/* The child count, 0 without a child list, in the if form (the game reads the list again on every pass;
 * igGroup::getChildCount is the ternary Alchemy's own code uses). */
static inline s32 group_count(igGroup *group) {
    s32 count = 0;

    if (group->_childList != NULL) {
        count = group->_childList->_count;
    }
    return count;
}

#endif
