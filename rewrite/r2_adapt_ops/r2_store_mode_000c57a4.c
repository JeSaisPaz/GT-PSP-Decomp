/* GT PSP EBOOT 0x000c57a4 - store a low-byte mode value in the global at 0x004e2de0 */
#include "r2_adapt_ops.h"

void r2_store_mode_000c57a4(u32 unused_a, u32 unused_b, u32 value)
{
    (void)unused_a;
    (void)unused_b;
    r2_data_004e2de0 = value & 0xffu;
}
