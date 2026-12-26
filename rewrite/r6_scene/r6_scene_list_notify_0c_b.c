/* GT PSP EBOOT 0x003098c0 - notify every list item with virtual slot 0xc. */
#include "r6_scene.h"

void r6_scene_list_notify_0c_b(void)
{
    R6SceneGlobalNode *node = (R6SceneGlobalNode *)GT_LOAD_P(void, r6_scene_global_0057334c);

    while (node != 0) {
        R6SceneGlobalItem *item = GT_LOAD_P(R6SceneGlobalItem, node->item);
        GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_0c, GT_LOAD_P(const R6SceneGlobalVtbl, item->vtbl)->slot_0c)(item);
        node = GT_LOAD_P(struct R6SceneGlobalNode, node->next);
    }
}
