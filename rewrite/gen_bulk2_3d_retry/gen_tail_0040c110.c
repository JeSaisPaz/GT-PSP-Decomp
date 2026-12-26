/* GT PSP EBOOT 0x0040c110 - true tail call to 0x00206fb0. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040c110(GenTailObj_0040c110 *value, float value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_0040c110_00206fb0(((void *)value + 32), value2);
}
