/* GT PSP EBOOT 0x0008e8f4 - true tail call to 0x0008e684. */
#include "gen_front_08.h"

void gen_tail_0008e8f4(GenTailObj_0008e8f4 *value)
{
    (void)value;
    gen_tailcallee_0008e8f4_0008e684(value->f_0);
    return;
}
