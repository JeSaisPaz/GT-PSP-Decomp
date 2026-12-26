/* GT PSP EBOOT 0x001b6c14 - tail lookup with the shared table. */
#include "c2r3_leaf.h"
u32 r3leaf_001b6c14_lookup_self(const void *key)
{
    return fn_002780d8(key, r3_table_004f2ed8);
}
