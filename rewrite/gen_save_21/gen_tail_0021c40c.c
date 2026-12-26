/* GT PSP EBOOT 0x0021c40c - true tail call to 0x0021c2f0. */
#include "gen_save_21.h"

u32 gen_tail_0021c40c(void *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_0021c40c_0021c2f0(value, value2, value3, 2u);
}
