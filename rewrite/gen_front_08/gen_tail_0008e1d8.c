/* GT PSP EBOOT 0x0008e1d8 - true tail call to 0x0008e140. */
#include "gen_front_08.h"

void gen_tail_0008e1d8(GenTailObj_0008e1d8 *value)
{
    (void)value;
    gen_tailcallee_0008e1d8_0008e140(value->f_0);
    return;
}
