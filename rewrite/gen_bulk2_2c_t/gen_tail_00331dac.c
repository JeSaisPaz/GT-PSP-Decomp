/* GT PSP EBOOT 0x00331dac - true tail call to 0x00331da0. */
#include "gen_bulk2_2c_t.h"

u32 gen_tail_00331dac(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_00331dac_00331da0((u32)(value2));
}
