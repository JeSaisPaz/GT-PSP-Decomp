/* GT PSP EBOOT 0x00099d74 - true tail call to 0x0010f524. */
#include "gen_front_08.h"

u32 gen_tail_00099d74(void *value)
{
    (void)value;
    return gen_tailcallee_00099d74_0010f524(((void *)value + 48));
}
