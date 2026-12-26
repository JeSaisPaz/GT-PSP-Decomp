/* GT PSP EBOOT 0x001993cc - bit 0 of the flag word at +0x13c. */
#include "c2r3_leaf.h"
u32 r3leaf_001993cc_bit0(R3H167FObj *obj)
{
    return obj->flags_13c & 1u;
}
