/* GT PSP EBOOT 0x003856dc - true tail call to 0x0000b634. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_003856dc(void *value, u32 value2, u32 value3)
{
  (void) value2;
    (void)value;
    return gen_tailcallee_003856dc_0000b634(((void *)value + -56), value2, value3);
}
