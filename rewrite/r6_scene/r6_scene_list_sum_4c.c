/* GT PSP EBOOT 0x003095fc - sum 64-bit totals from virtual slot 0x4c. */
#include "r6_scene.h"

u64 r6_scene_list_sum_4c(void)
{
    R6SceneGlobalNode *node = (R6SceneGlobalNode *)GT_LOAD_P(void, r6_scene_global_0057334c);
    u64 total = 0;

    while (node != 0) {
        R6SceneGlobalItem *item = GT_LOAD_P(R6SceneGlobalItem, node->item);
        total += GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_4c, GT_LOAD_P(const R6SceneGlobalVtbl, item->vtbl)->slot_4c)(item);
        node = GT_LOAD_P(struct R6SceneGlobalNode, node->next);
    }
    return total;
}
