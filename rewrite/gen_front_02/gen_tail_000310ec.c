/* GT PSP EBOOT 0x000310ec - true tail call to 0x0020bec8. */
#include "gen_front_02.h"

u32 gen_tail_000310ec(void *value, u32 value2, u32 value3, u32 value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    return gen_tailcallee_000310ec_0020bec8(value, value2);
}
