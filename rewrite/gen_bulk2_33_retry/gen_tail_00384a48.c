/* GT PSP EBOOT 0x00384a48 - true tail call to 0x00006ec4. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_00384a48(void *value, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
    (void)value;
    return gen_tailcallee_00384a48_00006ec4(((void *)value + -56), value2, value3, fvalue4);
}
