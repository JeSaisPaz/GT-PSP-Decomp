/* GT PSP EBOOT 0x001a4b80 - current record float at +0xc. */
#include "c2r3_leaf.h"
float r3leaf_001a4b80_current_f0c(R3LeafParent *obj)
{
    R3LeafEntry *entry = &GT_LOAD_P(R3LeafEntry, obj->entries_0b0)[obj->current_0b4];
    return entry->block_00.value_0c;
}
