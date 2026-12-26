/* GT PSP EBOOT 0x003cead4 - true tail call to 0x003ceadc. */
#include "gen_bulk2_38_retry.h"

u32 gen_tail_003cead4(void *value)
{
    (void)value;
    return gen_tailcallee_003cead4_003ceadc(((void *)value + -4));
}
