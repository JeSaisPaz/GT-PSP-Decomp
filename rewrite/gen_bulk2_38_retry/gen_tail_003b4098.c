/* GT PSP EBOOT 0x003b4098 - true tail call to 0x003b40a8. */
#include "gen_bulk2_38_retry.h"

u32 gen_tail_003b4098(void *value)
{
    (void)value;
    return gen_tailcallee_003b4098_003b40a8(((void *)value + -8));
}
