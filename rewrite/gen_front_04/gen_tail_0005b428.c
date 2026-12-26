/* GT PSP EBOOT 0x0005b428 - true tail call to 0x0005b3fc. */
#include "gen_front_04.h"

void gen_tail_0005b428(GenTailObj_0005b428 *value)
{
    (void)value;
    gen_tailcallee_0005b428_0005b3fc(value->f_0);
    return;
}
