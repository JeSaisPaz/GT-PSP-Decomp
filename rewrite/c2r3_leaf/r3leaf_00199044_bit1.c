/* GT PSP EBOOT 0x00199044 - bit 1 of the flag word at +0x13c. */
#include "c2r3_leaf.h"
u32 r3leaf_00199044_bit1(R3H167FObj *obj)
{
    return (obj->flags_13c >> 1) & 1u;
}
