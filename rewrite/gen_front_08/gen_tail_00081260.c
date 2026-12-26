/* GT PSP EBOOT 0x00081260 - true tail call to 0x00080d38. */
#include "gen_front_08.h"

void gen_tail_00081260(GenTailObj_00081260 *value)
{
    (void)value;
    gen_tailcallee_00081260_00080d38(value->f_c);
    return;
}
