/* GT PSP EBOOT 0x002fcdf0 - clear bit 0 of each 8-byte node along the chain at +0x44. */
#include "r6_scene.h"

void r6_scene_chain8_clear_bit(R6SceneChainRootE2 *source, R6SceneChainTable44 *table)
{
    R6SceneNode8 *node;

    if (source->index < 0 || (source->field_e2 & 4) != 0)
        return;
    node = GT_LOAD_P(R6SceneNode8, table->base) + source->index;
    while (node != 0) {
        s16 next;
        node->field_00 &= (u16)0xfffe;
        next = node->field_06;
        if (next < 0)
            return;
        node = GT_LOAD_P(R6SceneNode8, table->base) + next;
    }
}
