/* GT PSP EBOOT 0x001a4ce0 - flag byte at +0x138 and word at +0x13c both nonzero. */
#include "c2r3_leaf.h"
u32 r3leaf_001a4ce0_both_set(R3LeafFlagObj *obj)
{
    if (obj->flag_138 == 0)
        return 0u;
    return obj->count_13c != 0u ? 1u : 0u;
}
