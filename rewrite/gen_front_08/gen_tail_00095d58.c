/* GT PSP EBOOT 0x00095d58 - true tail call to 0x0009573c. */
#include "gen_front_08.h"

void gen_tail_00095d58(GenTailObj_00095d58 *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00095d58_0009573c(value->f_4, value2);
    return;
}
