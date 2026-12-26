/* GT PSP EBOOT 0x0033c2d4 - true tail call to 0x003304e0. */
#include "gen_bulk2_2c_retry.h"

u32 gen_tail_0033c2d4(GenTailObj_0033c2d4 *value)
{
    (void)value;
    return gen_tailcallee_0033c2d4_003304e0(((void *)value + 300));
}
