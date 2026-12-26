/* GT PSP EBOOT 0x0008e988 - true tail call to 0x0008e8fc. */
#include "gen_front_08.h"

void gen_tail_0008e988(GenTailObj_0008e988 *value)
{
    (void)value;
    gen_tailcallee_0008e988_0008e8fc(value->f_0);
    return;
}
