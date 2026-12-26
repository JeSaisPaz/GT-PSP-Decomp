/* GT PSP EBOOT 0x0008dc54 - true tail call to 0x0008dbf8. */
#include "gen_front_08.h"

void gen_tail_0008dc54(GenTailObj_0008dc54 *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0008dc54_0008dbf8(value->f_0, value2);
    return;
}
