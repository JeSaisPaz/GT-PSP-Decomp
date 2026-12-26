/* GT PSP EBOOT 0x003094b8 - return the first nonzero answer to virtual slot 0x30. */
#include "r6_scene.h"

u32 r6_scene_list_first_30(void)
{
    R6SceneGlobalNode *node = (R6SceneGlobalNode *)GT_LOAD_P(void, r6_scene_global_0057334c);

    while (node != 0) {
        R6SceneGlobalItem *item = GT_LOAD_P(R6SceneGlobalItem, node->item);
        u32 result = GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_30, GT_LOAD_P(const R6SceneGlobalVtbl, item->vtbl)->slot_30)(item);
        if (result != 0)
            return result;
        node = GT_LOAD_P(struct R6SceneGlobalNode, node->next);
    }
    return 0;
}
