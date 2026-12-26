/* GT PSP EBOOT 0x0008d708 - true tail call to 0x0008d6c8. */
#include "gen_front_08.h"

void gen_tail_0008d708(GenTailObj_0008d708 *value)
{
    (void)value;
    gen_tailcallee_0008d708_0008d6c8(value->f_0);
    return;
}
