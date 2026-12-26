/* GT PSP EBOOT 0x0007a8f0 - true tail call to 0x0007c7f8. */
#include "gen_front_06.h"

void gen_tail_0007a8f0(GenTailObj_0007a8f0 *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0007a8f0_0007c7f8(value->f_70, value2);
    return;
}
