/* GT PSP EBOOT 0x002d739c - copy the 0x53c638 chain node pointers into out and return the count. */
#include "r6_scene.h"

s32 r6_scene_chain_copy_638(GT_PTR32(R6SceneChainNode) *out)
{
    R6SceneChainNode *node = GT_LOAD_P(R6SceneChainNode, r6_scene_global_0053c638);
    s32 count = 0;

    if (node->value < 0)
        node = 0;
    while (node != 0) {
        GT_STORE_P(*out++, node);
        count++;
        node = GT_LOAD_P(struct R6SceneChainNode, node->next);
        if (node->value < 0)
            node = 0;
    }
    return count;
}
