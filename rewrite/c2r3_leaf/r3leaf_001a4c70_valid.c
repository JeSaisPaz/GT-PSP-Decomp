/* GT PSP EBOOT 0x001a4c70 - valid flag byte at +0x60 and nonnegative index at +0x5c. */
#include "c2r3_leaf.h"
u32 r3leaf_001a4c70_valid(R3LeafParent *obj)
{
    if (obj->flag_60 == 0)
        return 0u;
    if ((s32)obj->index_5c < 0)
        return 0u;
    return 1u;
}
