/* GT PSP EBOOT 0x00099d54 - true tail call to 0x00095e44. */
#include "gen_front_08.h"

u32 gen_tail_00099d54(void *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_00099d54_00095e44(((void *)value + 40), value2);
}
