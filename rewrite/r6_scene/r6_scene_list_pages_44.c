/* GT PSP EBOOT 0x00309510 - sum page counts from virtual slot 0x44. */
#include "r6_scene.h"

u32 r6_scene_list_pages_44(void)
{
    R6SceneGlobalNode *node = (R6SceneGlobalNode *)GT_LOAD_P(void, r6_scene_global_0057334c);
    u32 total = 0;

    while (node != 0) {
        R6SceneGlobalItem *item = GT_LOAD_P(R6SceneGlobalItem, node->item);
        u64 size = GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_44, GT_LOAD_P(const R6SceneGlobalVtbl, item->vtbl)->slot_44)(item);
        total += (u32)((size + 1023u) >> 10);
        node = GT_LOAD_P(struct R6SceneGlobalNode, node->next);
    }
    return total;
}
