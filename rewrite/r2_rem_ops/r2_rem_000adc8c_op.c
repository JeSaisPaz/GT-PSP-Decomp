/* GT PSP EBOOT 0x000adc8c - true tail call to 0x000adc04. */
#include "r2_rem_ops.h"

u32 r2_rem_000adc8c_op(GenTailObj_000adc8c *value, u32 value2)
{
    (void)value;
    (void)value2;
    return r2_tailcallee_000adc8c_000adc04((u32)(value->f_4), (u32)(value2));
}
