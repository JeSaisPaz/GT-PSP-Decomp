/* GT PSP EBOOT 0x0032842c - insert a node after another in the arena link chain. */
#include "r6_scene.h"

R6SceneArenaNode *r6_scene_arena_insert(R6SceneArena *arena, R6SceneArenaNode *base,
                                        u32 offset)
{
    R6SceneArenaNode *next = GT_LOAD_P(struct R6SceneArenaNode, base->next);
    R6SceneArenaNode *node = (R6SceneArenaNode *)(void *)((u8 *)base + offset);

    if (next < GT_LOAD_P(R6SceneArenaNode, arena->limit))
        GT_STORE_P(next->prev , node);
    GT_STORE_P(node->next , next);
    GT_STORE_P(node->prev , base);
    GT_STORE_P(base->next , node);
    return node;
}
