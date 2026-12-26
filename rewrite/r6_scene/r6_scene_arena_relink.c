/* GT PSP EBOOT 0x00328484 - copy the next arena link and fix its back-pointer. */
#include "r6_scene.h"

void r6_scene_arena_relink(R6SceneArena *arena, R6SceneArenaNode *node,
                           R6SceneArenaNode *source)
{
    R6SceneArenaNode *next = GT_LOAD_P(struct R6SceneArenaNode, source->next);

    GT_STORE_P(node->next , next);
    if (next < GT_LOAD_P(R6SceneArenaNode, arena->limit))
        GT_STORE_P(next->prev , node);
}
