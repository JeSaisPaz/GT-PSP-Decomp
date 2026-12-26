/* GT PSP EBOOT 0x00384ef0 - true tail call to 0x00007dc8. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_00384ef0(void *value, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
    (void)value;
    return gen_tailcallee_00384ef0_00007dc8(((void *)value + -56), value2, value3, fvalue4);
}
