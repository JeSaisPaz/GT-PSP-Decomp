/* GT PSP EBOOT 0x0008d5e0 - true tail call to 0x0008d11c. */
#include "gen_front_08.h"

u32 gen_tail_0008d5e0(GenTailObj_0008d5e0 *value)
{
    (void)value;
    return gen_tailcallee_0008d5e0_0008d11c(value->f_0);
}
