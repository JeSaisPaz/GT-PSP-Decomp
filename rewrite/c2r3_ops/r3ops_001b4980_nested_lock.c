/* GT PSP EBOOT 0x001b4980 - increment nested lock depth and lock on first entry. */
#include "c2r3_ops.h"
void r3ops_001b4980_nested_lock(void)
{
    u32 depth = nested_lock_count_004f0c54;
    nested_lock_count_004f0c54 = depth + 1u;
    if (depth == 0u)
        mutex_lock_003304e0(nested_lock_mutex_004f0c2c);
}
