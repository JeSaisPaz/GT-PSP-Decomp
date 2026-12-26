/* GT PSP EBOOT 0x002da2b4 - collect chain nodes without bit 1 of +0x8b, filtered by +0xe9 when wanted is zero. */
#include "r6_scene.h"

s32 r6_scene_chain_filter(GT_PTR32(R6SceneFilterNode) *out, u32 wanted)
{
    R6SceneFilterNode *node = GT_LOAD_P(R6SceneFilterNode, r6_scene_filter_0053c67c);
    s32 count = 0;

    if (node->value < 0)
        node = 0;
    while (node != 0) {
        if ((node->field_8b & 2) == 0) {
            if (wanted != 0 || node->field_e9 < 1) {
                GT_STORE_P(*out++, node);
                count++;
            }
        }
        {
            R6SceneFilterNode *link = GT_LOAD_P(struct R6SceneFilterNode, node->next);
            node = (link->value < 0) ? 0 : link;
        }
    }
    return count;
}
