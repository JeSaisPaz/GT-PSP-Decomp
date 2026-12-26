/* GT PSP EBOOT 0x00099d94 - true tail call to 0x00099b3c. */
#include "gen_front_08.h"

void gen_tail_00099d94(void *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_00099d94_00099b3c(((void *)value + 4), value2, value3, value4, value5, fvalue6, fvalue7, fvalue8);
    return;
}
