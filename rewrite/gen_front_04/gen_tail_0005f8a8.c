/* GT PSP EBOOT 0x0005f8a8 - true tail call to 0x0005f630. */
#include "gen_front_04.h"

void gen_tail_0005f8a8(GenTailObj_0005f8a8 *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0005f8a8_0005f630(value->f_0, value2);
    return;
}
