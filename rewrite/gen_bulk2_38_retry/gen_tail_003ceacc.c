/* GT PSP EBOOT 0x003ceacc - true tail call to 0x003ceadc. */
#include "gen_bulk2_38_retry.h"

u32 gen_tail_003ceacc(void *value)
{
    (void)value;
    return gen_tailcallee_003ceacc_003ceadc(((void *)value + -8));
}
