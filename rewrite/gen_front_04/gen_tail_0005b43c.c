/* GT PSP EBOOT 0x0005b43c - true tail call to 0x0005b430. */
#include "gen_front_04.h"

void gen_tail_0005b43c(GenTailObj_0005b43c *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0005b43c_0005b430(value->f_0, value2);
    return;
}
