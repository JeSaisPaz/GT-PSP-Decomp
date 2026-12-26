/* GT PSP EBOOT 0x003a069c - true tail call to 0x0007ad48. */
#include "gen_bulk2_38_retry.h"

u32 gen_tail_003a069c(void *value)
{
    (void)value;
    return gen_tailcallee_003a069c_0007ad48(((void *)value + -112));
}
