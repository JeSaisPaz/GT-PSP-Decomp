/* GT PSP EBOOT 0x001a4c0c - store float at +0x34 of the current record. */
#include "c2r3_leaf.h"
R3LeafEntry *r3leaf_001a4c0c_store_current_f34(R3LeafParent *obj, float value)
{
    R3LeafEntry *entry = &GT_LOAD_P(R3LeafEntry, obj->entries_0b0)[obj->current_0b4];
    entry->value_34 = value;
    return entry;
}
