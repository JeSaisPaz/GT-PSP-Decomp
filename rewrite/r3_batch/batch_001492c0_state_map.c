/* GT PSP EBOOT 0x001492C0 - map value 2 -> 2, value 6 -> 4, otherwise 0. */
#include "r3_batch.h"

u32 batch_001492c0_state_map(u32 value)
{
    u32 alternative = value ^ 4u;
    u32 result = 2u;
    if (value != 2u)
        result = (alternative != 0u) ? 0u : 4u;
    return result;
}
