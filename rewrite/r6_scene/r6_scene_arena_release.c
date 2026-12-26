/* GT PSP EBOOT 0x00328458 - relink the arena's spare node ahead of a freed neighbour. */
#include "r6_scene.h"

void r6_scene_arena_release(R6SceneArena *arena, R6SceneArenaNode *node)
{
    R6SceneArenaNode *next = GT_LOAD_P(struct R6SceneArenaNode, node->next);
    R6SceneArenaNode *item = GT_LOAD_P(R6SceneArenaNode, arena->field_04);

    GT_STORE_P(arena->field_0c , item);
    GT_STORE_P(item->prev , 0);
    GT_STORE_P(item->next , next);
    if (next < GT_LOAD_P(R6SceneArenaNode, arena->limit))
        GT_STORE_P(next->prev , item);
}
