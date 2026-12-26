/* GT PSP EBOOT 0x00384a50 - true tail call to 0x00006f30. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_00384a50(void *value, u32 value2, u32 value3)
{
  (void) value2;
    (void)value;
    return gen_tailcallee_00384a50_00006f30(((void *)value + -56), value2, value3);
}
