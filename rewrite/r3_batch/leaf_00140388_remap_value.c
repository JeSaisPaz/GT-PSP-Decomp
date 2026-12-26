/* GT PSP EBOOT 0x00140388 - clamp/remap a byte value into low..step alignment. */
#include "r3_batch.h"
#include "../include/gt_div.h"

u32 leaf_00140388_remap_value(u32 value_in, u32 low_in, u32 high_in, u32 step)
{
    u32 masked = value_in & 0xFFu;
    u32 alternative = high_in & 0xFFu;
    u32 value = masked;
    s32 diff;
    s32 divisor;
    s32 remainder;

    if ((s32)high_in < (s32)masked)
        value = alternative;
    if ((s32)masked < (s32)low_in)
        value = low_in & 0xFFu;
    diff = (s32)(value - low_in);
    divisor = (s32)step;
    if (divisor == 0)
        remainder = diff;
    else if (divisor == -1)
        remainder = 0;
    else
        remainder = gt_srem(diff, divisor);
    return (value - (u32)remainder) & 0xFFu;
}
