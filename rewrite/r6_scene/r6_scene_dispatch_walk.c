/* GT PSP EBOOT 0x0030c6f0 - walk the 0x543460 node list, keep nonzero slot 0x34 result, clear the +0x543495 byte. */
#include "r6_scene.h"

void r6_scene_dispatch_walk(void)
{
    R6SceneDispatchNode *node = GT_LOAD_P(R6SceneDispatchNode, r6_scene_global_00543460);

    while (node != 0) {
        R6ScenePointerItem *object = GT_LOAD_P(R6ScenePointerItem, node->object);
        R6SceneDispatchNode *next = GT_LOAD_P(struct R6SceneDispatchNode, node->next);
        u32 result = GT_LOAD_FN(GtFn_R6SceneVtblPtr2_slot_34, GT_LOAD_P(const R6SceneVtblPtr2, object->vtbl)->slot_34)(object, node);
        if (result != 0)
            r6_scene_global_00543498 = result;
        node = next;
    }
    r6_scene_global_00543495 = 0;
}
