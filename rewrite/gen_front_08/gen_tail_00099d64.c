/* GT PSP EBOOT 0x00099d64 - true tail call to 0x00095d60. */
#include "gen_front_08.h"

u32 gen_tail_00099d64(void *value)
{
    (void)value;
    return gen_tailcallee_00099d64_00095d60(((void *)value + 40));
}
