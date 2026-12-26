/* GT PSP EBOOT 0x003424d0 - true tail call to 0x003304e0. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_003424d0(GenTailObj_003424d0 *value)
{
    (void)value;
    return gen_tailcallee_003424d0_003304e0(((void *)value + 72));
}
