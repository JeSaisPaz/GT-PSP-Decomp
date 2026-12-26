/* GT PSP EBOOT 0x002d4c18 - append count stride-spaced nodes to the ring list. */
#include "r6_scene.h"

void r6_scene_ring_nodes_append(R6SceneRingNode *list, R6SceneRingNode *node, s32 count, u32 stride_bytes)
{
    s32 i;
    u8 *base = (u8 *)node;

    for (i = 0; i < count; i++) {
        R6SceneRingNode *current = (R6SceneRingNode *)(void *)(base + (u32)i * stride_bytes);
        R6SceneRingNode *old;

        GT_STORE_P(current->field_04 , current);
        old = GT_LOAD_P(struct R6SceneRingNode, list->field_04);
        current->index = (u32)i;
        GT_STORE_P(current->field_04 , old);
        GT_STORE_P(list->field_04 , current);
        GT_STORE_P(current->field_00 , list);
        current->field_0c = 0;
        GT_STORE_P(old->field_00 , current);
    }
}
