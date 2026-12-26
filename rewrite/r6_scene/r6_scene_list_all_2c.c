/* GT PSP EBOOT 0x0030930c - all list items answer nonzero to virtual slot 0x2c. */
#include "r6_scene.h"

u32 r6_scene_list_all_2c(void)
{
    R6SceneGlobalNode *node = (R6SceneGlobalNode *)GT_LOAD_P(void, r6_scene_global_0057334c);

    while (node != 0) {
        R6SceneGlobalItem *item = GT_LOAD_P(R6SceneGlobalItem, node->item);
        if (GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_2c, GT_LOAD_P(const R6SceneGlobalVtbl, item->vtbl)->slot_2c)(item) == 0)
            return 0;
        node = GT_LOAD_P(struct R6SceneGlobalNode, node->next);
    }
    return 1;
}
