/* GT PSP EBOOT 0x0015758c - whether the byte at +1 is 7. */
#include "r3_leaves.h"

u32 leaf_0015758c_is_byte1_seven(R3CarSetup *self)
{
    return self->byte_01 == 7u ? 1u : 0u;
}
