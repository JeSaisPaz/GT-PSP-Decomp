/* GT PSP EBOOT 0x00099d9c - true tail call to 0x00099bac. */
#include "gen_front_08.h"

void gen_tail_00099d9c(void *value, u32 value2, void *value3, u32 value4, u32 value5, float fvalue6)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_00099d9c_00099bac(((void *)value + 4), value2, value3, value4, value5, fvalue6);
    return;
}
