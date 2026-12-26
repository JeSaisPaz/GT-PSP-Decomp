/* GT PSP EBOOT 0x00384504 - true tail call to 0x000060b4. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_00384504(void *value, u32 value2, u32 value3)
{
  (void) value2;
    (void)value;
    return gen_tailcallee_00384504_000060b4(((void *)value + -56), value2, value3);
}
