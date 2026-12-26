/* GT PSP EBOOT 0x00330b1c - true tail call to 0x003309c4. */
#include "gen_bulk2_2c_retry.h"

u32 gen_tail_00330b1c(void *value)
{
    (void)value;
    return gen_tailcallee_00330b1c_003309c4(value, 0x1u);
}
