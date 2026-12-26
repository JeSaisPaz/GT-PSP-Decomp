/* GT PSP EBOOT 0x003a9e6c - true tail call to 0x0009f4bc. */
#include "gen_bulk2_38_retry.h"

u32 gen_tail_003a9e6c(void *value)
{
    (void)value;
    return gen_tailcallee_003a9e6c_0009f4bc(((void *)value + -4));
}
