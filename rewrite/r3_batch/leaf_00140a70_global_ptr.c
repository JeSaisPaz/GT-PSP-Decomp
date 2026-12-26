/* GT PSP EBOOT 0x00140A70 - address of the global at 0x08CF2BEC. */
#include "r3_batch.h"

const u8 *leaf_00140a70_global_ptr(void)
{
    return &r3_global_004eebec;
}
