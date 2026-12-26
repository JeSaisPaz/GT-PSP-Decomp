/* GT PSP EBOOT 0x001a4b20 - pointer +0x10 into the current record. */
#include "c2r3_leaf.h"
u8 *r3leaf_001a4b20_current_entry_plus10(R3LeafParent *obj)
{
    R3LeafEntry *entry = &GT_LOAD_P(R3LeafEntry, obj->entries_0b0)[obj->current_0b4];
    return &entry->rest_10[0];
}
