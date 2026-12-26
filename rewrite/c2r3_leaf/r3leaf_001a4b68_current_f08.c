/* GT PSP EBOOT 0x001a4b68 - current record float at +8. */
#include "c2r3_leaf.h"
float r3leaf_001a4b68_current_f08(R3LeafParent *obj)
{
    R3LeafEntry *entry = &GT_LOAD_P(R3LeafEntry, obj->entries_0b0)[obj->current_0b4];
    return entry->block_00.value_08;
}
