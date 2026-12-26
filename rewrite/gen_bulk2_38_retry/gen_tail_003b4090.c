/* GT PSP EBOOT 0x003b4090 - true tail call to 0x003b40a8. */
#include "gen_bulk2_38_retry.h"

u32 gen_tail_003b4090(void *value)
{
    (void)value;
    return gen_tailcallee_003b4090_003b40a8(((void *)value + -12));
}
