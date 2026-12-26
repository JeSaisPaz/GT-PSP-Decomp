/* GT PSP EBOOT 0x002d4c5c - store each chain value into the optional buffer and return the count. */
#include "r6_scene.h"

s32 r6_scene_chain_collect(R6SceneChainHolder *head, s32 *out)
{
    R6SceneChainNode *node = GT_LOAD_P(R6SceneChainNode, head->head);
    s32 count = 0;

    if (node->value < 0)
        node = 0;
    while (node != 0) {
        count++;
        if (out != 0)
            *out++ = node->value;
        node = GT_LOAD_P(struct R6SceneChainNode, node->next);
        if (node->value < 0)
            node = 0;
    }
    return count;
}
