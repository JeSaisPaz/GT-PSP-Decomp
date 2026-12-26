/* GT PSP EBOOT 0x001a4b98 - current record pointer. */
#include "c2r3_leaf.h"
R3LeafEntry *r3leaf_001a4b98_current_entry(R3LeafParent *obj)
{
    return &GT_LOAD_P(R3LeafEntry, obj->entries_0b0)[obj->current_0b4];
}
