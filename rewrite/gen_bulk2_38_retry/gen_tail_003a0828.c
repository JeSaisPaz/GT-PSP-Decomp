/* GT PSP EBOOT 0x003a0828 - true tail call to 0x0007b704. */
#include "gen_bulk2_38_retry.h"

u32 gen_tail_003a0828(void *value)
{
    (void)value;
    return gen_tailcallee_003a0828_0007b704(((void *)value + -112));
}
