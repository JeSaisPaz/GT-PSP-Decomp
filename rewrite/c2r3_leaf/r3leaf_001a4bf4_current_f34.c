/* GT PSP EBOOT 0x001a4bf4 - current record float at +0x34. */
#include "c2r3_leaf.h"
float r3leaf_001a4bf4_current_f34(R3LeafParent *obj)
{
    R3LeafEntry *entry = &GT_LOAD_P(R3LeafEntry, obj->entries_0b0)[obj->current_0b4];
    return entry->value_34;
}
