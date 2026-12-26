/* GT PSP EBOOT 0x000d5c24 - leaf operation */
#include "r2_leaf_ops.h"
u64 r2_leaf_000d5c24_op(u32 unused, u32 unused2, u32 low, u32 high)
{
    (void)unused;
    (void)unused2;
    return (((u64)high << 32) | low) + 5u;
}
