/* GT PSP EBOOT 0x00385164 - true tail call to 0x000099f8. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_00385164(void *value)
{
    (void)value;
    return gen_tailcallee_00385164_000099f8(((void *)value + -56));
}
