/* GT PSP EBOOT 0x00099de0 - true tail call to 0x00099d74. */
#include "gen_front_08.h"

u32 gen_tail_00099de0(GenTailObj_00099de0 *value)
{
    (void)value;
    return gen_tailcallee_00099de0_00099d74(((void *)value + 4));
}
