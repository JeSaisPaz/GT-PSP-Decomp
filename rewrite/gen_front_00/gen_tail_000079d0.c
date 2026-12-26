/* GT PSP EBOOT 0x000079d0 - true tail call to 0x00007938. */
#include "gen_front_00.h"

u32 gen_tail_000079d0(GenTailObj_000079d0 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    (void)value5;
    (void)value6;
    return gen_tailcallee_000079d0_00007938(value->f_e8);
}
