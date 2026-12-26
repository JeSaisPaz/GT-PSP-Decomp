/* GT PSP EBOOT 0x00072b84 - true tail call to 0x000671a0. */
#include "gen_front_06.h"

u32 gen_tail_00072b84(GenTailObj_00072b84 *value)
{
    (void)value;
    return gen_tailcallee_00072b84_000671a0(value->f_0);
}
