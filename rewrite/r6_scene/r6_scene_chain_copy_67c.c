/* GT PSP EBOOT 0x002da268 - copy the 0x53c67c chain node pointers into out and return the count. */
#include "r6_scene.h"

s32 r6_scene_chain_copy_67c(GT_PTR32(R6SceneChainNode) *out)
{
    R6SceneChainNode *node = GT_LOAD_P(R6SceneChainNode, r6_scene_global_0053c67c);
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
