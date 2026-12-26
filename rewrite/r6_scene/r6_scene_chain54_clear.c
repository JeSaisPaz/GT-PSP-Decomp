/* GT PSP EBOOT 0x002fd154 - clear byte +0x51 along the 0x54-strided chain until a negative link. */
#include "r6_scene.h"

void r6_scene_chain54_clear(R6SceneChain54Source *source, R6SceneChain54Table *table)
{
    R6SceneChain54Entry *entry;

    if (source->index < 0)
        return;
    entry = GT_LOAD_P(R6SceneChain54Entry, table->base) + source->index;
    while (entry != 0) {
        s16 next;
        entry->field_51 = 0;
        next = entry->field_52;
        if (next < 0)
            return;
        entry = GT_LOAD_P(R6SceneChain54Entry, table->base) + next;
    }
}
