/* GT PSP EBOOT 0x003844fc - true tail call to 0x00006048. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_003844fc(void *value, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
    (void)value;
    return gen_tailcallee_003844fc_00006048(((void *)value + -56), value2, value3, fvalue4);
}
