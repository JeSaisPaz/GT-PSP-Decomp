/* GT PSP EBOOT 0x000bea94 - true tail call to 0x000be724. */
#include "r2_rem_ops.h"

void r2_rem_000bea94_op(void *value, u32 value2)
{
    (void)value;
    (void)value2;
    r2_tailcallee_000bea94_000be724(value2);
    return;
}
