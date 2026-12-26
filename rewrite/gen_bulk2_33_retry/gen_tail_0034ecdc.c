/* GT PSP EBOOT 0x0034ecdc - true tail call to 0x00350760. */
#include "gen_bulk2_33_retry.h"

void gen_tail_0034ecdc(GenTailObj_0034ecdc *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_0034ecdc_00350760(((void *)value + 32), value2, value3);
    return;
}
