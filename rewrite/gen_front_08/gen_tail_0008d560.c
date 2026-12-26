/* GT PSP EBOOT 0x0008d560 - true tail call to 0x0008d0e4. */
#include "gen_front_08.h"

void gen_tail_0008d560(GenTailObj_0008d560 *value)
{
    (void)value;
    gen_tailcallee_0008d560_0008d0e4(value->f_0);
    return;
}
