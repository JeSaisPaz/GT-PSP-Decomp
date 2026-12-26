/* GT PSP EBOOT 0x00077760 - true tail call to 0x00077740. */
#include "gen_front_06.h"

u32 gen_tail_00077760(GenTailObj_00077760 *value, u32 value2, u32 value3, u32 value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    return gen_tailcallee_00077760_00077740(value->f_4, value2, value3, value4);
}
