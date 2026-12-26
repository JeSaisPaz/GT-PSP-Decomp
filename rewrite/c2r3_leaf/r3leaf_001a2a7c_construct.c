/* GT PSP EBOOT 0x001a2a7c - construct with the shared table. */
#include "c2r3_leaf.h"
u32 r3leaf_001a2a7c_construct(const void *first, u32 unused1, u32 unused2)
{
    (void)unused1;
    (void)unused2;
    return fn_00272ab4(first, r3_table_004f2ed8);
}
