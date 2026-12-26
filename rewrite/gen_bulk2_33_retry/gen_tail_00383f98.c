/* GT PSP EBOOT 0x00383f98 - true tail call to 0x001b4edc. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_00383f98(GenTailObj_00383f98 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_00383f98_001b4edc(gt_u32_from_ptr(((u8 *) value) + 0xe8), value2, value3);
}
