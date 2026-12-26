/* GT PSP EBOOT 0x002da328 - collect chain nodes matching the +0x12 key, filtered by +0xe9 when wanted is zero. */
#include "r6_scene.h"

s32 r6_scene_chain_filter_12(GT_PTR32(R6SceneFilterNode) *out, u32 key, u32 wanted)
{
    R6SceneFilterNode *node = GT_LOAD_P(R6SceneFilterNode, r6_scene_filter_0053c67c);
    s32 count = 0;

    if (node->value < 0)
        node = 0;
    while (node != 0) {
        if ((node->field_8b & 2) == 0) {
            if (wanted != 0 || node->field_e9 < 1) {
                if ((s32)(s16)node->field_12 == (s32)key) {
                    GT_STORE_P(*out++, node);
                    count++;
                }
            }
        }
        {
            R6SceneFilterNode *link = GT_LOAD_P(struct R6SceneFilterNode, node->next);
            node = (link->value < 0) ? 0 : link;
        }
    }
    return count;
}
