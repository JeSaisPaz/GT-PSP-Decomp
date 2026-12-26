/* GT PSP EBOOT 0x001a4c94 - address of item index in the array at +0x58. */
#include "c2r3_leaf.h"
R3LeafItem *r3leaf_001a4c94_item(R3LeafParent *obj)
{
    return &GT_LOAD_P(R3LeafItem, obj->items_58)[obj->index_5c];
}
