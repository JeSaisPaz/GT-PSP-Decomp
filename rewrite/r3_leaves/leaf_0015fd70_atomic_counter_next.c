/* GT PSP EBOOT 0x0015fd70 - increment the global counter at 0x08CF3664. */
#include "r3_leaves.h"

u32 leaf_0015fd70_atomic_counter_next(void)
{
    u32 old = r3_global_004ef664;
    r3_global_004ef664 = old + 1u;
    return old;
}
