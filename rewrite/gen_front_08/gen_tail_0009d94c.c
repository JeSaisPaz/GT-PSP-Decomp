/* GT PSP EBOOT 0x0009d94c - true tail call to 0x00149d9c. */
#include "gen_front_08.h"

void gen_tail_0009d94c(GenTailObj_0009d94c *value)
{
    (void)value;
    gen_tailcallee_0009d94c_00149d9c(value->f_54);
    return;
}
