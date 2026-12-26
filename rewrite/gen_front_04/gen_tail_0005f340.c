/* GT PSP EBOOT 0x0005f340 - true tail call to 0x0005f09c. */
#include "gen_front_04.h"

void gen_tail_0005f340(GenTailObj_0005f340 *value)
{
    (void)value;
    gen_tailcallee_0005f340_0005f09c(value->f_0);
    return;
}
