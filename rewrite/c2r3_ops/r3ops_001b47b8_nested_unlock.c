/* GT PSP EBOOT 0x001b47b8 - decrement nested lock depth and unlock on the last release. */
#include "c2r3_ops.h"
void r3ops_001b47b8_nested_unlock(void)
{
    u32 depth = nested_lock_count_004f0c54;
    nested_lock_count_004f0c54 = depth - 1u;
    if (depth == 1u)
        mutex_unlock_0033057c(nested_lock_mutex_004f0c2c);
}
