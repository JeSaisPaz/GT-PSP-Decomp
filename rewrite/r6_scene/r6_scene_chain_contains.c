/* GT PSP EBOOT 0x002df5bc - return 1 when the chain at +0x18 contains the wanted value. */
#include "r6_scene.h"

u32 r6_scene_chain_contains(R6SceneChainHolder18 *self, u32 wanted)
{
    R6SceneChainNode *node = GT_LOAD_P(R6SceneChainNode, self->head);

    if (node->value < 0)
        node = 0;
    while (node != 0) {
        if ((u32)node->value == wanted)
            return 1;
        node = GT_LOAD_P(struct R6SceneChainNode, node->next);
        if (node->value < 0)
            node = 0;
    }
    return 0;
}
